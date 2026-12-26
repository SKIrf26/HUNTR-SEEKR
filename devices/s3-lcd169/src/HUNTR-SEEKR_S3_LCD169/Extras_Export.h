// Extras_Export.h  -  the richer session log, KML / GeoJSON / WiGLE files, the drone track and the frame capture's card side.
// Included after the ledger and its CSV helpers, before ledgerSave().
#pragma once

// what a drone and its pilot broadcast: kept apart from the ledger, because drones are few and the text is long
#define RIDX_N X_N(16, 6)
struct RidExtra {
  uint8_t mac[6];
  uint8_t flags;  // 1 = pilot position, 2 = drone position
  int32_t olat, olon;
  int16_t oalt, hdg;
  uint16_t spd10;
  uint32_t ms;
  char uasId[21], opId[21];
};
static RidExtra ridX[RIDX_N];
static const RidExtra* ridFind(const uint8_t* mac) {
  for (int i = 0; i < RIDX_N; i++)
    if (ridX[i].ms && !memcmp(ridX[i].mac, mac, 6))
      return &ridX[i];
  return nullptr;
}
static void xLedgerReset() {
  memset(ridX, 0, sizeof(ridX));
}
// where and when this device was heard: called with the radio lock held
static void xLedgerFix(LedgerEntry& e) {
  e.gutc = gsn.utc;
  e.galt = gsn.altOk ? (int16_t)lroundf(gsn.alt) : (int16_t)-32768;
  e.ghd10 = gsn.hdopOk ? (uint8_t)imin(255, (int)lroundf(gsn.hdop * 10.0f)) : 0;
  e.gsat = gsn.used;
}
// after every sighting: the place where the signal was strongest, and a drone's extra data (radio lock held)
static void xLedgerSeen(int i, const Contact& c) {
  LedgerEntry& e = ledger[i];
  if (gpsHave && (!(e.flags & 16) || c.rssi > e.brssi)) {
    e.blat = gpsLat;
    e.blon = gpsLon;
    e.brssi = c.rssi;
    e.flags |= 16;
  }
  if (gpsHave && !(e.flags & 1)) {  // first heard before the GPS had a fix
    e.lat = gpsLat;
    e.lon = gpsLon;
    e.flags |= 1;
    xLedgerFix(e);
  }
  if (!c.rid.flags)
    return;
  int k = 0;
  for (int j = 0; j < RIDX_N; j++) {
    if (ridX[j].ms && !memcmp(ridX[j].mac, c.mac, 6)) {
      k = j;
      break;
    }
    if (ridX[j].ms < ridX[k].ms)
      k = j;
  }
  RidExtra& r = ridX[k];
  if (memcmp(r.mac, c.mac, 6)) {
    memset(&r, 0, sizeof(r));
    memcpy(r.mac, c.mac, 6);
  }
  r.ms = millis() ? millis() : 1;
  if (c.rid.flags & 1)
    memcpy(r.uasId, c.rid.id, 21);
  if (c.rid.flags & 2) {
    r.hdg = c.rid.hdg;
    r.spd10 = c.rid.spd10;
    r.flags |= 2;
  }
  if (c.rid.flags & 4) {
    r.olat = c.rid.opLat;
    r.olon = c.rid.opLon;
    r.oalt = c.rid.opAlt;
    r.flags |= 1;
  }
#if X_BIG_RAM  // (the small board does not keep the operator ID)
  if (c.rid.flags & 8)
    memcpy(r.opId, c.rid.opId, 21);
#endif
}
static const char* radioName(uint8_t r) {
  return r == RAD_BLE ? "BLE" : (r == RAD_ZB ? "ZB" : "WIFI");
}
static const char* confName(uint8_t c) {
  return c >= CONF_HIGH ? "HIGH" : (c == CONF_MED ? "MED" : "LOW");
}
// the extra columns of the session log (header text: X_CSV_HEAD)
#define X_CSV_HEAD ",gps_alt_m,gps_hdop,gps_sats,gps_utc,best_lat,best_lon,best_here_rssi,rid_speed_ms,rid_heading,op_lat,op_lon,op_alt,op_id"
static void xLedgerCsv(File& f, int i) {
  const LedgerEntry& e = ledger[i];
  char b[96];
  if (e.flags & 1) {
    char ut[32];
    utcText(e.gutc, ut, sizeof(ut));
    if (e.galt != -32768)
      f.printf(",%d", (int)e.galt);
    else
      f.print(",");
    f.printf(",%.1f,%u,%s", e.ghd10 / 10.0f, (unsigned)e.gsat, ut);
  } else
    f.print(",,,,");
  if (e.flags & 16)
    f.printf(",%.6f,%.6f,%d", e.blat / 1e6, e.blon / 1e6, (int)e.brssi);
  else
    f.print(",,,");
  const RidExtra* r = ridFind(e.mac);
  if (r && (r->flags & 2))
    f.printf(",%.1f,%d", r->spd10 / 10.0f, (int)r->hdg);
  else
    f.print(",,");
  if (r && (r->flags & 1))
    f.printf(",%.7f,%.7f,%d", r->olat / 1e7, r->olon / 1e7, (int)r->oalt);
  else
    f.print(",,,");
  csvField(b, sizeof(b), r ? r->opId : "");
  f.printf(",%s\n", b);
}
static void xEsc(char* out, size_t n, const char* in, bool xml) {
  size_t o = 0;
  for (const char* p = in; *p && o + 7 < n; p++) {
    unsigned char c = (unsigned char)*p;
    const char* rep = nullptr;
    if (xml)
      rep = c == '&' ? "&amp;" : (c == '<' ? "&lt;" : (c == '>' ? "&gt;" : (c == '"' ? "&quot;" : nullptr)));
    else
      rep = c == '"' ? "\\\"" : (c == '\\' ? "\\\\" : nullptr);
    if (rep) {
      size_t l = strlen(rep);
      memcpy(out + o, rep, l);
      o += l;
    } else
      out[o++] = (c < 32 || c > 126) ? '?' : (char)c;
  }
  out[o] = 0;
}
static bool xSibling(char* out, size_t n, const char* ext) {  // "/skiscan_log_007.csv" -> "/skiscan_log_007" + ext
  snprintf(out, n, "%s", logPath);
  char* d = strrchr(out, '.');
  if (!d || (size_t)(d - out) + strlen(ext) + 1 > n)
    return false;
  strcpy(d, ext);
  return true;
}
static void xSaveKml() {
  char path[48];
  if (!xSibling(path, sizeof(path), ".kml"))
    return;
  File k = fsStore->open(path, FILE_WRITE);
  if (!k)
    return;
  k.print("<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n<kml xmlns=\"http://www.opengis.net/kml/2.2\"><Document><name>HUNTR/SEEKR session</name>\n");
  for (int i = 0; i < ledgerN; i++) {
    const LedgerEntry& e = ledger[i];
    const RidExtra* r = ridFind(e.mac);
    char nm[64], mc[20], t2[24], id[48];
    xEsc(nm, sizeof(nm), e.name[0] ? e.name : famName((Family)e.fam), true);
    macStr(e.mac, mc);
    tsFromMs(e.lastMs, t2, sizeof(t2));
    if (e.flags & 1)
      k.printf("<Placemark><name>%s</name><description>%s %s %s %s rssi %d hits %u last %s</description><Point><coordinates>%.6f,%.6f,0</coordinates></Point></Placemark>\n",
               nm, famName((Family)e.fam), e.method, radioName(e.radio), mc, (int)e.best, (unsigned)e.hits, t2, e.lon / 1e6, e.lat / 1e6);
    if (e.flags & 4) {
      xEsc(id, sizeof(id), r ? r->uasId : "", true);
      k.printf("<Placemark><name>%s drone</name><description>UAS ID %s mac %s last %s</description><Point><coordinates>%.7f,%.7f,%d</coordinates></Point></Placemark>\n",
               nm, id, mc, t2, e.rlon / 1e7, e.rlat / 1e7, (int)e.ralt);
    }
    if (r && (r->flags & 1)) {
      xEsc(id, sizeof(id), r->opId, true);
      k.printf("<Placemark><name>%s pilot</name><description>Operator ID %s last %s</description><Point><coordinates>%.7f,%.7f,%d</coordinates></Point></Placemark>\n",
               nm, id, t2, r->olon / 1e7, r->olat / 1e7, (int)r->oalt);
    }
  }
  k.print("</Document></kml>\n");
  k.close();
}
static void xSaveGeoJson() {
  char path[48];
  if (!xSibling(path, sizeof(path), ".geojson"))
    return;
  File g = fsStore->open(path, FILE_WRITE);
  if (!g)
    return;
  g.print("{\"type\":\"FeatureCollection\",\"features\":[\n");
  const char* sep = "";
  for (int i = 0; i < ledgerN; i++) {
    const LedgerEntry& e = ledger[i];
    const RidExtra* r = ridFind(e.mac);
    char nm[64], mc[20], t1[24], t2[24], id[48], ut[32];
    xEsc(nm, sizeof(nm), e.name[0] ? e.name : famName((Family)e.fam), false);
    macStr(e.mac, mc);
    tsFromMs(e.firstMs, t1, sizeof(t1));
    tsFromMs(e.lastMs, t2, sizeof(t2));
    if (e.flags & 1) {
      utcText(e.gutc, ut, sizeof(ut));
      g.printf("%s{\"type\":\"Feature\",\"geometry\":{\"type\":\"Point\",\"coordinates\":[%.6f,%.6f]},\"properties\":{\"name\":\"%s\",\"mac\":\"%s\",\"family\":\"%s\",\"type\":\"%s\",\"radio\":\"%s\",",
               sep, e.lon / 1e6, e.lat / 1e6, nm, mc, famName((Family)e.fam), e.method, radioName(e.radio));
      g.printf("\"best_rssi\":%d,\"hits\":%u,\"confidence\":\"%s\",\"first_seen\":\"%s\",\"last_seen\":\"%s\",\"gps_utc\":\"%s\"}}",
               (int)e.best, (unsigned)e.hits, confName(e.conf), t1, t2, ut);
      sep = ",\n";
    }
    if (e.flags & 4) {
      xEsc(id, sizeof(id), r ? r->uasId : "", false);
      g.printf("%s{\"type\":\"Feature\",\"geometry\":{\"type\":\"Point\",\"coordinates\":[%.7f,%.7f,%d]},\"properties\":{\"role\":\"drone\",\"name\":\"%s\",\"mac\":\"%s\",\"uas_id\":\"%s\",\"last_seen\":\"%s\"}}",
               sep, e.rlon / 1e7, e.rlat / 1e7, (int)e.ralt, nm, mc, id, t2);
      sep = ",\n";
    }
    if (r && (r->flags & 1)) {
      xEsc(id, sizeof(id), r->opId, false);
      g.printf("%s{\"type\":\"Feature\",\"geometry\":{\"type\":\"Point\",\"coordinates\":[%.7f,%.7f,%d]},\"properties\":{\"role\":\"pilot\",\"name\":\"%s\",\"mac\":\"%s\",\"operator_id\":\"%s\",\"last_seen\":\"%s\"}}",
               sep, r->olon / 1e7, r->olat / 1e7, (int)r->oalt, nm, mc, id, t2);
      sep = ",\n";
    }
  }
  g.print("\n]}\n");
  g.close();
}
// WiGLE upload format: one row per find with a GPS position and time. Only the finds are listed, not every network heard
static void xSaveWigle() {
  char path[48], line[420], ut[32];
  File f;
  for (int i = 0; i < ledgerN; i++) {
    const LedgerEntry& e = ledger[i];
    if (!(e.flags & 1) || e.radio == RAD_ZB || !e.gutc)
      continue;
    if (!f) {
      if (!xSibling(path, sizeof(path), "_wigle.csv"))
        return;
      f = fsStore->open(path, FILE_WRITE);
      if (!f)
        return;
      wigleHeader(line, sizeof(line), APP_VERSION);
      f.print(line);
    }
    utcText(e.gutc, ut, sizeof(ut));
    bool best = (e.flags & 16) != 0;
    if (wigleRow(line, sizeof(line), e.mac, e.name, e.radio == RAD_BLE, (int)e.ch, ut, best ? (int)e.brssi : (int)e.best,
                 (best ? e.blat : e.lat) / 1e6, (best ? e.blon : e.lon) / 1e6, (!best && e.galt != -32768) ? (int)e.galt : 0,
                 e.ghd10 ? wigleAccuracyM(e.ghd10) : 0) > 0)
      f.print(line);
  }
  if (f)
    f.close();
}
// after the session log was written: the map files next to it, when at least one find has a position
static void xLedgerExport() {
  bool any = false;
  for (int i = 0; i < ledgerN; i++)
    any = any || (ledger[i].flags & (1 | 4)) || ridFind(ledger[i].mac);
  if (!any)
    return;
  xSaveKml();
  xSaveGeoJson();
  xSaveWigle();
}

// ---- drone / pilot track: every Remote ID position heard, one CSV row each ---------------------------------------------
static void ridTrackService(uint32_t now) {
  struct Slot {
    uint8_t mac[6];
    int32_t lat, lon;
    uint32_t ms;
  };
  static Slot seen[8];
  static uint32_t last = 0, rows = 0;
  if (!ridTrackOn || !fsOk || !fsStore || (int32_t)(now - last) < 1000)
    return;
  last = now;
  struct Pend {
    uint8_t mac[6];
    RidInfo r;
  } pend[4];
  int np = 0;
  portENTER_CRITICAL(&mux);
  for (int i = 0; i < nContacts && np < 4; i++)
    if ((contacts[i].rid.flags & 2) && (int32_t)(now - contacts[i].lastMs) < 3000) {
      memcpy(pend[np].mac, contacts[i].mac, 6);
      pend[np++].r = contacts[i].rid;
    }
  portEXIT_CRITICAL(&mux);
  File f;
  for (int k = 0; k < np && rows < 30000; k++) {
    const RidInfo& r = pend[k].r;
    int s = 0;
    bool known = false;
    for (int j = 0; j < 8; j++) {
      if (seen[j].ms && !memcmp(seen[j].mac, pend[k].mac, 6)) {
        s = j;
        known = true;
        break;
      }
      if (seen[j].ms < seen[s].ms)
        s = j;
    }
    // a hovering drone: a row every 15 s; a moving one every 2 s (1e-7 degrees is about 1.1 cm)
    uint32_t dt = now - seen[s].ms;
    if (known && (dt < 2000 || (abs(r.lat - seen[s].lat) + abs(r.lon - seen[s].lon) < 300 && dt < 15000)))
      continue;
    if (!f) {
      uint64_t u = 0, t = 0;
      if (fsSpace(&u, &t) && t > u && (t - u) < 65536ULL)
        return;
      char path[40];
      snprintf(path, sizeof(path), "/skiscan_rid_%03d.csv", sessionId < 1 ? 1 : sessionId);
      bool had = fsStore->exists(path);
      f = fsStore->open(path, FILE_APPEND);
      if (!f)
        return;
      if (!had)
        f.println("time,uas_id,mac,drone_lat,drone_lon,alt_m,speed_ms,heading,op_lat,op_lon,op_id,rx_lat,rx_lon");
    }
    memcpy(seen[s].mac, pend[k].mac, 6);
    seen[s].lat = r.lat;
    seen[s].lon = r.lon;
    seen[s].ms = now ? now : 1;
    char mc[20], ui[48], oi[48], op[40] = ",", rx[40] = ",";
    macStr(pend[k].mac, mc);
    csvField(ui, sizeof(ui), (r.flags & 1) ? r.id : "");
#if X_BIG_RAM
    csvField(oi, sizeof(oi), (r.flags & 8) ? r.opId : "");
#else
    oi[0] = 0;
#endif
    if (r.flags & 4)
      snprintf(op, sizeof(op), "%.7f,%.7f", r.opLat / 1e7, r.opLon / 1e7);
    if (gpsHave)
      snprintf(rx, sizeof(rx), "%.6f,%.6f", gpsLat / 1e6, gpsLon / 1e6);
    f.printf("%s,%s,%s,%.7f,%.7f,%d,%.1f,%d,%s,%s,%s\n", timeStr(), ui, mc, r.lat / 1e7, r.lon / 1e7, (int)r.alt,
             r.spd10 / 10.0f, (int)r.hdg, op, oi, rx);
    rows++;
  }
  if (f)
    f.close();
}

// ---- frame capture, the card side ----------------------------------------------------------------------------------------
// Off at every start. While a Wi-Fi group is armed and scanning, the frames the radio hears go to skiscan_pcap_<session>_<part>.pcap
// (classic pcap with a radiotap header: opens in Wireshark). Management frames are kept up to 384 bytes, data frames cut to 96.
#define PCAP_FILE_MAX (24UL * 1024UL * 1024UL)
static bool pcapOpen = false;
static uint32_t pcapFileBytes = 0, pcapFlushAt = 0;
static File pcapFile;
static bool pcapCardOk() {
#ifdef BOARD_FS_SD
  return fsOk && fsStore == (fs::FS*)&SD;
#else
  return false;
#endif
}
static void pcapClose() {
  if (pcapOpen)
    pcapFile.close();
  pcapOpen = false;
}
static void pcapStop(const char* why) {
  pcapFull = true;
  pcapClose();
  showToast(why);
}
static void pcapPause() {  // the log files are about to be deleted: let go of the open one
  pcapClose();
}
static bool pcapOpenNext() {
  char nm[40];
  for (int part = 1; part < 100; part++) {
    snprintf(nm, sizeof(nm), "/skiscan_pcap_%03d_%02d.pcap", sessionId < 1 ? 1 : sessionId, part);
    if (fsStore->exists(nm))
      continue;
    pcapFile = fsStore->open(nm, FILE_WRITE);
    if (!pcapFile)
      return false;
    uint8_t gh[PCAP_GLOBAL_LEN];
    pcapGlobalHeader(gh);
    pcapFile.write(gh, sizeof(gh));
    pcapFileBytes = PCAP_GLOBAL_LEN;
    return pcapOpen = true;
  }
  return false;
}
// swap the buffers and write the one that was filling
static void pcapWrite(uint32_t now) {
  pcapFlushAt = now;
  portENTER_CRITICAL(&mux);
  uint8_t* out = pcapBuf[pcapCurIx];
  uint32_t n = pcapNCur;
  pcapCurIx = pcapCurIx ^ 1;
  pcapNCur = 0;
  portEXIT_CRITICAL(&mux);
  if (!n)
    return;
  static uint32_t freeChkAt = 0;
  if (!pcapOpen || (int32_t)(now - freeChkAt) > 60000) {  // (asking a big card for its free space is slow: not on every write)
    freeChkAt = now;
    uint64_t u = 0, t = 0;
    if (fsSpace(&u, &t) && t > u && (t - u) < 1048576ULL) {
      pcapStop("Capture stopped: card nearly full");
      return;
    }
  }
  if (!pcapOpen || pcapFileBytes + n > PCAP_FILE_MAX) {
    pcapClose();
    if (!pcapOpenNext()) {
      pcapStop("Capture: cannot open a file");
      return;
    }
  }
  size_t w = pcapFile.write(out, n);
  pcapFile.flush();
  pcapFileBytes += (uint32_t)w;
  if (w != n)
    pcapStop("Capture: write failed, stopped");
}
static void pcapService(uint32_t now) {
  if (!pcapMode || pcapFull || !pcapNCur)
    return;
  if (pcapNCur > PCAP_BUF / 2 || (int32_t)(now - pcapFlushAt) > 2000)
    pcapWrite(now);
}
static void pcapFree() {
  for (int i = 0; i < 2; i++) {
    free(pcapBuf[i]);
    pcapBuf[i] = nullptr;
  }
}
static void pcapCycle() {
  uint8_t next = (uint8_t)((pcapMode + 1) % 3);
  if (!next) {
    if (!pcapFull)
      pcapWrite(millis());  // keep what was heard before switching off
    portENTER_CRITICAL(&mux);  // (the sniffer runs on another task: it must not see a freed buffer)
    pcapMode = 0;
    portEXIT_CRITICAL(&mux);
    delay(5);
    pcapClose();
    pcapFree();
    showToast("Frame capture off");
    return;
  }
  if (!pcapCardOk()) {
    showToast("Frame capture needs the SD card");
    return;
  }
  if (!pcapMode) {
    uint32_t keep = X_BIG_RAM ? 30000 : 16000;  // leave room for Wi-Fi, Bluetooth and the phone page
    if (!X_PSRAM && ESP.getFreeHeap() < 2 * PCAP_BUF + keep) {
      showToast("Capture: not enough memory now");
      return;
    }
    for (int i = 0; i < 2; i++)
      pcapBuf[i] = (uint8_t*)xAlloc(PCAP_BUF);
    if (!pcapBuf[0] || !pcapBuf[1]) {
      pcapFree();
      showToast("Capture: not enough memory now");
      return;
    }
    pcapNCur = 0;
    pcapPkts = pcapDrop = 0;
    pcapMs0 = millis();
    pcapEpoch0 = (rtcOk && !rtcApprox) ? epochFromCivil(clk.y, clk.mo, clk.d, clk.h, clk.mi, clk.s) : gsn.utc;
  }
  pcapFull = false;
  pcapMode = next;
  showToast(pcapMode == 1 ? "Capture: management frames" : "Capture: every frame heard");
}
