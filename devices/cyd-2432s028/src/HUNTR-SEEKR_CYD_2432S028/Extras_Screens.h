// Extras_Screens.h  -  the Tools screen and everything behind it: GPS, MAP, BT HOUSE, CHANNELS and INSPECT.
// Included just before drawScreen(). Every screen is drawn strip by strip, so all drawing code runs several times per frame;
// what changes (lists, positions) is prepared once per frame in xPrepare().
#pragma once

// ---- page layout shared by these screens: the code runs once to measure and once to draw ----
static Scroller xSc[7];
static int xScIx(Screen s) {
  switch (s) {
    case SCR_TOOLS: return 0;
    case SCR_GPS: return 1;
    case SCR_MAP: return 2;
    case SCR_HOUSE: return 3;
    case SCR_HOUSEL: return 4;
    case SCR_CHAN: return 5;
    case SCR_INSPECT: return 6;
    default: return -1;
  }
}
static bool xOwns(Screen s) {
  return xScIx(s) >= 0;
}
static int pgY, pgX, pgW;
static bool pgDry;
static bool pgOn(int h) {
  return !pgDry && rowsVisible(pgY, h);
}
static void iHead(const char* t) {
  pgY += 8;
  if (pgOn(20)) {
    drawText(&SKI_MDB, t, pgX, pgY, C_AMBER);
    int tw = textW(&SKI_MDB, t) + 8;
    if (tw < pgW)
      fillRect(pgX + tw, pgY + SKI_MDB.capH / 2, pgW - tw, 1, C_LINE);
  }
  pgY += 24;
}
static void iLine(const char* t, uint16_t col) {
  if (pgOn(16)) {
    char b[96];
    ellipsize(&SKI_SM, t, pgW, b, sizeof(b));
    drawText(&SKI_SM, b, pgX, pgY, col);
  }
  pgY += 16;
}
// name and value. On a narrow panel a value that does not fit beside its name goes on the line below
static void iKV(const char* k, const char* v, uint16_t col) {
  bool below = pgW < 200 && textW(&SKI_SM, v) > pgW - 56;
  int dx = below ? 6 : 56, dy = below ? 14 : 0;
  if (pgOn(16 + dy)) {
    char b[96];
    drawText(&SKI_SM, k, pgX, pgY, C_DIM);
    ellipsize(&SKI_SM, v, pgW - dx, b, sizeof(b));
    drawText(&SKI_SM, b, pgX + dx, pgY + dy, col);
  }
  pgY += 16 + dy;
}
static void iWrap(const char* t, uint16_t col) {
  int h = drawWrapped(&SKI_SM, t, 0, 0, pgW, col, 14, false);
  if (pgOn(h))
    drawWrapped(&SKI_SM, t, pgX, pgY, pgW, col, 14, true);
  pgY += h + 4;
}
// a tappable row: title, one line under it, and a value on the right. sel = the cursor of a one-button board
static void iRow(int arg, const char* t, const char* sub, const char* val, uint16_t vc, bool sel = false) {
  const int RH = 42;
  int x = pgX - 4, w = pgW + 8;
  if (!pgDry)
    addBtn(B_X, (int8_t)arg, x, pgY, w, RH);
  if (pgOn(RH)) {
    char b[96];
    if (sel)
      rrBorder(x, pgY, w, RH, 10, C_CARD2, C_AMBER, 2);
    else
      rrFill(x, pgY, w, RH, 10, isPressed(B_X, (int8_t)arg) ? C_CARD2 : C_CARD);
    int vw = val[0] ? textW(&SKI_SM, val) + 10 : 0;
    ellipsize(&SKI_MDB, t, w - 22 - vw, b, sizeof(b));
    drawText(&SKI_MDB, b, x + 12, pgY + 6, C_INK);
    ellipsize(&SKI_SM, sub, w - 24, b, sizeof(b));
    drawText(&SKI_SM, b, x + 12, pgY + 25, C_MUTE);
    textR(&SKI_SM, val, x + w - 10, pgY + 9, vc);
  }
  pgY += RH + 6;
}
static void iAge(uint32_t ms, char* b, int n) {
  int32_t a = imax(0, (int32_t)(gNow - ms));
  if (a < 1500)
    snprintf(b, n, "now");
  else if (a < 90000)
    snprintf(b, n, "%d s ago", (int)(a / 1000));
  else
    snprintf(b, n, "%d min ago", (int)(a / 60000));
}
// measure, clip, draw, scroll bar. top..contentBot() is the window
static void xPage(void (*body)(), int top) {
  int viewH = contentBot() - top;
  pgX = 14 + SAFE_X;
  pgW = W - 2 * pgX;
  pgDry = true;
  pgY = 0;
  body();
  int total = pgY + 10;
  sc.max = total > viewH ? (float)(total - viewH) : 0;
  clipSet(0, top, W, viewH);
  pgDry = false;
  pgY = top - (int)sc.y;
  body();
  if (sc.max > 0) {
    int bh = imax(18, viewH * viewH / total);
    rrFill(W - 5, top + (int)((viewH - bh) * clamp01(sc.y / sc.max)), 3, bh, 1, C_LINE);
  }
  clipReset();
}
// the bar at the bottom: buttons on a touch board, what TAP / HOLD / LONG do on a one-button board
#if X_BTN_UI
static void bFooter(const char* l1, const char* l2, const char* l3);
#endif
static void xNav(int n, const char* const* lab, int primary, const char* holdLab, const int8_t* args = nullptr) {
#if X_BTN_UI
  (void)n;
  (void)lab;
  (void)primary;
  (void)args;
  bool rows = screen == SCR_TOOLS || screen == SCR_HOUSE || screen == SCR_HOUSEL;
  bFooter(rows ? "next" : (screen == SCR_MAP ? "wider" : "scroll"), holdLab, "back");
#else
  (void)holdLab;
  int gap = W < 230 && n > 2 ? 4 : 8, y = navY(), h = navH(), m = barMargin(y, h, 12);
  int w = (W - 2 * m - (n - 1) * gap) / n;
  for (int i = 0; i < n; i++) {
    int x = m + i * (w + gap);
    int8_t arg = args ? args[i] : (int8_t)i;
    bool pr = isPressed(B_NAV, arg);
    rrBorder(x, y, w, h, 12, pr ? RGB(44, 52, 64) : C_CARD, i == primary ? mix(C_AMBER, C_BG, 150) : C_LINE);
    textMid(textW(&SKI_MDB, lab[i]) <= w - 6 ? &SKI_MDB : &SKI_SM, lab[i], x + w / 2, y + h / 2, i == primary ? C_AMBER : C_INK);
    addBtn(B_NAV, arg, x, y, w, h);
  }
#endif
}

// ---- GPS --------------------------------------------------------------------------------------------------------------
#define GDEV_N X_N(6, 3)
static GpsDev gdev[GDEV_N];
static int gdevN = 0;
static void gpsDevRefresh() {  // devices whose own position was received (drone / pilot), newest first
  gdevN = 0;
  int idx[GDEV_N];
  for (int i = 0; i < ledgerN; i++) {
    const RidExtra* r = ridFind(ledger[i].mac);
    if (!(ledger[i].flags & 4) && !(r && (r->flags & 1)))
      continue;
    int p;
    if (gdevN < GDEV_N)
      p = gdevN++;
    else if ((int32_t)(ledger[i].lastMs - ledger[idx[GDEV_N - 1]].lastMs) > 0)
      p = GDEV_N - 1;
    else
      continue;
    while (p > 0 && (int32_t)(ledger[i].lastMs - ledger[idx[p - 1]].lastMs) > 0) {
      idx[p] = idx[p - 1];
      p--;
    }
    idx[p] = i;
  }
  for (int k = 0; k < gdevN; k++) {
    const LedgerEntry& e = ledger[idx[k]];
    const RidExtra* r = ridFind(e.mac);
    GpsDev& d = gdev[k];
    memset(&d, 0, sizeof(d));
    memcpy(d.mac, e.mac, 6);
    snprintf(d.name, sizeof(d.name), "%s", r && r->uasId[0] ? r->uasId : (e.name[0] ? e.name : "drone"));
    d.hdg = -1;
    if (e.flags & 4) {
      d.flags |= 4;
      d.lat = e.rlat;
      d.lon = e.rlon;
      d.alt = e.ralt;
    }
    if (r) {
      d.spd10 = r->spd10;
      d.hdg = (r->flags & 2) ? r->hdg : -1;
      memcpy(d.opId, r->opId, 21);
      if (r->flags & 1) {
        d.flags |= 8;
        d.olat = r->olat;
        d.olon = r->olon;
        d.oalt = r->oalt;
      }
    }
    d.age = (uint16_t)imin(65000, (int)((millis() - e.lastMs) / 1000UL));
    if (gsn.fix && (d.flags & 4))
      d.dD = geoDist(gsn.lat, gsn.lon, d.lat / 1e7, d.lon / 1e7, &d.bD);
    if (gsn.fix && (d.flags & 8))
      d.dO = geoDist(gsn.lat, gsn.lon, d.olat / 1e7, d.olon / 1e7, &d.bO);
  }
}
static uint8_t gpsSl[GSAT_N];  // the satellites that are live, by system then number
static int gpsSlN = 0;
static void gpsSatRefresh() {
  gpsSlN = 0;
  for (int i = 0; gsat && i < GSAT_N; i++) {
    if (!gsatLive(gsat[i], gNow))
      continue;
    int kv = gsat[i].sys * 256 + gsat[i].prn, j = gpsSlN++ - 1;
    while (j >= 0 && gsat[gpsSl[j]].sys * 256 + gsat[gpsSl[j]].prn > kv) {
      gpsSl[j + 1] = gpsSl[j];
      j--;
    }
    gpsSl[j + 1] = (uint8_t)i;
  }
}
static uint16_t gpsSysCol(uint8_t s) {
  return s == 0 ? C_OK : (s == 1 ? C_AMBER : (s == 2 ? C_TEAL : (s == 3 ? C_INK : C_MUTE)));
}
static void gpsSkyPlot() {  // where each satellite is: north up, the middle = overhead, the rim = the horizon
  const int R = imin(66, (pgW - 40) / 2), HS = 2 * R + 44;
  if (pgOn(HS)) {
    float cx = pgX + pgW / 2.0f, cy = pgY + 16 + R;
    ring(cx, cy, R, 1.2f, C_LINE);
    ring(cx, cy, R * 2 / 3.0f, 1.0f, C_LINE);
    ring(cx, cy, R / 3.0f, 1.0f, C_LINE);
    lineAA(cx - R, cy, cx + R, cy, 1.0f, C_LINE);
    lineAA(cx, cy - R, cx, cy + R, 1.0f, C_LINE);
    textC(&SKI_SM, "N", (int)cx, (int)cy - R - 13, C_AMBER);
    drawText(&SKI_SM, "E", (int)cx + R + 4, (int)cy - 4, C_DIM);
    textR(&SKI_SM, "W", (int)cx - R - 4, (int)cy - 4, C_DIM);
    for (int k = 0; k < gpsSlN; k++) {
      const GpsSat& g = gsat[gpsSl[k]];
      if (g.el < 0 || g.az < 0)
        continue;
      float rr = R * (90 - imin(90, g.el)) / 90.0f, a = g.az * 0.017453292f;
      float px = cx + rr * sinf(a), py = cy - rr * cosf(a);
      if (gsatUsed(g, gNow))
        disc(px, py, 5.0f, gpsSysCol(g.sys));
      else
        ring(px, py, 4.4f, 1.6f, gpsSysCol(g.sys));
    }
    static const char* const LN[4] = {"GPS", "GLO", "BDS", "GAL"};
    int lx = pgX, ly = pgY + 2 * R + 26, st = pgW / 4;
    for (int k = 0; k < 4; k++, lx += st) {
      disc(lx + 4, ly + SKI_SM.capH / 2.0f, 3.6f, gpsSysCol(k));
      drawText(&SKI_SM, LN[k], lx + 11, ly, C_MUTE);
    }
  }
  pgY += HS;
}
static void gpsSignals() {
  int cols = pgW > 200 ? 2 : 1, colW = pgW / cols, per = (gpsSlN + cols - 1) / cols;
  for (int r = 0; r < per; r++, pgY += 14) {
    if (!pgOn(14))
      continue;
    for (int c = 0; c < cols; c++) {
      int k = c * per + r;
      if (k >= gpsSlN)
        continue;
      const GpsSat& g = gsat[gpsSl[k]];
      char t[12];
      int cx = pgX + c * colW, bw = colW - 28 - 26;
      bool used = gsatUsed(g, gNow);
      snprintf(t, sizeof(t), "%c%02u", "GRCE?"[imin(4, g.sys)], (unsigned)g.prn);
      drawText(&SKI_SM, t, cx, pgY, used ? gpsSysCol(g.sys) : C_DIM);
      rrFill(cx + 28, pgY + 1, bw, 7, 2, C_CARD2);
      if (g.snr > 0) {
        rrFill(cx + 28, pgY + 1, imax(3, bw * imin(50, g.snr) / 50), 7, 2, gpsSysCol(g.sys), used ? 255 : 110);
        snprintf(t, sizeof(t), "%d", (int)g.snr);
        textR(&SKI_SM, t, cx + colW - 8, pgY, used ? C_INK : C_DIM);
      }
    }
  }
  pgY += 4;
}
static void gpsBody() {
  char b[80], dd[16];
  const GpsSnap& g = gsn;
  if (X_GPS) {
    static const char* const ST[4] = {"NO DATA", "SEARCHING", "2D FIX", "3D FIX"};
    uint16_t col = g.mode == 0 ? C_ALERT : (g.mode == 1 ? C_AMBER : C_ON);
    if (pgOn(24)) {
      drawText(&SKI_LG, ST[g.mode], pgX, pgY + 2, col);
      snprintf(b, sizeof(b), "%u / %u", (unsigned)g.used, (unsigned)g.view);
      textR(&SKI_MDB, b, pgX + pgW, pgY + 6, C_INK);
    }
    pgY += 30;
    if (g.mode == 0) {
      char msg[120];
      snprintf(msg, sizeof(msg), "Nothing arrives on GPIO%d. A GPS module is an optional extra: its TX goes to that pin, 9600 baud.", (int)PIN_GPS_RX);
      iWrap(msg, C_MUTE);
    } else if (g.mode == 1)
      iWrap("Satellites used / in view. The first fix needs open sky and can take a few minutes.", C_MUTE);
    else {
      snprintf(b, sizeof(b), "HDOP %.1f  %s", g.hdop, !g.hdopOk ? "" : (g.hdop < 1.5f ? "excellent" : (g.hdop < 3 ? "good" : (g.hdop < 6 ? "fair" : "poor"))));
      iLine(b, C_MUTE);
    }
    if (g.fix || gpsFirstFixMs) {
      uint16_t pc = g.fix ? C_INK : C_MUTE;
      iHead("POSITION");
      snprintf(b, sizeof(b), "%.6f", g.lat);
      iKV("Lat", b, pc);
      snprintf(b, sizeof(b), "%.6f", g.lon);
      iKV("Lon", b, pc);
      if (g.altOk) {
        snprintf(b, sizeof(b), "%d m   %d ft", (int)lroundf(g.alt), (int)lroundf(g.alt * 3.28084f));
        iKV("Height", b, C_INK);
      }
      if (g.spdOk) {
        snprintf(b, sizeof(b), "%.1f km/h   %.1f mph", g.kmh, g.kmh * 0.621371f);
        iKV("Speed", b, C_INK);
      }
      if (g.crsOk && g.kmh > 2.0f) {  // (standing still, a GPS has no direction)
        snprintf(b, sizeof(b), "%d deg %s", (int)(g.crs + 0.5f) % 360, compass8(g.crs));
        iKV("Heading", b, C_INK);
      }
      maidenhead(g.lat, g.lon, dd);
      iKV("Grid", dd, C_INK);
    }
    if (g.timeOk) {
      utcText(g.utc, b, sizeof(b));
      iKV("UTC", b, C_MUTE);
    }
    if (g.mode) {
      iHead("SKY");
      gpsSkyPlot();
      iHead("SIGNAL");
      if (gpsSlN)
        gpsSignals();
      else
        iLine("no satellites reported yet", C_MUTE);
      snprintf(b, sizeof(b), "sentences ok %lu   bad %lu", (unsigned long)g.good, (unsigned long)g.bad);
      iLine(b, C_DIM);
    }
  }
  iHead("DRONES AND PILOTS");
  if (!gdevN)
    iWrap("None yet. Arm DRONE: the position a drone broadcasts by Remote ID, and its pilot's, is listed here and saved with the log.", C_MUTE);
  for (int i = 0; i < gdevN; i++) {
    const GpsDev& d = gdev[i];
    snprintf(b, sizeof(b), d.age < 100 ? "%us" : "%um", d.age < 100 ? (unsigned)d.age : (unsigned)(d.age / 60));
    char mc[20];
    macStr(d.mac, mc);
    iRow(10 + i, d.name, mc, b, C_DIM);
    for (int side = 0; side < 2; side++) {
      if (!(d.flags & (side ? 8 : 4)))
        continue;
      float m = side ? d.dO : d.dD, br = side ? d.bO : d.bD;
      if (g.fix) {
        fmtDist(m, dd, sizeof(dd));
        snprintf(b, sizeof(b), "%s  %d deg %s", dd, (int)(br + 0.5f) % 360, compass8(br));
      } else
        snprintf(b, sizeof(b), "%d m up", (int)(side ? d.oalt : d.alt));
      iKV(side ? "Pilot" : "Drone", b, side ? C_AMBER : C_TEAL);
      snprintf(b, sizeof(b), "%.6f, %.6f", (side ? d.olat : d.lat) / 1e7, (side ? d.olon : d.lon) / 1e7);
      iKV("", b, C_MUTE);
      if (!side) {
        int k = snprintf(b, sizeof(b), "%d m   %.1f m/s", (int)d.alt, d.spd10 / 10.0f);
        if (d.hdg >= 0)
          snprintf(b + k, sizeof(b) - k, "   %s", compass8(d.hdg));
        iKV("", b, C_MUTE);
      } else if (d.opId[0])
        iKV("Op. ID", d.opId, C_INK);
    }
    pgY += 6;
  }
}
static void drawGps() {
  xPage(gpsBody, contentTop());
  drawHeader(X_GPS ? "GPS" : "Drones", false);
  const char* n[3] = {"BACK", "MAP", "SAVE"};
  xNav(X_GPS ? 3 : 2, n, gsn.fix ? 2 : -1, X_GPS ? "save" : "map");
}

// ---- MAP: north-up plot of you, the track you walked and every find that has a position -------------------------------------
// There are no map pictures: it is a plain grid with a scale bar. A find sits where its signal was strongest, a drone where it said it was.
#define MV_PIN_N X_N(128, 48)
static MvPin* mvPins = nullptr;
static int mvPinN = 0, mvBtnN = 0, mvZ = 16;
static uint8_t mvBtnPin[20], mvSelMac[6];
static bool mvSel = false, mvFit = true, mvFree = false;
static uint32_t mvFx = 0, mvFy = 0;  // the centre while dragged
static MapView mvV;
static void mvAdd(const LedgerEntry& e, double la, double lo, uint8_t fl) {
  if (mvPinN >= MV_PIN_N || (la == 0 && lo == 0))
    return;
  MvPin& p = mvPins[mvPinN++];
  p.wx = mapWX(lo);
  p.wy = mapWY(la);
  memcpy(p.mac, e.mac, 6);
  p.fam = e.fam;
  p.flags = fl;
  p.rssi = (e.flags & 16) ? e.brssi : e.best;
}
// once per frame: the pins and the view (FIT shows everything, ME stays on you, a drag moves it freely)
static void mvPrepare() {
  if (!mvPins && !(mvPins = (MvPin*)xAlloc(sizeof(MvPin) * MV_PIN_N)))
    return;
  mvPinN = 0;
  for (int i = 0; i < ledgerN; i++) {
    const LedgerEntry& e = ledger[i];
    const RidExtra* r = ridFind(e.mac);
    if (e.flags & 4)
      mvAdd(e, e.rlat / 1e7, e.rlon / 1e7, 1);
    else if (e.flags & 16)
      mvAdd(e, e.blat / 1e6, e.blon / 1e6, 0);
    if (r && (r->flags & 1))
      mvAdd(e, r->olat / 1e7, r->olon / 1e7, 2);
  }
  bool me = gsn.fix, any = me;
  uint32_t mx = mapWX(gsn.lon), my = mapWY(gsn.lat), x0 = mx, x1 = mx, y0 = my, y1 = my;
  for (int i = 0; i < mvPinN; i++) {
    const MvPin& p = mvPins[i];
    if (!any) {
      x0 = x1 = p.wx;
      y0 = y1 = p.wy;
      any = true;
    }
    x0 = p.wx < x0 ? p.wx : x0;
    x1 = p.wx > x1 ? p.wx : x1;
    y0 = p.wy < y0 ? p.wy : y0;
    y1 = p.wy > y1 ? p.wy : y1;
  }
  int top = contentTop(), ph = contentBot() - top;
  mvV.cx = W / 2;
  mvV.cy = top + ph / 2;
  if (mvFree) {
    mvV.wx = mvFx;
    mvV.wy = mvFy;
  } else if (mvFit || !me) {
    mvV.wx = x0 + (x1 - x0) / 2;
    mvV.wy = y0 + (y1 - y0) / 2;
    if (mvFit && any) {
      for (mvZ = 18; mvZ > MAP_ZMIN; mvZ--)
        if (mapPx(x1, mvZ) - mapPx(x0, mvZ) <= (uint32_t)(W - 70) && mapPx(y1, mvZ) - mapPx(y0, mvZ) <= (uint32_t)(ph - 50))
          break;
    }
  } else {
    mvV.wx = mx;
    mvV.wy = my;
  }
  mvV.z = mvZ;
}
static void mvZoom(int d) {
  mvFit = false;
  mvZ = constrain(mvZ + d, MAP_ZMIN, MAP_ZMAX);
}
static void drawMap() {
  int x = 8 + SAFE_X, w = W - 2 * x, top = contentTop(), bot = contentBot(), ph = bot - top;
  bool me = gsn.fix;
  char b[64], e1[64];
  sc.max = 0;
  rrBorder(x, top, w, ph, 12, C_CARD, C_LINE);
  clipSet(x + 2, top + 2, w - 4, ph - 4);
  // the grid moves with the view: a line every 64 px of the world
  int gx = (int)(mapPx(mvV.wx, mvV.z) & 63u), gy = (int)(mapPx(mvV.wy, mvV.z) & 63u);
  for (int px = mvV.cx - gx - 64 * 5; px < x + w; px += 64)
    if (px > x)
      fillRect(px, top, 1, ph, C_CARD2);
  for (int py = mvV.cy - gy - 64 * 6; py < bot; py += 64)
    if (py > top)
      fillRect(x, py, w, 1, C_CARD2);
  // the track
  int step = mvTrkN > 300 ? (mvTrkN + 299) / 300 : 1, lx = 0, ly = 0;
  for (int k = 0; k < mvTrkN; k += step) {
    int ix = (mvTrkHead - mvTrkN + k + X_TRACK_N) % X_TRACK_N;
    int sx = mapScrX(mvV, mvTrkX[ix]), sy = mapScrY(mvV, mvTrkY[ix]);
    if (k && abs(sx - lx) < 2000 && abs(sy - ly) < 2000)
      lineAA(lx, ly, sx, sy, 2.0f, RGB(40, 150, 255), 210);
    lx = sx;
    ly = sy;
  }
  // the finds
  const MvPin* sel = nullptr;
  mvBtnN = 0;
  for (int i = 0; i < mvPinN; i++) {
    const MvPin& p = mvPins[i];
    bool s = mvSel && !memcmp(mvSelMac, p.mac, 6);
    if (s && !sel)
      sel = &p;
    int sx = mapScrX(mvV, p.wx), sy = mapScrY(mvV, p.wy);
    if (sx < x || sx > x + w || sy < top || sy > bot)
      continue;
    uint16_t col = p.flags == 2 ? C_AMBER : famColor((Family)p.fam);
    disc(sx, sy, s ? 6.4f : 5.0f, C_BG, 200);
    if (p.flags)
      ring(sx, sy, 5.0f, 1.8f, col);
    disc(sx, sy, p.flags ? 1.8f : (s ? 5.0f : 3.6f), col);
    if (s)
      ring(sx, sy, 8.0f, 1.4f, C_INK);
    if (mvBtnN < 20) {
      mvBtnPin[mvBtnN] = (uint8_t)i;
      addBtn(B_X, (int8_t)mvBtnN, sx - 12, sy - 12, 24, 24);
      mvBtnN++;
    }
  }
  if (me) {
    int sx = mapScrX(mvV, mapWX(gsn.lon)), sy = mapScrY(mvV, mapWY(gsn.lat));
    disc(sx, sy, 9.0f, RGB(40, 150, 255), 70);
    disc(sx, sy, 5.4f, RGB(255, 255, 255));
    disc(sx, sy, 3.8f, RGB(30, 120, 255));
  }
  int nx = x + w - 14;  // north arrow
  lineAA(nx, top + 24, nx, top + 9, 1.6f, C_AMBER);
  lineAA(nx, top + 9, nx - 4, top + 14, 1.6f, C_AMBER);
  lineAA(nx, top + 9, nx + 4, top + 14, 1.6f, C_AMBER);
  textR(&SKI_SM, "N", nx - 7, top + 11, C_AMBER);
  if (!me && !mvPinN && mvTrkN < 2) {
    textC(&SKI_MDB, "Nothing to plot yet", W / 2, top + ph / 2 - 22, C_INK);
    textC(&SKI_SM, X_GPS ? "no GPS fix, no located finds" : "no drone positions heard", W / 2, top + ph / 2, C_MUTE);
  } else {  // scale bar
    static const int NICE[] = {5, 10, 20, 50, 100, 200, 500, 1000, 2000, 5000, 10000, 20000, 50000, 100000, 200000, 500000, 1000000};
    double mpp = mapMetresPerPx(mapLat(mvV.wy), mvV.z);
    int pick = NICE[0];
    for (int v : NICE)
      if (v / mpp <= 80.0)
        pick = v;
    int bp = constrain((int)(pick / mpp + 0.5), 6, w - 70);
    fillRect(x + 10, bot - 13, bp, 2, C_INK);
    fillRect(x + 10, bot - 17, 1, 6, C_INK);
    fillRect(x + 10 + bp, bot - 17, 1, 6, C_INK);
    snprintf(b, sizeof(b), pick >= 1000 ? "%d km" : "%d m", pick >= 1000 ? pick / 1000 : pick);
    drawText(&SKI_SM, b, x + 16 + bp, bot - 18, C_MUTE);
  }
  if (sel) {
    const char* nm = famName((Family)sel->fam);
    for (int i = 0; i < ledgerN; i++)
      if (!memcmp(ledger[i].mac, sel->mac, 6) && ledger[i].name[0])
        nm = ledger[i].name;
    double la = mapLat(sel->wy), lo = mapLon(sel->wx);
    rrFill(x + 6, top + 6, w - 42, 38, 8, C_CARD2);
    ellipsize(&SKI_MDB, nm, w - 58, e1, sizeof(e1));
    drawText(&SKI_MDB, e1, x + 14, top + 10, C_INK);
    if (me) {
      float brg;
      char dd[16];
      fmtDist(geoDist(gsn.lat, gsn.lon, la, lo, &brg), dd, sizeof(dd));
      snprintf(b, sizeof(b), "%s  %d deg %s  %d dBm", dd, (int)(brg + 0.5f) % 360, compass8(brg), (int)sel->rssi);
    } else
      snprintf(b, sizeof(b), "%.5f, %.5f", la, lo);
    ellipsize(&SKI_SM, b, w - 58, e1, sizeof(e1));
    drawText(&SKI_SM, e1, x + 14, top + 29, C_MUTE);
  }
  clipReset();
  drawHeader("Map", false);
  const char* n[4] = {"BACK", "-", "+", (mvFit || mvFree) && me ? "ME" : "FIT"};
  xNav(4, n, -1, "zoom");
}
static bool xMapPan = false;
static int xMpx = 0, xMpy = 0;
// one finger drags the map; a move of under 10 px is still a tap
static bool xTouchMove(int x, int y, int tsx, int tsy) {  // tsx, tsy: where the finger went down
  if (screen != SCR_MAP || tsy < contentTop() || tsy >= contentBot())
    return false;
  if (!xMapPan) {
    if (abs(x - tsx) < 10 && abs(y - tsy) < 10)
      return true;
    xMapPan = true;
    pressId = B_NONE;
    xMpx = tsx;
    xMpy = tsy;
    mvFree = true;
    mvFit = false;
    mvFx = mvV.wx;
    mvFy = mvV.wy;
  }
  MapView t = {mvFx, mvFy, mvZ, 0, 0};
  mapPan(t, x - xMpx, y - xMpy);
  mvFx = t.wx;
  mvFy = t.wy;
  xMpx = x;
  xMpy = y;
  needRender = true;
  return true;
}
static void xTouchDone() {
  xMapPan = false;
}

// ---- BT HOUSE: every Bluetooth address heard, sorted by what kind of device it is ----------------------------------------------
static uint8_t houseOrd[HT_N], houseOrdN = 0, houseSel = 0;
static int xhCur = -1;  // the cursor in these lists (one-button board only, else always -1)
static uint16_t* hlIx = nullptr;  // the open group's entries, newest first
static int hlN = 0;
static uint32_t hlAt = 0;
static uint8_t hlFor = 255;
#define HL_MAX X_N(200, 100)
static void housePrepare() {
  houseOrdN = 0;
  for (int i = 0; i < HT_N; i++) {  // most first; the two groups nobody could place come last
    if (!houseCnt[i])
      continue;
    int j = houseOrdN++ - 1;
    while (j >= 0 && i < HT_NAMED && houseCnt[houseOrd[j]] < houseCnt[i]) {
      houseOrd[j + 1] = houseOrd[j];
      j--;
    }
    houseOrd[j + 1] = (uint8_t)i;
  }
}
static void houseListPrepare() {
  // rows hold still while a finger is on the list (and for 3 s after), so a tap lands on the row you saw
  if (hlFor == houseSel && ((int32_t)(gNow - hlAt) < 1200 || (int32_t)(millis() - lastTouchMs) < 3000))
    return;
  if (!hlIx && !(hlIx = (uint16_t*)xAlloc(sizeof(uint16_t) * HL_MAX)))
    return;
  hlN = 0;
  for (int i = 0; houseTab && i < HOUSE_N; i++) {
    const HouseEnt& e = houseTab[i];
    if (!e.key || e.type != houseSel)
      continue;
    int j = hlN;
    if (j >= HL_MAX) {
      if (houseTab[hlIx[HL_MAX - 1]].first >= e.first)
        continue;
      j = HL_MAX - 1;
    } else
      hlN++;
    while (j > 0 && houseTab[hlIx[j - 1]].first < e.first) {
      hlIx[j] = hlIx[j - 1];
      j--;
    }
    hlIx[j] = (uint16_t)i;
  }
  hlAt = gNow;
  hlFor = houseSel;
}
static void houseBody() {
  char b[48], ex[96];
  uint32_t tot = houseTotal(), un = houseCnt[HT_NAMED] + houseCnt[HT_UNKNOWN];
  snprintf(b, sizeof(b), "%lu identified", (unsigned long)tot);
  if (pgOn(20)) {
    drawText(&SKI_MDB, b, pgX, pgY + 2, C_AMBER);
    if (pgW > 180) {
      snprintf(b, sizeof(b), "%lu not placed", (unsigned long)un);
      textR(&SKI_SM, b, pgX + pgW, pgY + 5, C_MUTE);
    }
  }
  pgY += 24;
  if (!houseOrdN)
    iWrap(!houseTab ? "Not enough free memory for this now. Restart the board and open it first." : armedMask ? "Nothing yet. Devices appear as they announce themselves." : "Nothing is armed. Arm a group that listens to Bluetooth, for example BT or TAGS, and come back.", C_MUTE);
  for (int i = 0; i < houseOrdN; i++) {
    uint8_t t = houseOrd[i];
    int idx[4] = {0, 1, 2, 3};  // the example names, most heard first
    for (int a = 1; a < 4; a++)
      for (int j = a; j > 0 && houseExN[t][idx[j - 1]] < houseExN[t][idx[j]]; j--) {
        int q = idx[j];
        idx[j] = idx[j - 1];
        idx[j - 1] = q;
      }
    ex[0] = 0;
    for (int a = 0; a < 3; a++)
      if (houseExL[t][idx[a]] && houseExN[t][idx[a]])
        snprintf(ex + strlen(ex), sizeof(ex) - strlen(ex), "%s%s", ex[0] ? ", " : "", houseExL[t][idx[a]]);
    snprintf(b, sizeof(b), "%lu", (unsigned long)houseCnt[t]);
    iRow(t, HT_NAME[t], ex[0] ? ex : (t == HT_UNKNOWN ? "random addresses, no text" : "-"), b, i ? C_TEAL : C_AMBER, i == xhCur);
  }
  bool any = false;
  for (int i = 0; i < HOUSE_NM_N; i++)
    if (houseNm[i][0]) {
      if (!any)
        iHead("NAMES NOT PLACED");
      any = true;
      iLine(houseNm[i], C_MUTE);
    }
  iWrap("Counts are Bluetooth addresses. Phones and earbuds change theirs every few minutes, so one phone can count many times.", C_DIM);
}
static void drawHouse() {
  xPage(houseBody, contentTop());
  drawHeader("BT house", false);
  const char* n[2] = {"BACK", "CLEAR"};
  xNav(2, n, -1, "open");
}
static int hlTop = 0;  // the first row on the screen: button numbers count from it
static void drawHouseList() {
  int x = 10 + SAFE_X, w = W - 2 * x, top = contentTop(), viewH = contentBot() - top;
  const int RH = 40, P0 = 24, STEP = RH + 4;
  char b[64], e1[64], mc[20];
  int total = P0 + imax(1, hlN) * STEP + 8;
  sc.max = total > viewH ? (float)(total - viewH) : 0;
  clipSet(0, top, W, viewH);
  int y0 = top - (int)sc.y;
  if (hlN)
    snprintf(b, sizeof(b), X_BTN_UI ? "%d%s   hold to track" : "%d%s   tap to track", hlN, hlN >= HL_MAX ? "+" : "");
  else
    snprintf(b, sizeof(b), "None heard in the last minutes");
  drawText(&SKI_SM, b, x + 4, y0 + 6, C_MUTE);
  uint32_t nowS = millis() / 1000 + 1;
  hlTop = imax(0, (top - y0 - P0) / STEP);
  for (int r = hlTop; r < hlN; r++) {
    int y = y0 + P0 + r * STEP;
    if (y >= top + viewH)
      break;
    addBtn(B_X, (int8_t)(r - hlTop), x, y, w, RH);
    if (!rowsVisible(y, RH))
      continue;
    const HouseEnt& e = houseTab[hlIx[r]];
    uint32_t age = nowS > e.last ? nowS - e.last : 0;
    bool live = age < 60;
    if (r == xhCur)
      rrBorder(x, y, w, RH, 10, C_CARD2, C_AMBER, 2);
    else
      rrFill(x, y, w, RH, 10, isPressed(B_X, (int8_t)(r - hlTop)) ? C_CARD2 : C_CARD);
    rrFill(x + 6, y + 8, 3, RH - 16, 1, live ? C_TEAL : C_DIM);
    snprintf(b, sizeof(b), "%d", (int)e.rssi);
    textR(&SKI_SM, b, x + w - 10, y + 6, live ? C_MUTE : C_DIM);
    snprintf(b, sizeof(b), age < 60 ? "%lus" : (age < 3600 ? "%lum" : "%luh"), (unsigned long)(age < 60 ? age : (age < 3600 ? age / 60 : age / 3600)));
    textR(&SKI_SM, b, x + w - 10, y + 23, live ? C_OK : C_DIM);
    const char* co = e.cid ? btCompanyName(e.cid) : nullptr;
    const char* nm = e.name[0] ? e.name : (e.lab ? e.lab : (co ? co : "(no name)"));
    ellipsize(&SKI_MDB, nm, w - 60, e1, sizeof(e1));
    drawText(&SKI_MDB, e1, x + 15, y + 5, live ? C_INK : C_MUTE);
    macStr(e.mac, mc);
    drawText(&SKI_SM, mc, x + 15, y + 23, C_MUTE);
  }
  if (sc.max > 0) {
    int bh = imax(18, viewH * viewH / total);
    rrFill(W - 5, top + (int)((viewH - bh) * clamp01(sc.y / sc.max)), 3, bh, 1, C_LINE);
  }
  clipReset();
  drawHeader(HT_NAME[houseSel], false);
  const char* n[1] = {"BACK"};
  xNav(1, n, -1, "track");
}
static void houseTrack(int row) {
  if (row < 0 || row >= hlN)
    return;
  const HouseEnt e = houseTab[hlIx[row]];
  Contact c;
  bool mine = getContact(e.mac, &c);
  if (!mine) {  // no signature matches it: let it in as a plain Bluetooth device for as long as it is tracked
    memcpy(huntMac, e.mac, 6);
    hunting = true;
    upsert(e.mac, FAM_BT, CONF_LOW, RAD_BLE, e.rssi, 0, e.name[0] ? e.name : e.lab, "BT");
    if (!getContact(e.mac, &c)) {
      hunting = false;
      showToast("Cannot track it (on the ignore list?)");
      return;
    }
  }
  startHunt(c);
  xTrackRaw = !mine;
  navigate(SCR_HUNT);
}

// ---- CHANNELS: how busy each 2.4 GHz channel is around you ------------------------------------------------------------------------
// It listens for beacons on every channel (a passive scan: nothing is sent). Each network adds load to its own channel and, less, to
// the ones next to it. Best = the least loaded of the three channels that do not overlap: 1, 6 and 11.
#define CHAN_N 13
#define CHAN_AP X_N(24, 10)
#define CHAN_WF 12
static ChanAp chanAp[CHAN_AP];
static uint8_t chanApN = 0, chanWfN = 0, chanBest = 1, chanBusy = 1, chanCnt[CHAN_N + 1], chanWf[CHAN_WF][CHAN_N];
static float chanLoad[CHAN_N + 1];
static uint16_t chanScans = 0, chanAll = 0;
static bool chanPaused = false, chanScanning = false, chanWifiWas = false;
static uint32_t chanScanAt = 0;
static void chanReset() {
  chanApN = chanWfN = 0;
  chanScans = chanAll = 0;
  memset(chanCnt, 0, sizeof(chanCnt));
  memset(chanWf, 0, sizeof(chanWf));
  memset(chanLoad, 0, sizeof(chanLoad));
}
static void chanTake(int n) {
  chanApN = 0;
  chanAll = (uint16_t)n;
  memset(chanCnt, 0, sizeof(chanCnt));
  memset(chanLoad, 0, sizeof(chanLoad));
  for (int i = 0; i < n; i++) {
    int ch = WiFi.channel(i), rs = WiFi.RSSI(i);
    if (ch >= 1 && ch <= CHAN_N) {
      if (chanCnt[ch] < 255)
        chanCnt[ch]++;
      float s = clamp01((rs + 95.0f) / 50.0f);
      for (int c = imax(1, ch - 4); c <= imin(CHAN_N, ch + 4); c++)
        chanLoad[c] += s * (1.0f - abs(c - ch) / 5.0f);
    }
    // the list keeps the strongest, strongest first
    int j = chanApN < CHAN_AP ? chanApN++ : CHAN_AP - 1;
    if (j == CHAN_AP - 1 && chanApN == CHAN_AP && i >= CHAN_AP && chanAp[j].rssi >= rs)
      continue;
    while (j > 0 && chanAp[j - 1].rssi < rs) {
      chanAp[j] = chanAp[j - 1];
      j--;
    }
    chanAp[j].ch = (uint8_t)ch;
    chanAp[j].rssi = (int8_t)rs;
    strlcpy(chanAp[j].ssid, WiFi.SSID(i).c_str(), sizeof(chanAp[j].ssid));
    for (char* p = chanAp[j].ssid; *p; p++)
      if ((uint8_t)*p < 32 || (uint8_t)*p > 126)
        *p = '?';
  }
  memmove(chanWf[1], chanWf[0], sizeof(chanWf[0]) * (CHAN_WF - 1));
  chanBusy = 1;
  for (int c = 1; c <= CHAN_N; c++) {
    chanWf[0][c - 1] = (uint8_t)imin(255, (int)(chanLoad[c] * 85.0f));
    if (chanLoad[c] > chanLoad[chanBusy])
      chanBusy = (uint8_t)c;
  }
  if (chanWfN < CHAN_WF)
    chanWfN++;
  chanBest = chanLoad[6] < chanLoad[1] ? 6 : 1;
  if (chanLoad[11] < chanLoad[chanBest])
    chanBest = 11;
  chanScans++;
}
static void chanStart() {
  radioStop();
  chanWifiWas = WiFi.getMode() != WIFI_OFF;
  chanReset();
  chanPaused = chanScanning = false;
  chanScanAt = 0;
  chanOn = true;
  WiFi.persistent(false);
  if (!chanWifiWas)
    WiFi.mode(WIFI_STA);
}
static void chanStop() {
  if (!chanOn)
    return;
  if (chanScanning)
    esp_wifi_scan_stop();
  WiFi.scanDelete();
  if (!chanWifiWas)
    WiFi.mode(WIFI_OFF);
  chanOn = chanScanning = false;
  if (armedMask) {  // normal listening goes on
    radioDirty = true;
    radioDirtyAt = millis();
  }
}
static void chanTick(uint32_t now) {
  if (screen != SCR_CHAN || screenOff) {  // leaving the screen gives the radio back
    chanStop();
    return;
  }
  if (!chanScanning) {
    if (!chanPaused && (int32_t)(now - chanScanAt) > 500) {
      WiFi.scanNetworks(true, true, true, 130);  // in the background, hidden networks too, passive, 130 ms per channel
      chanScanning = true;
      chanScanAt = now;
    }
    return;
  }
  int n = WiFi.scanComplete();
  if (n == WIFI_SCAN_RUNNING && (int32_t)(now - chanScanAt) < 15000)
    return;
  if (n >= 0)
    chanTake(n);
  WiFi.scanDelete();
  chanScanning = false;
  chanScanAt = now;
  needRender = true;
}
static uint16_t chanHeat(uint8_t v) {
  if (v < 8)
    return C_CARD2;
  if (v < 100)
    return mix(C_TEAL, C_CARD2, (uint8_t)(70 + v * 18 / 10));
  if (v < 190)
    return mix(C_AMBER, C_CARD2, (uint8_t)(120 + (v - 100) * 14 / 10));
  return mix(C_ALERT, C_CARD2, (uint8_t)(170 + (v - 190)));
}
static void chanBody() {
  char b[64];
  if (pgOn(24)) {
    if (!chanOn)
      drawText(&SKI_LG, "READY", pgX, pgY + 2, C_MUTE);
    else if (!chanScans)
      drawText(&SKI_LG, "LISTENING", pgX, pgY + 2, C_AMBER);
    else {
      snprintf(b, sizeof(b), "BEST: CH %d", (int)chanBest);
      drawText(&SKI_LG, b, pgX, pgY + 2, C_TEAL);
    }
  }
  pgY += 30;
  if (!chanOn)
    iWrap("START listens to channels 1 to 13 and shows which one is least crowded. Normal scanning pauses while it runs and goes on when you leave.", C_MUTE);
  if (!chanScans)
    return;
  snprintf(b, sizeof(b), "%d networks, ch %d busiest%s", (int)chanAll, (int)chanBusy, chanPaused ? " (paused)" : "");
  iWrap(b, C_MUTE);
  const int GH = 92;
  float mx = 3.0f;
  for (int c = 1; c <= CHAN_N; c++)
    mx = chanLoad[c] > mx ? chanLoad[c] : mx;
  int cw = pgW / CHAN_N;
  if (pgOn(GH + 16))
    for (int c = 1; c <= CHAN_N; c++) {
      int cx = pgX + (c - 1) * cw, bh = 1 + (int)((GH - 14) * clamp01(chanLoad[c] / mx));
      fillRect(cx + 1, pgY + GH - bh, cw - 2, bh, c == chanBest ? C_ON : chanHeat((uint8_t)imax(12, (int)(255 * clamp01(chanLoad[c] / mx)))));
      snprintf(b, sizeof(b), "%d", c);
      if (cw >= 18 || c == 1 || c == 6 || c == 11)
        textC(&SKI_SM, b, cx + cw / 2, pgY + GH + 4, (c == 1 || c == 6 || c == 11) ? C_INK : C_DIM);
      if (chanCnt[c]) {
        snprintf(b, sizeof(b), "%d", (int)chanCnt[c]);
        textC(&SKI_SM, b, cx + cw / 2, pgY + GH - bh - 11, C_MUTE);
      }
    }
  pgY += GH + 20;
  iHead("HISTORY");
  for (int r = 0; r < chanWfN; r++, pgY += 7)
    if (pgOn(6))
      for (int c = 0; c < CHAN_N; c++)
        fillRect(pgX + c * cw + 1, pgY, cw - 2, 6, chanHeat(chanWf[r][c]));
  iHead("STRONGEST");
  for (int i = 0; i < chanApN; i++) {
    snprintf(b, sizeof(b), "ch %d  %d  %s", (int)chanAp[i].ch, (int)chanAp[i].rssi, chanAp[i].ssid[0] ? chanAp[i].ssid : "(hidden)");
    iLine(b, C_MUTE);
  }
}
static void drawChan() {
  xPage(chanBody, contentTop());
  drawHeader("Channels", false);
  const char* n[3] = {"BACK", chanOn ? "STOP" : "START", chanPaused ? "GO ON" : "PAUSE"};
  xNav(chanOn ? 3 : 2, n, chanOn ? -1 : 1, chanOn ? "stop" : "start");
}

#ifndef HZN  // (boards whose Track gauge has no zoom)
#define HZN(v) clamp01(((float)(v) + 100.0f) / 70.0f)
#endif
// ---- INSPECT: what the tracked device really sends ------------------------------------------------------------------------------------
static uint8_t inspTab = 0;    // 0 = RAW, 1 = LINKS
static int8_t peerSel = -1;    // a LINKS row was tapped: its INFO / TRACK card is open
struct InspSnap {
  RawAdv b[2];
  RawFrame w[2];
  InspPeer p[PEER_N];
  uint32_t bCount, wCount[2], pk[4];
  uint8_t bn, pn;
  bool ap, cOk, dOk;
  Contact c;
  DeauthInfo d;
};
static InspSnap* is = nullptr;  // one copy of everything per frame, so the strips of a frame agree
static void inspPrepare() {
  if (!is && !(is = (InspSnap*)xAlloc(sizeof(InspSnap))))
    return;
  is->cOk = getContact(huntMac, &is->c);
  is->dOk = deauthGet(huntMac, &is->d);
  portENTER_CRITICAL(&mux);
  memcpy(is->b, rawB, sizeof(rawB));
  memcpy(is->w, rawW, sizeof(rawW));
  memcpy(is->p, peerT, sizeof(peerT));
  memcpy(is->pk, pkCnt, sizeof(pkCnt));
  memcpy(is->wCount, rawWCount, sizeof(rawWCount));
  is->bCount = rawBCount;
  is->bn = rawBn;
  is->pn = peerN;
  is->ap = tgtIsAp;
  portEXIT_CRITICAL(&mux);
  if (peerSel >= 0)
    return;  // the card is about a row: rows keep their places
  for (int i = 1; i < is->pn; i++) {  // busiest first
    InspPeer v = is->p[i];
    int j = i - 1;
    while (j >= 0 && is->p[j].cnt < v.cnt) {
      is->p[j + 1] = is->p[j];
      j--;
    }
    is->p[j + 1] = v;
  }
}
static void iHex(const uint8_t* d, int n) {
  int per = pgW < 170 ? 6 : 8;
  for (int o = 0; o < n; o += per) {
    if (pgOn(16)) {
      char b[44];
      int k = snprintf(b, sizeof(b), "%02X: ", o);
      for (int i = o; i < o + per && i < n; i++)
        k += snprintf(b + k, sizeof(b) - k, "%02X ", d[i]);
      drawText(&SKI_SM, b, pgX, pgY, C_MUTE);
    }
    pgY += 14;
  }
  pgY += 4;
}
static void iTextBytes(const uint8_t* v, int n, char* o, int sz) {
  int k = 0;
  while (k < n && k < sz - 1) {
    o[k] = (v[k] >= 32 && v[k] < 127) ? (char)v[k] : '.';
    k++;
  }
  o[k] = 0;
}
static const char* appleKind(uint8_t t) {
  switch (t) {
    case 0x02: return "iBeacon";
    case 0x03: return "AirPrint";
    case 0x05: return "AirDrop";
    case 0x06: return "HomeKit";
    case 0x07: return "AirPods / Beats";
    case 0x08: return "Hey Siri";
    case 0x09: return "AirPlay target";
    case 0x0A: return "AirPlay source";
    case 0x0C: return "Handoff";
    case 0x0D: return "Tethering target";
    case 0x0E: return "Tethering source";
    case 0x0F: return "Nearby action";
    case 0x10: return "Nearby info";
    case 0x12: return "Find My";
    default: return nullptr;
  }
}
// a Bluetooth advert, part by part
static void inspAd(const RawAdv& a) {
  char b[96], nm[34];
  for (int i = 0; i + 1 < a.len;) {
    int l = a.d[i];
    if (!l)
      break;
    if (i + 1 + l > a.len) {
      iLine("(cut short)", C_DIM);
      break;
    }
    uint8_t t = a.d[i + 1];
    const uint8_t* v = a.d + i + 2;
    int vn = l - 1;
    i += 1 + l;
    if (t == 0x01 && vn) {
      snprintf(b, sizeof(b), "Flags %02X  %s", v[0], (v[0] & 3) ? "discoverable" : "not discoverable");
      iLine(b, C_INK);
    } else if (t == 0x02 || t == 0x03) {
      for (int k = 0; k + 1 < vn; k += 2) {
        uint16_t u = (uint16_t)(v[k] | (v[k + 1] << 8));
        const char* sn = btServiceName(u);
        snprintf(b, sizeof(b), "Service %04X  %s", u, sn ? sn : "");
        iLine(b, C_INK);
      }
    } else if ((t == 0x06 || t == 0x07) && vn >= 16) {
      snprintf(b, sizeof(b), "Service %02X%02X%02X%02X-...-%02X%02X", v[15], v[14], v[13], v[12], v[1], v[0]);
      iLine(b, C_INK);
    } else if (t == 0x08 || t == 0x09) {
      iTextBytes(v, vn, nm, sizeof(nm));
      snprintf(b, sizeof(b), "Name  \"%s\"", nm);
      iLine(b, C_TEAL);
    } else if (t == 0x0A && vn) {
      snprintf(b, sizeof(b), "Sends at %d dBm", (int)(int8_t)v[0]);
      iLine(b, C_INK);
    } else if (t == 0x16 && vn >= 2) {
      uint16_t u = (uint16_t)(v[0] | (v[1] << 8));
      const char* sn = btServiceName(u);
      snprintf(b, sizeof(b), "Service data %04X  %s (%d B)", u, sn ? sn : "", vn - 2);
      iLine(b, C_INK);
    } else if (t == 0x19 && vn >= 2) {
      const char* lab = nullptr;
      uint16_t ap = (uint16_t)(v[0] | (v[1] << 8));
      nmAppearance(ap, &lab);
      snprintf(b, sizeof(b), "Appearance %04X  %s", ap, lab ? lab : "");
      iLine(b, C_INK);
    } else if (t == 0xFF && vn >= 2) {
      uint16_t id = (uint16_t)(v[0] | (v[1] << 8));
      const char* cn = btCompanyName(id);
      snprintf(b, sizeof(b), "Maker %04X  %s (%d B)", id, cn ? cn : "unknown", vn - 2);
      iLine(b, C_AMBER);
      const char* ak = (id == 0x004C && vn >= 3) ? appleKind(v[2]) : nullptr;
      if (ak) {
        snprintf(b, sizeof(b), "   Apple: %s", ak);
        iLine(b, C_MUTE);
      }
    } else {
      snprintf(b, sizeof(b), "Type %02X  (%d B)", t, vn);
      iLine(b, C_MUTE);
    }
  }
}
static void rsnText(const uint8_t* v, int l, char* out, int n) {
  bool ccmp = false, tkip = false, gcmp = false, psk = false, sae = false, eap = false, owe = false;
  int o = 8;
  if (l >= 8)
    for (int i = v[6] | (v[7] << 8); i > 0 && o + 4 <= l; i--, o += 4) {
      uint8_t t = v[o + 3];
      ccmp |= t == 4;
      tkip |= t == 2;
      gcmp |= t == 8 || t == 9;
    }
  if (o + 2 <= l) {
    int ac = v[o] | (v[o + 1] << 8);
    for (o += 2; ac > 0 && o + 4 <= l; ac--, o += 4) {
      uint8_t t = v[o + 3];
      psk |= t == 2 || t == 6;
      sae |= t == 8 || t == 9 || t == 24 || t == 25;
      eap |= t == 1 || t == 5 || t == 11 || t == 12;
      owe |= t == 18;
    }
  }
  snprintf(out, n, "%s%s%s%s", sae ? (psk ? "WPA2 / WPA3 password" : "WPA3 password") : (psk ? "WPA2 password" : (eap ? "WPA2 enterprise" : (owe ? "Enhanced Open" : "WPA2"))),
           ccmp ? ", CCMP" : "", tkip ? ", TKIP" : "", gcmp ? ", GCMP" : "");
}
// a Wi-Fi management frame: what kind, from whom, and its information elements
static void inspFrame(const RawFrame& f, uint32_t count) {
  char b[104], s[64];
  const uint8_t* p = f.d;
  int n = imin(RAWW_MAX, f.len);
  uint8_t ft = p[0] & 0xFC;
  bool beacon = (ft == 0x80 || ft == 0x50);
  int i = 24 + (beacon ? 12 : (ft == 0x00 ? 4 : (ft == 0x20 ? 10 : 0)));
  int end = f.len <= RAWW_MAX ? n - 4 : n;  // (the last 4 bytes of a whole frame are its check value)
  iKV("Frame", ft == 0x80 ? "Beacon" : (ft == 0x50 ? "Probe answer" : (ft == 0x40 ? "Probe request" : "Join request")), C_INK);
  iAge(f.ms, s, sizeof(s));
  snprintf(b, sizeof(b), "%lux, %s, ch %u, %d dBm", (unsigned long)count, s, (unsigned)f.ch, (int)f.rssi);
  iKV("Heard", b, C_INK);
  if (beacon && n >= 36) {
    bool prot = p[34] & 0x10;
    snprintf(b, sizeof(b), "%s, every %u ms", prot ? "protected" : "OPEN", (unsigned)((p[32] | (p[33] << 8)) * 1024u / 1000u));
    iKV("Network", b, prot ? C_INK : C_AMBER);
  }
  for (; i + 2 <= end; i += 2 + p[i + 1]) {
    int id = p[i], l = p[i + 1];
    const uint8_t* v = p + i + 2;
    uint16_t col = C_INK;
    if (i + 2 + l > end) {
      iLine("(cut short)", C_DIM);
      break;
    }
    if (id == 0) {
      iTextBytes(v, imin(l, 32), s, sizeof(s));
      snprintf(b, sizeof(b), l ? "Name  \"%s\"" : "Name  (empty%s)", l ? s : "");
      col = C_TEAL;
    } else if (id == 1 || id == 50) {
      int mx = 0;
      for (int j = 0; j < l; j++)
        mx = imax(mx, (v[j] & 0x7F) / 2);
      snprintf(b, sizeof(b), "Rates  up to %d Mbps", mx);
    } else if (id == 3)
      snprintf(b, sizeof(b), "Channel  %d", l ? v[0] : 0);
    else if (id == 7 && l >= 2) {
      iTextBytes(v, 2, s, sizeof(s));
      snprintf(b, sizeof(b), "Country  %s", s);
    } else if (id == 45)
      snprintf(b, sizeof(b), "Wi-Fi 4 (802.11n)");
    else if (id == 48) {
      rsnText(v, l, s, sizeof(s));
      snprintf(b, sizeof(b), "Security  %s", s);
    } else if (id == 191)
      snprintf(b, sizeof(b), "Wi-Fi 5 (802.11ac)");
    else if (id == 255 && l && v[0] == 35)
      snprintf(b, sizeof(b), "Wi-Fi 6 (802.11ax)");
    else if (id == 255 && l && v[0] == 106)
      snprintf(b, sizeof(b), "Wi-Fi 7 (802.11be)");
    else if (id == 221 && l >= 4) {
      const char* mk = makerOfOui(v);
      bool ms = v[0] == 0x00 && v[1] == 0x50 && v[2] == 0xF2;
      snprintf(b, sizeof(b), "Extra %02X:%02X:%02X  %s", v[0], v[1], v[2],
               ms && v[3] == 4 ? "WPS" : (ms && v[3] == 2 ? "WMM" : (ms && v[3] == 1 ? "WPA" : (mk ? mk : ""))));
      col = C_AMBER;
    } else {
      snprintf(b, sizeof(b), "Element %d  (%d B)", id, l);
      col = C_DIM;
    }
    iLine(b, col);
  }
  iHead("FIRST BYTES");
  iHex(p, imin(n, 32));
}
static void inspDeauth() {
  static const char* const RSN[10] = {"", "unspecified", "no longer valid", "sender is leaving", "inactivity", "too many devices", "not logged in", "not joined", "device is leaving", "not logged in"};
  const DeauthInfo& d = is->d;
  char b[80], mc[20];
  iHead("KICK FRAMES IT SENT");
  snprintf(b, sizeof(b), "%lu deauth, %lu disassoc", (unsigned long)d.nDe, (unsigned long)d.nDis);
  iLine(b, C_ALERT);
  snprintf(b, sizeof(b), "%lu to everyone, %lu to one device", (unsigned long)d.nBc, (unsigned long)d.nUni);
  iLine(b, C_INK);
  for (int i = 0; i < d.nd; i++) {
    macStr(d.dst[i], mc);
    snprintf(b, sizeof(b), "%s  %ux", mc, (unsigned)d.dn[i]);
    iKV("To", b, C_INK);
  }
  for (int i = 0; i < 3; i++)
    if (d.rn[i]) {
      snprintf(b, sizeof(b), "%u  %s  %ux", (unsigned)d.rs[i], d.rs[i] < 10 ? RSN[d.rs[i]] : "", (unsigned)d.rn[i]);
      iKV("Reason", b, C_MUTE);
    }
}
static void inspBody() {
  char b[96], s[24];
  iHead("DEVICE");
  iKV("Name", !is->cOk ? "(gone from the list)" : (is->c.nick[0] ? is->c.nick : kindLabel(is->c)), C_INK);
  macStr(huntMac, b);
  iKV("Address", b, C_INK);
  uint8_t at = is->bn ? is->b[0].atype : 0;
  bool rnd = xHuntBle ? at != 0 : (huntMac[0] & 2) != 0;
  const char* mk = rnd ? nullptr : makerOf(huntMac);
  iKV("Maker", mk ? mk : (rnd ? "none: random address" : (X_MAKERS ? "not in the lists" : "-")), mk ? C_AMBER : C_MUTE);
  if (is->cOk) {
    snprintf(b, sizeof(b), "%d dBm, best %d", (int)is->c.rssi, (int)is->c.peak);
    iKV("Signal", b, C_INK);
  }
  if (is->dOk && inspTab == 0)
    inspDeauth();
  if (inspTab == 0) {
    if (xHuntBle) {
      if (is->bn) {
        BleAdv a;  // the name tables read the advert the same way BT HOUSE does
        memset(&a, 0, sizeof(a));
        memcpy(a.mac, huntMac, 6);
        a.atype = at;
        a.plen = (uint8_t)imin(BLE_PAY_MAX, is->b[0].len);
        memcpy(a.pay, is->b[0].d, a.plen);
        uint8_t ty, rk;
        const char* lab[1];
        char un[20];
        houseClassify(a, &ty, &rk, lab, un);
        snprintf(b, sizeof(b), "%s%s%s", HT_NAME[ty], lab[0] ? ": " : "", lab[0] ? lab[0] : "");
        iKV("Kind", b, C_TEAL);
      } else {
        iHead("ADVERT");
        iWrap("Nothing heard from this device yet.", C_MUTE);
      }
      for (int k = 0; k < is->bn; k++) {
        iHead(k ? "ADVERT 2" : "ADVERT");
        iAge(is->b[k].ms, s, sizeof(s));
        snprintf(b, sizeof(b), "%u bytes, %d dBm, %s", (unsigned)is->b[k].len, (int)is->b[k].rssi, s);
        iKV("Heard", b, C_INK);
        inspAd(is->b[k]);
        iHex(is->b[k].d, is->b[k].len);
      }
      return;
    }
    if (is->w[0].len) {
      iHead("THE NETWORK SAYS");
      inspFrame(is->w[0], is->wCount[0]);
    }
    if (is->w[1].len) {
      iHead("THE DEVICE ASKED");
      inspFrame(is->w[1], is->wCount[1]);
    }
    if (!is->w[0].len && !is->w[1].len)
      iWrap("No announcement or request heard from it yet. LINKS shows any other traffic.", C_MUTE);
    return;
  }
  iHead("TALKING TO");
  if (xHuntBle) {
    iWrap("Bluetooth adverts only announce a device. They do not say who it talks to. Track a Wi-Fi device to see its links.", C_MUTE);
    return;
  }
  snprintf(b, sizeof(b), "%lu frames: %lu data, %lu mgmt", (unsigned long)is->pk[0], (unsigned long)is->pk[2], (unsigned long)is->pk[1]);
  iLine(b, C_INK);
  iWrap(!is->pn ? "No other address seen yet." : (is->ap ? "It is an access point: these are its clients." : "Who it sends to or hears from. AP = its access point."), C_MUTE);
  for (int r = 0; r < is->pn; r++) {
    const InspPeer& pe = is->p[r];
    const char* pm = makerOf(pe.mac);
    char mc[20];
    macStr(pe.mac, mc);
    if (pe.rssi != 127)
      snprintf(b, sizeof(b), "%s  %d dBm", mc, (int)pe.rssi);
    else
      snprintf(b, sizeof(b), "%s", mc);
    snprintf(s, sizeof(s), "%s%u", (pe.flags & PF_AP) ? "AP  " : "", (unsigned)pe.cnt);
    iRow(r, pm ? pm : ((pe.mac[0] & 2) ? "Private address" : "Unknown maker"), b, s, (pe.flags & PF_AP) ? C_AMBER : C_TEAL);
  }
  if (is->pn)
    iWrap(X_BTN_UI ? "The number counts frames." : "The number counts frames. Tap a row to read about that device or to track it.", C_DIM);
}
// the live signal of the tracked device stays on top of the page
#define LIVE_H 34
static void inspLive(int y) {
  int x = 10 + SAFE_X, w = W - 2 * x;
  bool lost = huntSearching || (int32_t)(gNow - huntSampleMs) > 4000 || huntShown <= -99;
  uint16_t hot = lost ? C_DIM : (huntShown > -55 ? C_ALERT : (huntShown > -72 ? C_AMBER : C_TEAL));
  char b[12];
  rrFill(x, y, w, LIVE_H - 4, 10, C_CARD);
  if (lost)
    snprintf(b, sizeof(b), "--");
  else
    snprintf(b, sizeof(b), "%d", (int)huntShown);
  drawText(&SKI_LG, b, x + 8, y + (LIVE_H - 4 - SKI_LG.capH) / 2, hot);
  int gx = x + 62, gw = w - 70;
  for (int i = 0; i < histN; i++) {
    int bh = 2 + (int)((LIVE_H - 14) * HZN(hist[i]));
    fillRect(gx + i * gw / (int)sizeof(hist), y + LIVE_H - 9 - bh, 2, bh, hot);
  }
}
static void drawInspect() {
  int top = contentTop(), bot = contentBot();
  if (is) {
    inspLive(top);
    xPage(inspBody, top + LIVE_H);
  }
  if (is && peerSel >= 0 && peerSel < is->pn) {  // the card of a tapped LINKS row
    const InspPeer& pe = is->p[peerSel];
    const char* mk = makerOf(pe.mac);
    int cw = W - 24 - 2 * SAFE_X, cx = 12 + SAFE_X, ch = 104, cy = top + imax(4, (bot - top - ch) / 2);
    char t[64], mc[20];
    rrFill(0, top, W, bot - top, 0, C_BG, 205);
    addBtn(B_X, 103, 0, top, W, bot - top);  // a tap outside the card closes it
    rrBorder(cx, cy, cw, ch, 14, C_CARD, C_LINE);
    ellipsize(&SKI_MDB, mk ? mk : ((pe.mac[0] & 2) ? "Private address" : "Unknown maker"), cw - 24, t, sizeof(t));
    drawText(&SKI_MDB, t, cx + 12, cy + 10, C_INK);
    macStr(pe.mac, mc);
    drawText(&SKI_SM, mc, cx + 12, cy + 30, C_MUTE);
    ellipsize(&SKI_SM, pe.rssi != 127 ? "heard sending" : "not heard yet: will be searched", cw - 24, t, sizeof(t));
    drawText(&SKI_SM, t, cx + 12, cy + 45, pe.rssi != 127 ? C_TEAL : C_AMBER);
    int bw = (cw - 32) / 2;
    for (int i = 0; i < 2; i++) {
      int bx = cx + 12 + i * (bw + 8);
      rrBorder(bx, cy + 62, bw, 32, 10, isPressed(B_X, (int8_t)(100 + i)) ? C_LINE : C_BG, i ? C_AMBER : C_TEAL);
      textMid(&SKI_MDB, i ? "TRACK" : "INFO", bx + bw / 2, cy + 78, i ? C_AMBER : C_TEAL);
      addBtn(B_X, (int8_t)(100 + i), bx, cy + 62, bw, 32);
    }
  }
  drawHeader("Inspect", false);
  const char* n[3] = {"BACK", "RAW", "LINKS"};
  xNav(3, n, inspTab + 1, inspTab ? "raw" : "links");
}
static void xInspOpen() {  // INFO on the Track screen: tracking goes on behind it
  if (!hunting)
    return;
  tapBlip();
  inspTab = 0;
  peerSel = -1;
  navigate(SCR_INSPECT);
}
static void peerAct(bool track) {
  int r = peerSel;
  peerSel = -1;
  if (!is || r < 0 || r >= is->pn || !hunting || xHuntBle)
    return;
  InspPeer pe = is->p[r];
  Contact c;
  const char* mk = makerOf(pe.mac);
  linkUpsert(pe.mac, pe.rssi != 127 ? pe.rssi : (int8_t)-100, huntLockedCh, mk ? mk : "Linked device", pe.rssi != 127);
  if (!getContact(pe.mac, &c))
    return;
  Screen hf = huntFrom;
  startHunt(c);
  huntFrom = hf;
  linkTgt = true;
  if (track)
    goBack();  // straight to the Track screen
  else {
    inspTab = 0;
    xSc[xScIx(SCR_INSPECT)].y = 0;
  }
}
// the bar of the Track screen: BACK, AIM (motion sensor), SOUND (speaker or buzzer) as before, plus INFO
static void xTrackNav() {
  const char* n[4] = {"BACK"};
  int8_t a[4] = {0};
  int k = 1;
  if (X_AIM) {
    n[k] = "AIM";
    a[k++] = 1;
  }
  if (HAS_SOUND) {
    n[k] = muted ? "SOUND" : "QUIET";
    a[k++] = 2;
  }
  n[k] = "INFO";
  a[k++] = 3;
  xNav(k, n, -1, "info", a);
}

// ---- TOOLS: the list everything above is opened from ---------------------------------------------------------------------------------------
enum { XT_GPS, XT_MAP, XT_HOUSE, XT_CHAN, XT_PCAP, XT_RID, XT_FOCUS, XT_POWER, XT_DIAG, XT_RESTART, XT_OFF, XT_LOOK, XT_N };
static uint8_t xtList[XT_N], xtN = 0, xtCur = 0;
static uint32_t xtArmAt = 0;  // restart / power off want a second tap
static uint8_t xtArm = 255;
static void toolsPrepare() {
  xtN = 0;
  xtList[xtN++] = XT_GPS;
  xtList[xtN++] = XT_MAP;
  xtList[xtN++] = XT_HOUSE;
  xtList[xtN++] = XT_CHAN;
#ifdef BOARD_FS_SD
  xtList[xtN++] = XT_PCAP;
#endif
  xtList[xtN++] = XT_RID;
  xtList[xtN++] = XT_FOCUS;
#if X_BTN_UI
  xtList[xtN++] = XT_LOOK;
#endif
  xtList[xtN++] = XT_DIAG;
#ifdef X_HAS_POWER
  xtList[xtN++] = XT_POWER;
#else
  xtList[xtN++] = XT_RESTART;
#endif
#ifdef X_PIN_LATCH
  xtList[xtN++] = XT_OFF;
#endif
  if (xtArm != 255 && (int32_t)(gNow - xtArmAt) > 3000)
    xtArm = 255;
}
static void toolsBody() {
  char v[32];
  for (int i = 0; i < xtN; i++) {
    int t = xtList[i];
    const char *n = "", *s = "";
    uint16_t c = C_MUTE;
    v[0] = 0;
    switch (t) {
      case XT_GPS:
        n = X_GPS ? "GPS" : "Drones";
        s = X_GPS ? "position, satellites, drones" : "drone and pilot positions";
        if (X_GPS) {
          static const char* const M[4] = {"no data", "searching", "2D fix", "3D fix"};
          snprintf(v, sizeof(v), "%s", M[gsn.mode]);
          c = gsn.fix ? C_ON : C_MUTE;
        }
        break;
      case XT_MAP:
        n = "Map";
        s = X_GPS ? "you, your track, your finds" : "drones and pilots heard";
        break;
      case XT_HOUSE:
        n = "BT house";
        s = "what kind of devices are near";
        snprintf(v, sizeof(v), "%lu", (unsigned long)houseTotal());
        c = C_TEAL;
        break;
      case XT_CHAN:
        n = "Channels";
        s = "how busy is Wi-Fi here";
        break;
      case XT_PCAP:
        n = "Capture";
        s = !pcapCardOk() ? "needs the SD card" : (pcapFull ? "stopped: card" : (pcapMode ? "writing to the SD card" : "Wi-Fi frames to a file"));
        if (pcapMode)
          snprintf(v, sizeof(v), "%s %lu", pcapMode == 1 ? "mgmt" : "all", (unsigned long)pcapPkts);
        else
          snprintf(v, sizeof(v), "Off");
        c = pcapMode ? C_AMBER : C_MUTE;
        break;
      case XT_RID:
        n = "Drone log";
        s = "every position to a file";
        snprintf(v, sizeof(v), ridTrackOn ? "On" : "Off");
        c = ridTrackOn ? C_ON : C_MUTE;
        break;
      case XT_FOCUS:
        n = "Hunt focus";
        s = "radio only follows the target";
        snprintf(v, sizeof(v), huntFocus ? "On" : "Off");
        c = huntFocus ? C_ON : C_MUTE;
        break;
      case XT_DIAG:
        n = "Diagnostics";
        s = "save a report file";
        break;
      case XT_POWER:
        n = "Power";
        s = "sleep or restart";
        break;
      case XT_RESTART:
        n = "Restart";
        s = xtArm == t ? "tap again to restart" : "start the board again";
        break;
      case XT_LOOK:
        n = "Look";
        s = "colours and frames";
        snprintf(v, sizeof(v), "%s", deckOn ? "CYBERDECK" : (tacOn ? "TACTICAL" : (hudOn ? "ALIENS" : (termOn ? "ALIEN" : "Normal"))));
        c = termOn ? C_ON : C_MUTE;
        break;
      case XT_OFF:
        n = "Power off";
        s = xtArm == t ? "tap again to switch off" : "on battery";
        break;
    }
    iRow(i, n, s, v, c, X_BTN_UI && i == xtCur);
  }
}
static void drawTools() {
  xPage(toolsBody, contentTop());
  drawHeader("Tools", false);
  const char* n[1] = {"BACK"};
  xNav(1, n, -1, "open");
}
static void xDiagSave() {
  File f;
  if (fsOk && fsStore)
    f = fsStore->open("/skiscan_diag.txt", FILE_WRITE);
  if (!f) {
    showToast("No storage to save to");
    return;
  }
  f.printf("HUNTR/SEEKR %s   built %s\n", APP_VERSION, __DATE__);
  f.printf("chip %s rev %d, %d core(s), %u MHz, core %s\n", ESP.getChipModel(), (int)ESP.getChipRevision(), (int)ESP.getChipCores(),
           (unsigned)ESP.getCpuFreqMHz(), ESP.getCoreVersion());
  f.printf("up %lu s, last reset reason %d\n", (unsigned long)(millis() / 1000), (int)esp_reset_reason());
  f.printf("heap free %u, lowest %u, largest block %u, external free %u\n", (unsigned)ESP.getFreeHeap(), (unsigned)ESP.getMinFreeHeap(),
           (unsigned)ESP.getMaxAllocHeap(), (unsigned)ESP.getFreePsram());
  f.printf("loop stack left %u\n", (unsigned)uxTaskGetStackHighWaterMark(nullptr));
  f.printf("armed %03x, radio on %d, sniffer %d, scan fallback %d, frames %lu, adverts %lu\n", (unsigned)armedMask, (int)radioOn, (int)sniffOn,
           (int)wifiFallback, (unsigned long)framesSeen, (unsigned long)bleSeen);
  f.printf("contacts %d, finds %d (left out %u), BT house %lu\n", nContacts, (int)ledgerN, (unsigned)ledgerDropped, (unsigned long)houseTotal());
  f.printf("GPS bytes %lu, sentences ok %lu, bad %lu, mode %d\n", (unsigned long)gsn.bytes, (unsigned long)gsn.good, (unsigned long)gsn.bad, (int)gsn.mode);
  f.printf("capture mode %d, frames %lu, dropped %lu\n", (int)pcapMode, (unsigned long)pcapPkts, (unsigned long)pcapDrop);
  f.close();
  showToast("Saved skiscan_diag.txt");
}
static void toolsTap(int i) {
  if (i < 0 || i >= xtN)
    return;
  int t = xtList[i];
  xtCur = (uint8_t)i;
  tapBlip();
  switch (t) {
    case XT_GPS: navigate(SCR_GPS); break;
    case XT_MAP: navigate(SCR_MAP); break;
    case XT_HOUSE: navigate(SCR_HOUSE); break;
    case XT_CHAN: navigate(SCR_CHAN); break;
    case XT_PCAP: pcapCycle(); break;
    case XT_RID:
      ridTrackOn = !ridTrackOn;
      savePrefs();
      break;
    case XT_FOCUS:
      huntFocus = !huntFocus;
      savePrefs();
      break;
    case XT_LOOK:
      applyThemeMode(deckOn ? 0 : (tacOn ? 4 : (hudOn ? 3 : (termOn ? 2 : 1))));
      savePrefs();
      break;
    case XT_DIAG: xDiagSave(); break;
#ifdef X_HAS_POWER
    case XT_POWER: navigate(SCR_POWER); break;
#endif
    case XT_RESTART:
    case XT_OFF:
      if (xtArm != t || (int32_t)(millis() - xtArmAt) > 3000) {
        xtArm = (uint8_t)t;
        xtArmAt = millis();
        break;
      }
      xtArm = 255;
      if (logMode && ledgerUnsaved())
        ledgerSave();
      pcapPause();
      if (t == XT_RESTART)
        ESP.restart();
#ifdef X_PIN_LATCH
      digitalWrite(X_PIN_LATCH, LOW);  // lets go of the battery switch
      delay(1500);
      digitalWrite(X_PIN_LATCH, HIGH);  // still here: running from USB
      showToast("On USB power: unplug it first");
#endif
      break;
  }
  needRender = true;
}

// ---- the glue: called from the sketch's own drawScreen, onBtn, navigate, loop ... --------------------------------------------------------------
static void xPrepare() {
  switch (screen) {
    case SCR_TOOLS: toolsPrepare(); break;
    case SCR_GPS:
      gpsSatRefresh();
      gpsDevRefresh();
      break;
    case SCR_MAP: mvPrepare(); break;
    case SCR_HOUSE: housePrepare(); break;
    case SCR_HOUSEL: houseListPrepare(); break;
    case SCR_INSPECT: inspPrepare(); break;
    default: break;
  }
}
static void xDraw(Screen s) {
  int i = xScIx(s);
  if (i < 0)
    return;
  scp = &xSc[i];
  switch (s) {
    case SCR_TOOLS: drawTools(); break;
    case SCR_GPS: drawGps(); break;
    case SCR_MAP: drawMap(); break;
    case SCR_HOUSE: drawHouse(); break;
    case SCR_HOUSEL: drawHouseList(); break;
    case SCR_CHAN: drawChan(); break;
    default: drawInspect(); break;
  }
}
static Screen xBack(Screen s) {
  switch (s) {
    case SCR_TOOLS: return SCR_MAIN;
    case SCR_HOUSEL: return SCR_HOUSE;
    case SCR_INSPECT: return hunting ? SCR_HUNT : SCR_MAIN;
    default: return SCR_TOOLS;
  }
}
static int xDepth(Screen s) {
  return s == SCR_TOOLS ? 1 : (s == SCR_HOUSEL ? 3 : (s == SCR_INSPECT ? 5 : 2));
}
static void houseStart() {
  if (!houseTab)
    houseTab = (HouseEnt*)xAlloc(sizeof(HouseEnt) * HOUSE_N);
}
static void xSetup() {
#if X_PSRAM
  houseStart();  // counts from the start; the other boards start counting when BT HOUSE is opened for the first time
#endif
}
// boards without external RAM give the screens' own lists back as soon as you leave the Tools screens
static void xRelease() {
#if !X_PSRAM
  free(mvPins);
  free(is);
  free(hlIx);
  mvPins = nullptr;
  is = nullptr;
  hlIx = nullptr;
  mvPinN = hlN = 0;
  hlFor = 255;
#endif
}
static void xEnter(Screen s, Screen old) {
  int i = xScIx(s);
  if (i < 0) {
    if (xOwns(old))
      xRelease();
    return;
  }
  if (s == SCR_HOUSE)
    houseStart();
  xSc[i].v = 0;
  xSc[i].drag = false;
  if (old == SCR_MAIN || xDepth(s) > (xOwns(old) ? xDepth(old) : 4))  // going in starts at the top; coming back keeps the place
    xSc[i].y = 0;
  if (X_BTN_UI && (s == SCR_HOUSE || s == SCR_HOUSEL))
    xhCur = 0;
  if (s == SCR_HOUSEL)
    hlFor = 255;
  if (s == SCR_MAP && old != SCR_MAP) {
    mvFree = false;
    mvFit = true;
    mvSel = false;
  }
}
static uint32_t xRefreshMs(Screen s) {  // how often a screen is drawn again by itself (0 = only on a touch)
  switch (s) {
    case SCR_INSPECT: return 300;
    case SCR_CHAN: return chanOn ? 0 : 1000;
    case SCR_TOOLS:
    case SCR_GPS:
    case SCR_MAP:
    case SCR_HOUSE:
    case SCR_HOUSEL: return 1000;
    default: return 0;
  }
}
static void xBtn(uint8_t id, int8_t arg) {
  needRender = true;
  if (id == B_NAV && arg == 0) {
    if (screen == SCR_INSPECT && peerSel >= 0) {
      peerSel = -1;
      return;
    }
    goBack();
    return;
  }
  bool nav = id == B_NAV;
  switch (screen) {
    case SCR_TOOLS:
      if (id == B_X)
        toolsTap(arg);
      return;
    case SCR_GPS:
      tapBlip();
      if (nav && arg == 1)
        navigate(SCR_MAP);
      else if (nav)
        gpsSaveWaypoint();
      else if (arg >= 10 && arg - 10 < gdevN) {
        Contact c;
        if (!getContact(gdev[arg - 10].mac, &c)) {
          showToast("Not in range now");
          return;
        }
        startHunt(c);
        navigate(SCR_HUNT);
      }
      return;
    case SCR_MAP:
      tapBlip();
      if (nav && arg < 3)
        mvZoom(arg == 1 ? -1 : 1);
      else if (nav) {
        mvFit = !((mvFit || mvFree) && gsn.fix);
        if (!mvFit && mvZ < 15)
          mvZ = 16;
        mvFree = false;
      } else if (arg >= 0 && arg < mvBtnN && mvBtnPin[arg] < mvPinN) {
        memcpy(mvSelMac, mvPins[mvBtnPin[arg]].mac, 6);
        mvSel = true;
      }
      return;
    case SCR_HOUSE:
      tapBlip();
      if (nav) {
        houseClear();
        showToast("Counts cleared");
      } else if (arg >= 0 && arg < HT_N) {
        houseSel = (uint8_t)arg;
        navigate(SCR_HOUSEL);
      }
      return;
    case SCR_HOUSEL:
      if (id == B_X) {
        tapBlip();
        houseTrack(hlTop + arg);
      }
      return;
    case SCR_CHAN:
      tapBlip();
      if (arg == 1) {
        if (chanOn)
          chanStop();
        else
          chanStart();
      } else if (nav)
        chanPaused = !chanPaused;
      return;
    case SCR_INSPECT:
      tapBlip();
      if (nav) {
        inspTab = (uint8_t)(arg - 1);
        peerSel = -1;
        sc.y = sc.v = 0;
      } else if (arg >= 100)
        arg == 103 ? (void)(peerSel = -1) : peerAct(arg == 101);
      else if (is && arg < is->pn)
        peerSel = arg;
      return;
    default:
      return;
  }
}
#if X_BTN_UI
// one button: ev 1 = TAP, 2 = HOLD, 3 = LONG. TAP moves the cursor or scrolls on, HOLD is the screen's own action, LONG goes back
static void xButton(int ev) {
  needRender = true;
  if (ev == 3) {
    goBack();
    return;
  }
  if (ev == 1) {
    tapBlip();
    if (screen == SCR_TOOLS) {
      xtCur = (uint8_t)((xtCur + 1) % imax(1, xtN));
      float want = (float)(xtCur * 48) - 60;
      sc.y = constrain(want, 0.0f, sc.max);
    } else if (screen == SCR_HOUSE || screen == SCR_HOUSEL) {
      bool list = screen == SCR_HOUSEL;
      xhCur = (xhCur + 1) % imax(1, list ? hlN : (int)houseOrdN);
      float want = (float)(xhCur * (list ? 44 : 48)) - 60;
      sc.y = constrain(want, 0.0f, sc.max);
    } else if (screen != SCR_MAP)
      sc.y = sc.y >= sc.max - 1 ? 0 : fminf(sc.max, sc.y + (contentBot() - contentTop()) * 0.7f);
    else
      mvZoom(-1);
    return;
  }
  switch (screen) {
    case SCR_TOOLS: toolsTap(xtCur); break;
    case SCR_GPS: xBtn(B_NAV, X_GPS ? 2 : 1); break;
    case SCR_MAP: xBtn(B_NAV, 2); break;
    case SCR_HOUSE:
      if (xhCur >= 0 && xhCur < houseOrdN)
        xBtn(B_X, (int8_t)houseOrd[xhCur]);
      break;
    case SCR_HOUSEL: houseTrack(xhCur); break;
    case SCR_CHAN: xBtn(B_NAV, 1); break;
    case SCR_INSPECT: xBtn(B_NAV, inspTab ? 1 : 2); break;
    default: break;
  }
}
#endif
static void xLoop(uint32_t now) {
  xBleDrain();
  ridTrackService(now);
#ifdef BOARD_FS_SD
  pcapService(now);
#endif
  if (chanOn)
    chanTick(now);
  static uint32_t drawn = 0;
  uint32_t ev = xRefreshMs(screen);
  if (ev && !sc.drag && now - drawn > ev) {
    drawn = now;
    needRender = true;
  }
}
