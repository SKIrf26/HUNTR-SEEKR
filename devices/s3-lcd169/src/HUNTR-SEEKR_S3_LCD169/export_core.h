// export_core.h - the pure (no Arduino) parts of the PCAP capture and the WiGLE export.
// Kept free of hardware calls so they can be checked on a PC.
// HUNTR/SEEKR, GPL v3.
#pragma once
#include <stdint.h>
#include <stdio.h>
#include <string.h>

// ---------------------------------------------------------------- PCAP -----
// Classic pcap file (not pcapng), link type 127 = IEEE 802.11 + radiotap header.
// Every record is: 16-byte pcap record header, 15-byte radiotap header, the 802.11 frame.
#define PCAP_LINKTYPE_RADIOTAP 127
#define PCAP_GLOBAL_LEN 24
#define PCAP_REC_HDR 16
#define PCAP_RT_LEN 15

static inline void exPut16(uint8_t* p, uint16_t v) {
  p[0] = (uint8_t)v;
  p[1] = (uint8_t)(v >> 8);
}
static inline void exPut32(uint8_t* p, uint32_t v) {
  p[0] = (uint8_t)v;
  p[1] = (uint8_t)(v >> 8);
  p[2] = (uint8_t)(v >> 16);
  p[3] = (uint8_t)(v >> 24);
}

// the 24-byte file header (little-endian, microsecond timestamps)
static inline int pcapGlobalHeader(uint8_t* out) {
  exPut32(out + 0, 0xA1B2C3D4u);
  exPut16(out + 4, 2);
  exPut16(out + 6, 4);
  exPut32(out + 8, 0);      // thiszone
  exPut32(out + 12, 0);     // sigfigs
  exPut32(out + 16, 65535);  // snaplen
  exPut32(out + 20, PCAP_LINKTYPE_RADIOTAP);
  return PCAP_GLOBAL_LEN;
}

// 2.4 GHz channel number to centre frequency in MHz (0 = unknown)
static inline uint16_t pcapChanMHz(uint8_t ch) {
  if (ch >= 1 && ch <= 13)
    return (uint16_t)(2407 + 5 * ch);
  if (ch == 14)
    return 2484;
  if (ch >= 36 && ch <= 177)  // a 5 GHz channel number (the C5 sends no frames today; kept so a later source works)
    return (uint16_t)(5000 + 5 * ch);
  return 0;
}

// Builds one record. `cap` is how many frame bytes we hold, `origLen` how long the frame really was on the air
// (both count the 4-byte check sequence when it is there). `cut` is true when the radio cut the frame short; a cut
// frame has no check sequence at its end, so the radiotap FCS flag is left off for it.
// Returns the number of bytes written to `out`, or 0 if it does not fit.
static inline int pcapRecord(uint8_t* out, int outMax, uint32_t sec, uint32_t usec, const uint8_t* frame, int cap,
                             int origLen, bool cut, int8_t rssi, uint8_t ch) {
  if (cap <= 0)
    return 0;
  if (origLen < cap)
    origLen = cap;
  int total = PCAP_REC_HDR + PCAP_RT_LEN + cap;
  if (total > outMax)
    return 0;
  exPut32(out + 0, sec);
  exPut32(out + 4, usec);
  exPut32(out + 8, (uint32_t)(PCAP_RT_LEN + cap));
  exPut32(out + 12, (uint32_t)(PCAP_RT_LEN + origLen));
  uint8_t* r = out + PCAP_REC_HDR;
  r[0] = 0;  // radiotap version
  r[1] = 0;
  exPut16(r + 2, PCAP_RT_LEN);
  exPut32(r + 4, (1u << 1) | (1u << 3) | (1u << 5));  // Flags, Channel, dBm antenna signal
  r[8] = cut ? 0x00 : 0x10;                           // 0x10 = frame includes the FCS
  r[9] = 0;                                           // pad: the channel field wants 2-byte alignment
  uint16_t mhz = pcapChanMHz(ch);
  exPut16(r + 10, mhz);
  exPut16(r + 12, mhz >= 5000 ? 0x0100 : 0x0080);  // 5 GHz or 2 GHz spectrum
  r[14] = (uint8_t)rssi;
  memcpy(r + PCAP_RT_LEN, frame, (size_t)cap);
  return total;
}

// the 802.11 type of a frame: 0 management, 1 control, 2 data, 3 extension (-1 if too short)
static inline int pcapFrameType(const uint8_t* f, int len) {
  if (len < 2)
    return -1;
  return (f[0] >> 2) & 3;
}

// ---------------------------------------------------------------- WiGLE ----
// WiGLE's CSV upload format, "WigleWifi-1.4". Times are UTC, "yyyy-MM-dd HH:mm:ss".
static const char* const WIGLE_COLUMNS =
    "MAC,SSID,AuthMode,FirstSeen,Channel,RSSI,CurrentLatitude,CurrentLongitude,AltitudeMeters,AccuracyMeters,Type";

static inline int wigleHeader(char* out, int max, const char* release) {
  return snprintf(out, (size_t)max,
                  "WigleWifi-1.4,appRelease=HUNTR/SEEKR,model=ESP32,release=%s,device=HUNTR-SEEKR,display=,board=ESP32,brand=Espressif\n%s\n",
                  release, WIGLE_COLUMNS);
}

// quotes a text field only when it has to be; control characters and the line break are dropped
static inline void wigleField(char* out, int max, const char* s) {
  bool q = false;
  for (const char* p = s; *p; p++)
    if (*p == ',' || *p == '"')
      q = true;
  int o = 0;
  if (q && o < max - 1)
    out[o++] = '"';
  for (const char* p = s; *p && o < max - 3; p++) {
    uint8_t c = (uint8_t)*p;
    if (c < 0x20 || c == 0x7F)
      continue;
    if (c == '"')
      out[o++] = '"';
    out[o++] = (char)c;
  }
  if (q && o < max - 1)
    out[o++] = '"';
  out[o] = 0;
}

// "2026-12-10T08:56:01Z" (GPS time) becomes "2026-12-10 08:56:01"; returns false if it is not in that shape
static inline bool wigleTime(const char* gutc, char* out, int max) {
  if (!gutc || strlen(gutc) < 19 || max < 20 || gutc[4] != '-' || gutc[10] != 'T' || gutc[13] != ':')
    return false;
  memcpy(out, gutc, 19);
  out[10] = ' ';
  out[19] = 0;
  return true;
}

// One finished row, with the line break. `ble` rows get AuthMode "Misc", channel 0 and Type BLE.
// accuracy < 0 writes 0. Returns characters written (0 = row skipped).
static inline int wigleRow(char* out, int max, const uint8_t* mac, const char* name, bool ble, int ch, const char* gutc,
                           int rssi, double lat, double lon, int alt, int accuracy) {
  char tm[24], nm[64];
  if (!wigleTime(gutc, tm, sizeof(tm)))
    return 0;
  if (lat < -90.0 || lat > 90.0 || lon < -180.0 || lon > 180.0 || (lat == 0.0 && lon == 0.0))
    return 0;
  wigleField(nm, sizeof(nm), name ? name : "");
  int n = snprintf(out, (size_t)max, "%02X:%02X:%02X:%02X:%02X:%02X,%s,%s,%s,%d,%d,%.6f,%.6f,%d,%d,%s\n", mac[0], mac[1],
                   mac[2], mac[3], mac[4], mac[5], nm, ble ? "Misc" : "[ESS]", tm, ble ? 0 : ch, rssi, lat, lon, alt,
                   accuracy < 0 ? 0 : accuracy, ble ? "BLE" : "WIFI");
  return (n > 0 && n < max) ? n : 0;  // a row that did not fit is dropped, never written cut
}

// Rough position accuracy in metres from the GPS HDOP (HDOP*10 as the ledger holds it): HDOP x 5 m, a rule of thumb
static inline int wigleAccuracyM(uint8_t hdop10) {
  return (int)((hdop10 * 5 + 5) / 10);
}
