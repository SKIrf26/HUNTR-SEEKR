// Extras_Decl.h  -  settings, types and shared state of the "Tools" features (BT HOUSE, GPS, MAP, INSPECT, channels, capture).
// The same file is used on every board. What a board gets is decided by the X_ settings in its .ino:
//   X_PSRAM    1 = the board has external RAM: bigger tables
//   X_SD       1 = the board can keep its files on an SD card (frame capture needs one)
//   X_MAKERS   1 = the full maker-name tables are built in (about 1 MB of flash)
//   X_BTN_UI   1 = one-button board: no touch, a cursor and TAP / HOLD / LONG instead
#pragma once

#ifndef X_PSRAM
#define X_PSRAM 0
#endif
#ifndef X_SD
#define X_SD 0
#endif
#ifndef X_MAKERS
#define X_MAKERS 1
#endif
#ifndef X_BTN_UI
#define X_BTN_UI 0
#endif
#ifndef X_BIG_RAM
#define X_BIG_RAM 1  // 0 on the plain ESP32 without external RAM
#endif
#define X_GPS (PIN_GPS_RX >= 0)

// table sizes: BT HOUSE must be a power of two
#if X_PSRAM
#define HOUSE_N 8192
#define X_TRACK_N 2000
#define PCAP_BUF 32768
#elif X_BIG_RAM
#define HOUSE_N 256
#define X_TRACK_N 400
#define PCAP_BUF 8192
#else
#define HOUSE_N 128
#define X_TRACK_N 200
#define PCAP_BUF 3072
#endif

// smaller lists on the board with the least RAM
#if X_BIG_RAM
#define X_N(big, small) (big)
#else
#define X_N(big, small) (small)
#endif

// one Bluetooth LE advert as plain bytes (boards whose .ino already has this struct set X_HAS_BLEADV)
#ifndef X_HAS_BLEADV
#define BLE_PAY_MAX 62
struct BleAdv {
  uint8_t mac[6];
  uint8_t atype;
  int8_t rssi;
  uint8_t plen;
  uint8_t pay[BLE_PAY_MAX];
  const uint8_t* field(uint8_t type, int* len, int nth = 0) const {
    int i = 0;
    while (i + 1 < plen) {
      int l = pay[i];
      if (!l || i + 1 + l > plen)
        break;
      if (pay[i + 1] == type && nth-- == 0) {
        *len = l - 1;
        return pay + i + 2;
      }
      i += l + 1;
    }
    return nullptr;
  }
};
#endif

// memory from the external RAM when there is some, else from the chip's own
static void* xAlloc(size_t n) {
  void* p = nullptr;
#if X_PSRAM
  p = heap_caps_calloc(1, n, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
#else
  if (ESP.getFreeHeap() < n + 16000)  // the radios need what is left: the screen stays empty instead
    return nullptr;
#endif
  return p ? p : calloc(1, n);
}

// ---- GPS -----------------------------------------------------------------------------------------------------------
struct GpsSat {
  uint8_t sys, prn;  // sys: 0 GPS, 1 GLONASS, 2 BeiDou, 3 Galileo, 4 other; 255 = free
  int8_t el;         // elevation 0..90, -1 unknown
  int16_t az;        // azimuth 0..359, -1 unknown
  int8_t snr;        // C/N0 dB-Hz, -1 none
  uint32_t seen, usedAt;
};
struct GpsSnap {
  uint8_t mode;  // 0 no data, 1 data but no fix, 2 = 2D fix, 3 = 3D fix
  uint8_t used, view;
  bool fix, altOk, spdOk, crsOk, timeOk, hdopOk;
  float hdop, alt, kmh, crs;
  double lat, lon;
  uint32_t bytes, good, bad, utc;  // utc: seconds since 1970, 0 = not known
};
static GpsSnap gsn;

// ---- INSPECT: what was heard from the device being tracked -----------------------------------------------------------
#define RAWB_MAX 80
struct RawAdv {
  uint8_t len, cut, atype;
  int8_t rssi;
  uint32_t ms;
  uint8_t d[RAWB_MAX];
};
#define RAWW_MAX X_N(300, 160)
struct RawFrame {
  uint16_t len;  // full length of the frame as heard
  uint8_t ch;
  int8_t rssi;
  uint32_t ms;
  uint8_t d[RAWW_MAX];
};
#define PEER_N 12
#define PF_AP 1      // the access point of the conversation
#define PF_DIRECT 2  // heard sending to / receiving from the tracked device
#define PF_VIA 4     // only named as the far end (relayed through the access point)
struct InspPeer {
  uint8_t mac[6];
  uint8_t flags;
  int8_t rssi;  // of this device's own transmissions (127 = not heard sending)
  uint16_t cnt;
  uint32_t ms;
};
// who sent the de-authentication frames, to whom, and with which reason codes
struct DeauthInfo {
  uint8_t used, mac[6], nd, dst[3][6];
  uint16_t dn[3], rs[3], rn[3];
  uint32_t nDe, nDis, nBc, nUni, nOther, firstMs, lastMs;
};
struct GpsDev {
  uint8_t mac[6];
  uint8_t flags;  // 4 drone position, 8 pilot position
  char name[24], opId[21];
  int32_t lat, lon, olat, olon;
  int16_t alt, oalt, hdg;
  uint16_t spd10, age;
  float dD, bD, dO, bO;  // range and bearing from here, when there is a fix
};
struct MvPin {
  uint32_t wx, wy;
  uint8_t mac[6];
  uint8_t fam, flags;  // 1 = drone, 2 = its pilot
  int8_t rssi;
};
struct ChanAp {
  uint8_t ch;
  int8_t rssi;
  char ssid[18];
};

// ---- state read all over the sketch ----------------------------------------------------------------------------------
static uint8_t pcapMode = 0;       // frame capture: 0 off, 1 management frames, 2 every frame the radio hands over
static bool ridTrackOn = false;    // write every drone / pilot position heard to its own CSV
static bool huntFocus = false;     // while a Bluetooth device is tracked, Wi-Fi listening pauses
static bool xTrackRaw = false;     // tracking a device no signature matches (picked in BT HOUSE)
static bool linkTgt = false;       // tracking a device picked from the LINKS list
static bool xKeepHunt = false;     // set while going between Track and Inspect: tracking goes on
static volatile bool chanOn = false;  // the channel view has the Wi-Fi radio

struct LedgerEntry;
struct Contact;
static void xWifiFrame(const void* pkt, const uint8_t* p, int len, int8_t rssi, uint8_t ch);
static void xBleAdv(const uint8_t* mac, uint8_t atype, int rssi, const uint8_t* pay, int n);
static void xSetup();
static void xLoop(uint32_t now);
static bool xOwns(Screen s);
static void xDraw(Screen s);
static void xBtn(uint8_t id, int8_t arg);
static Screen xBack(Screen s);
static int xDepth(Screen s);
static void xEnter(Screen s, Screen old);
static void xPrepare();
static uint32_t xRefreshMs(Screen s);
static bool xTouchMove(int x, int y, int tsx, int tsy);
static void xTouchDone();
static void xInspOpen();
static void xTrackNav();
static void inspReset();
static void xLedgerFix(LedgerEntry& e);
static void xLedgerSeen(int i, const Contact& c);
static void xLedgerCsv(File& f, int i);
static void xLedgerExport();
static void pcapPause();
static void gpsFeed(char c);
static void gpsTick(uint32_t now);
static void gpsExtraCols(char* out, size_t n);
