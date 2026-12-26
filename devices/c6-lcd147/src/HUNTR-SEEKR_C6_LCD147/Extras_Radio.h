// Extras_Radio.h  -  the listening side of INSPECT, BT HOUSE and the frame capture. Included just before the Wi-Fi sniffer callback.
// Everything here only listens: no frame is ever sent and nothing is ever connected to.
#pragma once
#include "export_core.h"
#if X_MAKERS
#include "Vendors.h"
#endif

#if X_MAKERS
static const char* vnName(uint16_t i) {
  // the names are packed (see Vendors.h). Unpacked into one of 4 buffers, so up to 4 names can be in use at once
  static char out[4][28];
  static uint8_t turn = 0;
  char* o = out[turn = (uint8_t)((turn + 1) & 3)];
  uint32_t p = VN_OFF[i / VN_STEP];
  for (int k = i % VN_STEP; k > 0; p++)
    if (!VN_POOL[p])
      k--;
  uint8_t st[40];
  int n = 0;
  for (; VN_POOL[p]; p++) {
    int sp = 0;
    st[sp++] = VN_POOL[p];
    while (sp) {
      uint8_t c = st[--sp];
      if (c < 128) {
        if (n < 27)
          o[n++] = (char)c;
      } else if (sp < 38) {
        st[sp++] = VN_PAIR[(c - 128) * 2 + 1];
        st[sp++] = VN_PAIR[(c - 128) * 2];
      }
    }
  }
  o[n] = 0;
  return o;
}
// binary search in one address-block table (big-endian keys of kb bytes), newest IEEE list
static int xFindKey(const uint8_t* keys, int n, int kb, uint64_t v) {
  int lo = 0, hi = n - 1;
  while (lo <= hi) {
    int mid = (lo + hi) >> 1;
    uint64_t kv = 0;
    for (int i = 0; i < kb; i++)
      kv = (kv << 8) | keys[mid * kb + i];
    if (kv == v)
      return mid;
    if (kv < v)
      lo = mid + 1;
    else
      hi = mid - 1;
  }
  return -1;
}
static const char* makerOfOui(const uint8_t* o) {
  int i = xFindKey(OUI_L_KEY, OUI_L_N, 3, ((uint32_t)o[0] << 16) | ((uint32_t)o[1] << 8) | o[2]);
  return i < 0 ? nullptr : vnName(OUI_L_NM[i]);
}
// the maker of a hardware address (nullptr for a random address, or one that is not in the lists)
static const char* makerOf(const uint8_t* m) {
  if (m[0] & 0x02)
    return nullptr;
  uint64_t v = ((uint64_t)m[0] << 28) | ((uint64_t)m[1] << 20) | ((uint64_t)m[2] << 12) | ((uint64_t)m[3] << 4) | (uint64_t)(m[4] >> 4);
  int i = xFindKey(OUI_S_KEY, OUI_S_N, 5, v);  // 36-bit blocks (small makers)
  if (i >= 0)
    return vnName(OUI_S_NM[i]);
  uint32_t v28 = (uint32_t)(v >> 8);
  int lo = 0, hi = OUI_M_N - 1;  // 28-bit blocks
  while (lo <= hi) {
    int mid = (lo + hi) >> 1;
    uint32_t kv = OUI_M_KEY[mid];
    if (kv == v28)
      return vnName(OUI_M_NM[mid]);
    if (kv < v28)
      lo = mid + 1;
    else
      hi = mid - 1;
  }
  return makerOfOui(m);
}
static const char* btServiceName(uint16_t id) {
  int lo = 0, hi = BT_SV_N - 1;
  while (lo <= hi) {
    int mid = (lo + hi) >> 1;
    uint16_t k = BT_SV_ID[mid];
    if (k == id)
      return BN_POOL + BN_OFF[BT_SV_NM[mid]];
    if (k < id)
      lo = mid + 1;
    else
      hi = mid - 1;
  }
  return nullptr;
}
#else
static const char* makerOfOui(const uint8_t*) {
  return nullptr;
}
static const char* makerOf(const uint8_t*) {
  return nullptr;
}
static const char* btServiceName(uint16_t) {
  return nullptr;
}
#endif

// ---- a device picked from the LINKS list: kept in the contact list so Track can follow it, whatever the armed groups ----
static void linkUpsert(const uint8_t* mac, int8_t rssi, uint8_t ch, const char* label, bool heard = true) {
  if (!mac)
    return;
  portENTER_CRITICAL(&mux);
  int idx = findContact(mac);
  uint32_t now = millis();
  if (idx < 0) {
    if (nContacts >= (int)(sizeof(contacts) / sizeof(contacts[0]))) {
      int oldest = -1;
      for (int i = 0; i < nContacts; i++) {
        if (hunting && macEq(contacts[i].mac, huntMac))
          continue;
        if (oldest < 0 || contacts[i].lastMs < contacts[oldest].lastMs)
          oldest = i;
      }
      idx = oldest < 0 ? 0 : oldest;
    } else
      idx = nContacts++;
    Contact& c = contacts[idx];
    memset(&c, 0, sizeof(Contact));
    memcpy(c.mac, mac, 6);
    c.fam = FAM_WIFI;
    c.conf = CONF_LOW;
    c.radio = RAD_WIFI;
    c.peak = rssi;
    c.ema = rssi;
    c.firstMs = now;
    strncpy(c.label, "WIFI", 19);
    strncpy(c.method, "LINK", 15);
    if (label && label[0])
      strncpy(c.nick, label, 23);
  } else
    contacts[idx].ema += 0.35f * ((float)rssi - contacts[idx].ema);
  Contact& c = contacts[idx];
  c.rssi = rssi;
  if (rssi > c.peak)
    c.peak = rssi;
  if (ch) {
    c.ch = ch;
    c.chOk = 1;
  }
  c.lastMs = heard ? now : now - 4000;  // not heard yet: Track starts in 'searching'
  c.hits++;
  portEXIT_CRITICAL(&mux);
}

// ---- what was heard from the tracked device --------------------------------------------------------------------------
static RawAdv rawB[2];
static uint8_t rawBn = 0;
static uint32_t rawBCount = 0;
static RawFrame rawW[2];  // [0] the network's own beacon / probe answer, [1] what the device itself asked as a client
static uint32_t rawWCount[2];
static InspPeer peerT[PEER_N];
static uint8_t peerN = 0;
static uint32_t pkCnt[4];  // frames: all, management, data, to everyone
static bool tgtIsAp = false;
static bool xHuntBle = false;  // the tracked device is a Bluetooth one
static void inspReset() {
  portENTER_CRITICAL(&mux);
  memset(rawB, 0, sizeof(rawB));
  memset(rawW, 0, sizeof(rawW));
  memset(rawWCount, 0, sizeof(rawWCount));
  memset(peerT, 0, sizeof(peerT));
  memset(pkCnt, 0, sizeof(pkCnt));
  rawBn = peerN = 0;
  rawBCount = 0;
  tgtIsAp = false;
  portEXIT_CRITICAL(&mux);
}
static void rawBleNote(const uint8_t* pl, int n, int8_t rssi, uint8_t atype) {
  if (!pl || n <= 0)
    return;
  uint8_t cl = (uint8_t)(n > RAWB_MAX ? RAWB_MAX : n);
  portENTER_CRITICAL(&mux);
  rawBCount++;
  int slot = -1;
  for (int i = 0; i < rawBn; i++)
    if (rawB[i].len == cl && !memcmp(rawB[i].d, pl, cl))
      slot = i;
  if (slot < 0) {
    slot = rawBn < 2 ? rawBn++ : ((int32_t)(rawB[0].ms - rawB[1].ms) <= 0 ? 0 : 1);
    memcpy(rawB[slot].d, pl, cl);
    rawB[slot].len = cl;
    rawB[slot].cut = n > RAWB_MAX;
  }
  rawB[slot].rssi = rssi;
  rawB[slot].atype = atype;
  rawB[slot].ms = millis();
  portEXIT_CRITICAL(&mux);
}
static void peerNote(const uint8_t* x, uint8_t fl, int8_t rssi) {
  int slot = -1;
  for (int i = 0; i < peerN; i++)
    if (macEq(peerT[i].mac, x)) {
      slot = i;
      break;
    }
  if (slot < 0) {
    if (peerN < PEER_N)
      slot = peerN++;
    else {  // full: the quietest one that is not the access point makes room
      for (int i = 0; i < PEER_N; i++)
        if (!(peerT[i].flags & PF_AP) && (slot < 0 || peerT[i].cnt < peerT[slot].cnt))
          slot = i;
      if (slot < 0)
        return;
    }
    memset(&peerT[slot], 0, sizeof(InspPeer));
    memcpy(peerT[slot].mac, x, 6);
    peerT[slot].rssi = 127;
  }
  InspPeer& p = peerT[slot];
  p.flags |= fl;
  if (p.cnt < 65535)
    p.cnt++;
  p.ms = millis();
  if (rssi != 127)
    p.rssi = rssi;
}
// a Wi-Fi frame while a Wi-Fi device is being tracked
static void inspWifiFrame(const uint8_t* p, int len, int8_t rssi, uint8_t ch) {
  const uint8_t *a1 = p + 4, *a2 = p + 10, *a3 = p + 16;
  bool t2 = macEq(a2, huntMac);
  if (!t2 && !macEq(a1, huntMac) && !macEq(a3, huntMac))
    return;
  uint8_t ft = p[0] & 0xFC, type = (p[0] >> 2) & 3, ds = p[1] & 3;
  portENTER_CRITICAL(&mux);
  if (t2) {
    int k = (ft == 0x80 || ft == 0x50) ? 0 : ((ft == 0x40 || ft == 0x00 || ft == 0x20) ? 1 : -1);
    if (k >= 0) {
      rawWCount[k]++;
      RawFrame& r = rawW[k];
      r.len = (uint16_t)len;
      r.ch = ch;
      r.rssi = rssi;
      r.ms = millis();
      memcpy(r.d, p, len > RAWW_MAX ? RAWW_MAX : len);
    }
  }
  pkCnt[0]++;
  if (type == 0)
    pkCnt[1]++;
  else if (type == 2)
    pkCnt[2]++;
  if ((a1[0] & 1) && t2)
    pkCnt[3]++;
  const uint8_t* bssid = type == 0 ? a3 : (ds == 1 ? a1 : (ds == 2 ? a2 : nullptr));
  if (bssid && macEq(bssid, huntMac))
    tgtIsAp = true;
  const uint8_t* xs[3] = {a1, a2, a3};
  for (int i = 0; i < 3; i++) {
    const uint8_t* x = xs[i];
    if (macEq(x, huntMac) || (x[0] & 1))
      continue;
    bool dup = false;
    for (int j = 0; j < i; j++)
      dup = dup || macEq(xs[j], x);
    if (dup)
      continue;
    uint8_t fl = (bssid && macEq(x, bssid)) ? PF_AP : 0;
    peerNote(x, fl | (i < 2 ? PF_DIRECT : PF_VIA), i == 1 ? rssi : (int8_t)127);
  }
  portEXIT_CRITICAL(&mux);
  if (linkTgt && t2)
    linkUpsert(huntMac, rssi, ch, nullptr);
}

// ---- de-authentication detail: who, to whom, and why -----------------------------------------------------------------
#define DEAUTH_N 6
static DeauthInfo dInfo[DEAUTH_N];
static void deauthNote(const uint8_t* src, const uint8_t* dst, uint16_t reason, bool dis) {
  if (src[0] & 0x01)
    return;
  uint32_t now = millis();
  portENTER_CRITICAL(&mux);
  int k = -1;
  for (int i = 0; i < DEAUTH_N; i++)
    if (dInfo[i].used && macEq(dInfo[i].mac, src))
      k = i;
  if (k < 0) {  // a new sender takes the quietest slot, so a busy flood is not pushed out by a stray frame
    uint32_t best = 0xFFFFFFFFu;
    for (int i = 0; i < DEAUTH_N; i++) {
      uint32_t tot = dInfo[i].used ? dInfo[i].nDe + dInfo[i].nDis : 0;
      if (tot < best) {
        best = tot;
        k = i;
      }
    }
    memset(&dInfo[k], 0, sizeof(DeauthInfo));
    dInfo[k].used = 1;
    memcpy(dInfo[k].mac, src, 6);
    dInfo[k].firstMs = now;
  }
  DeauthInfo& d = dInfo[k];
  d.lastMs = now;
  if (dis)
    d.nDis++;
  else
    d.nDe++;
  if (dst[0] & 0x01)
    d.nBc++;
  else {
    d.nUni++;
    int j = -1;
    for (int i = 0; i < d.nd; i++)
      if (macEq(d.dst[i], dst))
        j = i;
    if (j < 0 && d.nd < 3) {
      j = d.nd++;
      memcpy(d.dst[j], dst, 6);
    }
    if (j < 0)
      d.nOther++;
    else if (d.dn[j] < 65535)
      d.dn[j]++;
  }
  int r = 0;
  for (int i = 1; i < 3; i++)  // the slot of this reason, else the least used one
    if ((d.rn[i] && d.rs[i] == reason) || (!(d.rn[r] && d.rs[r] == reason) && d.rn[i] < d.rn[r]))
      r = i;
  if (!d.rn[r] || d.rs[r] != reason) {
    d.rs[r] = reason;
    d.rn[r] = 0;
  }
  if (d.rn[r] < 65535)
    d.rn[r]++;
  portEXIT_CRITICAL(&mux);
}
static bool deauthGet(const uint8_t* mac, DeauthInfo* out) {
  bool ok = false;
  portENTER_CRITICAL(&mux);
  for (int i = 0; i < DEAUTH_N && !ok; i++)
    if (dInfo[i].used && macEq(dInfo[i].mac, mac)) {
      *out = dInfo[i];
      ok = true;
    }
  portEXIT_CRITICAL(&mux);
  return ok;
}

// ---- frame capture: the radio side copies one frame into the buffer that is filling ------------------------------------
static uint8_t* pcapBuf[2] = {nullptr, nullptr};
static volatile uint8_t pcapCurIx = 0;
static volatile uint32_t pcapNCur = 0, pcapPkts = 0, pcapDrop = 0;
static uint32_t pcapMs0 = 0, pcapEpoch0 = 0;
static bool pcapFull = false;
static void pcapTap(const wifi_promiscuous_pkt_t* pkt, const uint8_t* p, int len) {
  if (!pcapBuf[0] || !pcapBuf[1] || pcapFull)
    return;
  int ty = pcapFrameType(p, len);
  if (pcapMode == 1 && ty != 0)
    return;
  int cap = imin(len, ty == 0 ? 384 : 96);
  uint32_t dt = millis() - pcapMs0;
  portENTER_CRITICAL(&mux);
  uint32_t n0 = pcapNCur;
  int n = pcapRecord(pcapBuf[pcapCurIx] + n0, (int)(PCAP_BUF - n0), pcapEpoch0 + dt / 1000UL, (dt % 1000UL) * 1000UL, p, cap,
                     len, cap < len, pkt->rx_ctrl.rssi, (uint8_t)pkt->rx_ctrl.channel);
  if (n > 0) {
    pcapNCur = n0 + (uint32_t)n;
    pcapPkts = pcapPkts + 1;
  } else
    pcapDrop = pcapDrop + 1;
  portEXIT_CRITICAL(&mux);
}

// every management / data frame the sniffer hears while something is armed
static void xWifiFrame(const void* pk, const uint8_t* p, int len, int8_t rssi, uint8_t ch) {
  if (pcapMode)
    pcapTap((const wifi_promiscuous_pkt_t*)pk, p, len);
  uint8_t ft = p[0] & 0xFC;
  if ((ft == 0xC0 || ft == 0xA0) && len >= 26)
    deauthNote(p + 10, p + 4, (uint16_t)(p[24] | (p[25] << 8)), ft == 0xA0);
  if (hunting && !xHuntBle)
    inspWifiFrame(p, len, rssi, ch);
}

// ---- Bluetooth adverts: queued by the Bluetooth task, sorted by the main loop -----------------------------------------
#include "house_bt.h"
// (boards that already queue their adverts call xBleAdv from the main loop: no second queue there)
#ifndef X_HAS_BLEADV
#define XQ_N 16
static BleAdv xQ[XQ_N];
static volatile uint8_t xQHead = 0, xQTail = 0;
#endif
static void xBleOne(const BleAdv& a) {
  houseNote(a);
  // tracking a device picked in BT HOUSE: no signature matches it, so its signal is fed in here
  if (hunting && xTrackRaw && macEq(a.mac, huntMac))
    upsert(a.mac, FAM_BT, CONF_LOW, RAD_BLE, a.rssi, 0, nullptr, "BT");
}
static void xBleAdv(const uint8_t* mac, uint8_t atype, int rssi, const uint8_t* pay, int n) {
  if (hunting && xHuntBle && macEq(mac, huntMac))
    rawBleNote(pay, n, (int8_t)rssi, atype);
#ifdef X_HAS_BLEADV
  BleAdv a;
#else
  uint8_t h = xQHead, nx = (uint8_t)((h + 1) % XQ_N);
  if (nx == xQTail)
    return;  // full: this one is heard again in a moment
  BleAdv& a = xQ[h];
#endif
  memcpy(a.mac, mac, 6);
  a.atype = atype;
  a.rssi = (int8_t)rssi;
  a.plen = (uint8_t)(!pay || n < 0 ? 0 : (n > BLE_PAY_MAX ? BLE_PAY_MAX : n));
  if (a.plen)
    memcpy(a.pay, pay, a.plen);
#ifdef X_HAS_BLEADV
  xBleOne(a);
#else
  __sync_synchronize();
  xQHead = nx;
#endif
}
static void xBleDrain() {
#ifndef X_HAS_BLEADV
  for (int k = 0; k < 8 && xQTail != xQHead; k++) {
    xBleOne(xQ[xQTail]);
    __sync_synchronize();
    xQTail = (uint8_t)((xQTail + 1) % XQ_N);
  }
#endif
}
