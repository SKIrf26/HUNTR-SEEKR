// Extras_Gps.h  -  satellites, waypoints and the track you walked. Included just before serviceGps().
// Used on boards with GPS pins; without a GPS module nothing arrives and the screens say so.
#pragma once
#include "map_core.h"

#define GSAT_N 48
static GpsSat* gsat = nullptr;  // allocated when the first byte arrives
static uint8_t gsaSeq = 0, gsaMode = 0;
static char gpsLine[110];
static int gpsLineLen = 0;
static uint32_t gpsBytes = 0, gpsByteMs = 0, gpsFirstFixMs = 0;

static int gsatFind(uint8_t sys, uint8_t prn) {
  uint32_t now = millis();
  int freeI = -1, oldI = 0;
  for (int i = 0; i < GSAT_N; i++) {
    if (gsat[i].sys == sys && gsat[i].prn == prn)
      return i;
    if (freeI < 0 && (gsat[i].sys == 255 || (int32_t)(now - gsat[i].seen) > 15000))
      freeI = i;
    if (gsat[i].seen < gsat[oldI].seen)
      oldI = i;
  }
  int i = freeI >= 0 ? freeI : oldI;
  gsat[i] = {sys, prn, -1, -1, -1, now ? now : 1, 0};
  return i;
}
static uint8_t gpsSysOf(char a, char b) {
  if (a == 'G')
    return b == 'P' ? 0 : (b == 'L' ? 1 : (b == 'B' ? 2 : (b == 'A' ? 3 : 4)));
  return (a == 'B' && b == 'D') ? 2 : 4;
}
static int gpsHex(char c) {
  return c >= '0' && c <= '9' ? c - '0' : (c >= 'A' && c <= 'F' ? c - 'A' + 10 : (c >= 'a' && c <= 'f' ? c - 'a' + 10 : -1));
}
// satellites in view (GSV: number, elevation, azimuth, signal) and which ones the fix uses (GSA). The checksum was checked already.
static void gpsParseSky(const char* line, int n) {
  char b[110];
  if (n >= (int)sizeof(b))
    return;
  memcpy(b, line, n);
  b[n] = 0;
  char* f[24];
  int nf = 0;
  f[nf++] = b;
  for (char* q = b; *q && nf < 24; q++)
    if (*q == ',') {
      *q = 0;
      f[nf++] = q + 1;
    }
  uint32_t now = millis() ? millis() : 1;
  if (!strncmp(b + 3, "GGA", 3)) {
    gsaSeq = 0;
  } else if (!strncmp(b + 3, "GSV", 3) && nf >= 8) {
    uint8_t sys = gpsSysOf(b[1], b[2]);
    for (int i = 4; i + 3 < nf; i += 4) {
      int prn = atoi(f[i]);
      if (prn <= 0 || prn > 255)
        continue;
      GpsSat& g = gsat[gsatFind(sys, (uint8_t)prn)];
      g.el = f[i + 1][0] ? (int8_t)atoi(f[i + 1]) : -1;
      g.az = f[i + 2][0] ? (int16_t)atoi(f[i + 2]) : -1;
      g.snr = f[i + 3][0] ? (int8_t)atoi(f[i + 3]) : -1;
      g.seen = now;
    }
  } else if (!strncmp(b + 3, "GSA", 3) && nf >= 15) {
    uint8_t sys = gpsSysOf(b[1], b[2]);
    gsaMode = (uint8_t)atoi(f[2]);
    if (b[1] == 'G' && b[2] == 'N') {
      if (nf >= 19 && f[18][0]) {  // NMEA 4.1: the last field names the system
        int sid = atoi(f[18]);
        sys = sid == 1 ? 0 : (sid == 2 ? 1 : (sid == 3 ? 3 : (sid == 4 ? 2 : 4)));
      } else  // older receivers: the first GNGSA of a second is GPS, the next BeiDou
        sys = gsaSeq == 0 ? 0 : (gsaSeq == 1 ? 2 : 1);
      gsaSeq++;
    }
    for (int i = 3; i <= 14; i++) {
      int prn = atoi(f[i]);
      if (prn <= 0 || prn > 255)
        continue;
      GpsSat& g = gsat[gsatFind(sys, (uint8_t)prn)];
      g.usedAt = g.seen = now;
    }
  }
}
// one whole sentence. A BeiDou receiver can label its sentences BD, which the GPS library does not know: those are relabelled GN
static void gpsFeedLine(char* l, int len) {
  char* star = (char*)memchr(l, '*', len);
  if (star && star - l > 6 && star + 2 < l + len) {
    int h1 = gpsHex(star[1]), h2 = gpsHex(star[2]);
    uint8_t cs = 0;
    for (const char* q = l + 1; q < star; q++)
      cs ^= (uint8_t)*q;
    if (h1 >= 0 && h2 >= 0 && cs == (uint8_t)(h1 * 16 + h2)) {
      gpsParseSky(l, (int)(star - l));
      if (!(l[1] == 'G' && strchr("PNABL", l[2])) && (!strncmp(l + 3, "GGA", 3) || !strncmp(l + 3, "RMC", 3))) {
        cs ^= (uint8_t)l[1] ^ (uint8_t)l[2] ^ (uint8_t)'G' ^ (uint8_t)'N';
        l[1] = 'G';
        l[2] = 'N';
        static const char HX[] = "0123456789ABCDEF";
        star[1] = HX[cs >> 4];
        star[2] = HX[cs & 15];
      }
    }
  }
  for (int i = 0; i < len; i++)
    gps.encode(l[i]);
  gps.encode('\r');
  gps.encode('\n');
}
static void gpsFeed(char c) {
  if (!gsat) {
    gsat = (GpsSat*)xAlloc(sizeof(GpsSat) * GSAT_N);
    if (!gsat) {
      gps.encode(c);
      return;
    }
    for (int i = 0; i < GSAT_N; i++)
      gsat[i].sys = 255;
  }
  gpsBytes++;
  if (c == '$')
    gpsLineLen = 0;
  if (c == '\n' || c == '\r') {
    if (gpsLineLen > 6 && gpsLine[0] == '$') {
      gpsLine[gpsLineLen] = 0;
      gpsFeedLine(gpsLine, gpsLineLen);
    }
    gpsLineLen = 0;
  } else if (gpsLineLen < (int)sizeof(gpsLine) - 1)
    gpsLine[gpsLineLen++] = c;
}
static bool gsatLive(const GpsSat& g, uint32_t now) {
  return g.sys != 255 && (int32_t)(now - g.seen) < 6000;
}
static bool gsatUsed(const GpsSat& g, uint32_t now) {
  return g.usedAt && (int32_t)(now - g.usedAt) < 4000;
}

// ---- the track you walked: a point every 8 m, kept as map coordinates ---------------------------------------------------
static uint32_t *mvTrkX = nullptr, *mvTrkY = nullptr;
static int mvTrkN = 0, mvTrkHead = 0;
static double mvLastLat = 0, mvLastLon = 0;
static void mvTrackService() {
  if (!gsn.fix || (mvTrkN && mapDistM(mvLastLat, mvLastLon, gsn.lat, gsn.lon) < 8.0))
    return;
  if (!mvTrkX) {
    mvTrkX = (uint32_t*)xAlloc(sizeof(uint32_t) * 2 * X_TRACK_N);
    if (!mvTrkX)
      return;
    mvTrkY = mvTrkX + X_TRACK_N;
  }
  mvLastLat = gsn.lat;
  mvLastLon = gsn.lon;
  mvTrkX[mvTrkHead] = mapWX(gsn.lon);
  mvTrkY[mvTrkHead] = mapWY(gsn.lat);
  mvTrkHead = (mvTrkHead + 1) % X_TRACK_N;
  if (mvTrkN < X_TRACK_N)
    mvTrkN++;
}
// five times a second: one consistent copy of what the receiver says
static void gpsTick(uint32_t now) {
  static uint32_t last = 0, lastBytes = 0;
  if ((int32_t)(now - last) < 200)
    return;
  last = now;
  GpsSnap g;
  memset(&g, 0, sizeof(g));
  if (gpsBytes != lastBytes) {
    lastBytes = gpsBytes;
    gpsByteMs = now;
  }
  g.bytes = gpsBytes;
  g.good = gps.passedChecksum();
  g.bad = gps.failedChecksum();
  g.fix = gpsOn;
  g.used = gps.satellites.isValid() ? (uint8_t)gps.satellites.value() : 0;
  for (int i = 0; gsat && i < GSAT_N; i++)
    if (gsatLive(gsat[i], now))
      g.view++;
  if (g.view < g.used)
    g.view = g.used;
  bool data = gpsBytes && (now - gpsByteMs) < 3000;
  g.mode = !data ? 0 : (!gpsOn ? 1 : (gsaMode == 2 ? 2 : 3));
  g.hdopOk = gps.hdop.isValid() && gps.hdop.hdop() < 50;
  g.hdop = g.hdopOk ? (float)gps.hdop.hdop() : 0;
  if (gps.location.isValid()) {
    g.lat = gps.location.lat();
    g.lon = gps.location.lng();
  }
  g.altOk = gpsOn && gps.altitude.isValid();
  g.alt = g.altOk ? (float)gps.altitude.meters() : 0;
  g.spdOk = gpsOn && gps.speed.isValid();
  g.kmh = g.spdOk ? (float)gps.speed.kmph() : 0;
  g.crsOk = gpsOn && gps.course.isValid();
  g.crs = g.crsOk ? (float)gps.course.deg() : 0;
  g.timeOk = gps.date.isValid() && gps.time.isValid() && gps.date.year() > 2020;
  if (g.timeOk)
    g.utc = epochFromCivil(gps.date.year(), gps.date.month(), gps.date.day(), gps.time.hour(), gps.time.minute(), gps.time.second());
  if (gpsOn && !gpsFirstFixMs)
    gpsFirstFixMs = now ? now : 1;
  portENTER_CRITICAL(&mux);  // the radio callbacks read it for the log
  gsn = g;
  portEXIT_CRITICAL(&mux);
  mvTrackService();
}
// "2026-12-10T08:56:01Z", or an empty text
static void utcText(uint32_t ep, char* o, size_t n) {
  if (!ep) {
    o[0] = 0;
    return;
  }
  int y, mo, d, h, mi, s;
  civilFromEpoch(ep, &y, &mo, &d, &h, &mi, &s);
  snprintf(o, n, "%04d-%02d-%02dT%02d:%02d:%02dZ", y, mo, d, h, mi, s);
}
// ",alt,hdop,fix,utc" for a live-log row written now
static void gpsExtraCols(char* out, size_t n) {
  if (!gsn.fix) {
    snprintf(out, n, ",,,,");
    return;
  }
  char a[12] = "", hd[12] = "", ut[32];
  if (gsn.altOk)
    snprintf(a, sizeof(a), "%d", (int)lroundf(gsn.alt));
  if (gsn.hdopOk)
    snprintf(hd, sizeof(hd), "%.1f", gsn.hdop);
  utcText(gsn.utc, ut, sizeof(ut));
  snprintf(out, n, ",%s,%s,%s,%s", a, hd, gsn.mode == 3 ? "3D" : "2D", ut);
}
// distance (m) and starting direction (degrees) from a to b
static float geoDist(double la1, double lo1, double la2, double lo2, float* brg) {
  const double D = 0.017453292519943295;
  double p1 = la1 * D, p2 = la2 * D, dp = (la2 - la1) * D, dl = (lo2 - lo1) * D;
  double a = sin(dp / 2) * sin(dp / 2) + cos(p1) * cos(p2) * sin(dl / 2) * sin(dl / 2);
  if (brg) {
    double b = atan2(sin(dl) * cos(p2), cos(p1) * sin(p2) - sin(p1) * cos(p2) * cos(dl)) / D;
    *brg = (float)(b < 0 ? b + 360.0 : b);
  }
  return (float)(2 * 6371000.0 * asin(sqrt(a < 0 ? 0 : (a > 1 ? 1 : a))));
}
static const char* compass8(float d) {
  static const char* const n[8] = {"N", "NE", "E", "SE", "S", "SW", "W", "NW"};
  return n[((int)((d + 22.5f) / 45.0f)) & 7];
}
static void fmtDist(float m, char* o, size_t n) {
  if (m < 1000.0f)
    snprintf(o, n, "%d m", (int)(m + 0.5f));
  else
    snprintf(o, n, m < 10000.0f ? "%.2f km" : "%.1f km", m / 1000.0f);
}
// Maidenhead grid locator (6 characters)
static void maidenhead(double lat, double lon, char* o) {
  double lo = constrain(lon + 180.0, 0.0, 359.99999), la = constrain(lat + 90.0, 0.0, 179.99999);
  o[0] = (char)('A' + (int)(lo / 20.0));
  o[1] = (char)('A' + (int)(la / 10.0));
  o[2] = (char)('0' + (int)(fmod(lo, 20.0) / 2.0));
  o[3] = (char)('0' + (int)fmod(la, 10.0));
  o[4] = (char)('a' + (int)(fmod(lo, 2.0) * 12.0));
  o[5] = (char)('a' + (int)(fmod(la, 1.0) * 24.0));
  o[6] = 0;
}
// appends the current position to /skiscan_waypoints.csv
static void gpsSaveWaypoint() {
  static uint16_t wptCount = 0;
  if (!gsn.fix) {
    showToast("No GPS fix yet: nothing to save");
    return;
  }
  File f;
  const char* path = "/skiscan_waypoints.csv";
  bool had = fsOk && fsStore && fsStore->exists(path);
  if (fsOk && fsStore)
    f = fsStore->open(path, FILE_APPEND);
  if (!f) {
    showToast("Could not write the waypoint");
    return;
  }
  if (!had)
    f.println("utc,lat,lon,alt_m,sats,hdop,label");
  char ts[32];
  utcText(gsn.utc, ts, sizeof(ts));
  wptCount++;
  f.printf("%s,%.6f,%.6f,%.1f,%u,%.1f,WPT%u\n", ts, gsn.lat, gsn.lon, gsn.alt, (unsigned)gsn.used, gsn.hdop, (unsigned)wptCount);
  f.close();
  char m[40];
  snprintf(m, sizeof(m), "Saved waypoint WPT%u", (unsigned)wptCount);
  showToast(m);
}
