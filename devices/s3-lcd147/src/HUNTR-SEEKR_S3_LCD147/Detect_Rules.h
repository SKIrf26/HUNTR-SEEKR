// How a signal is judged. Works on Detect_Tables.h, uses no radio or screen code, and is the same file on every board,
// so tools/detection.py can run it on a computer against sample signals.
//
// 1. Every sign in a frame or advert is looked up: address block, network name or device name, company number, services, payload.
// 2. The strongest sign decides the type AND the confidence. A strong sign of one type never lends its confidence to another type.
// 3. Two separate Bluetooth signs of the same type, both at least MED, make it HIGH.
// 4. A name has to match as a whole word: "Axon Body 3" is a match, "Jaxon's iPhone" is not, and neither is "Axon's iPhone".
#pragma once
#include <ctype.h>
#include <stdint.h>
#include <string.h>

static bool ouiMatch(const SigOUI* t, int n, const uint8_t* mac, Family* fam, Conf* conf, const char** tag) {
  for (int i = 0; i < n; i++) {
    if (mac[0] == t[i].b0 && mac[1] == t[i].b1 && mac[2] == t[i].b2) {
      *fam = t[i].fam;
      *conf = t[i].conf;
      *tag = t[i].tag;
      return true;
    }
  }
  return false;
}
// first 'bits' bits of the address
static bool ouiMatchX(const SigOUIX* t, int n, const uint8_t* mac, Family* fam, Conf* conf, const char** tag) {
  for (int i = 0; i < n; i++) {
    int full = t[i].bits / 8, rem = t[i].bits % 8;
    if (memcmp(mac, t[i].p, full) != 0)
      continue;
    if (rem && ((mac[full] ^ t[i].p[full]) & (uint8_t)(0xFF << (8 - rem))))
      continue;
    *fam = t[i].fam;
    *conf = t[i].conf;
    *tag = t[i].tag;
    return true;
  }
  return false;
}
// a tiny pattern matcher: literals, [sets and ranges], . and \x escapes, the quantifiers ? * + {n} {n,} {n,m}, and the anchors ^ and $. Not case sensitive.
// (Alternation is expanded when the tables are generated, so there are no groups.)
static const char* rxAtomEnd(const char* p) {
  if (*p == '\\')
    return p[1] ? p + 2 : p + 1;
  if (*p == '[') {
    const char* q = p + 1;
    if (*q == ']')
      q++;
    while (*q && *q != ']')
      q++;
    return *q ? q + 1 : q;
  }
  return p + 1;
}
static bool rxAtomMatch(const char* a, const char* ae, char c) {
  c = (char)tolower((unsigned char)c);
  if (*a == '.')
    return true;
  if (*a == '\\') {
    char e = a[1];
    if (e == 'd')
      return isdigit((unsigned char)c) != 0;
    if (e == 's')
      return c == ' ';
    return tolower((unsigned char)e) == c;
  }
  if (*a == '[') {
    const char* q = a + 1;
    bool neg = false, in = false;
    if (*q == '^') {
      neg = true;
      q++;
    }
    const char* end = ae - 1;
    while (q < end) {
      if (q + 2 < end && q[1] == '-') {
        if (c >= tolower((unsigned char)q[0]) && c <= tolower((unsigned char)q[2]))
          in = true;
        q += 3;
      } else {
        if (tolower((unsigned char)*q) == c)
          in = true;
        q++;
      }
    }
    return in != neg;
  }
  return tolower((unsigned char)*a) == c;
}
static bool rxHere(const char* p, const char* s) {
  if (*p == 0)
    return true;
  if (*p == '$' && p[1] == 0)
    return *s == 0;
  const char* ae = rxAtomEnd(p);
  const char* q = ae;
  int mn = 1, mx = 1;
  if (*q == '?') {
    mn = 0;
    mx = 1;
    q++;
  } else if (*q == '*') {
    mn = 0;
    mx = 255;
    q++;
  } else if (*q == '+') {
    mn = 1;
    mx = 255;
    q++;
  } else if (*q == '{') {
    int a = 0, b = 0;
    const char* r = q + 1;
    while (isdigit((unsigned char)*r))
      a = a * 10 + (*r++ - '0');
    if (*r == ',') {
      r++;
      if (isdigit((unsigned char)*r)) {
        while (isdigit((unsigned char)*r))
          b = b * 10 + (*r++ - '0');
      } else
        b = 255;
    } else
      b = a;
    if (*r == '}') {
      mn = a;
      mx = b;
      q = r + 1;
    }
  }
  int n = 0;
  while (n < mx && s[n] && rxAtomMatch(p, ae, s[n]))
    n++;
  for (; n >= mn; n--)
    if (rxHere(q, s + n))
      return true;
  return false;
}
static bool rxMatch(const char* pat, const char* s) {
  if (*pat == '^')
    return rxHere(pat + 1, s);
  for (const char* t = s;; t++) {
    if (rxHere(pat, t))
      return true;
    if (!*t)
      break;
  }
  return false;
}
static bool patMatch(const SigPat* t, int n, const char* s, Family* fam, Conf* conf, const char** tag) {
  if (!s || !s[0])
    return false;
  bool hit = false;
  for (int i = 0; i < n; i++)
    if ((!hit || t[i].conf > *conf) && rxMatch(t[i].pat, s)) {
      *fam = t[i].fam;
      *conf = t[i].conf;
      *tag = t[i].tag;
      hit = true;
    }
  return hit;
}
// ASCII text inside the service-data parts (AD types 0x16, 0x20, 0x21) of an advertisement
static bool adTextFind(const uint8_t* p, int n, const char* text) {
  size_t tl = strlen(text);
  int i = 0;
  while (p && i + 1 < n) {
    int len = p[i];
    if (len == 0 || i + len + 1 > n)
      break;
    uint8_t type = p[i + 1];
    if (type == 0x16 || type == 0x20 || type == 0x21)
      for (int k = i + 2; k + (int)tl <= i + len + 1; k++)
        if (memcmp(p + k, text, tl) == 0)
          return true;
    i += len + 1;
  }
  return false;
}
static bool wordStart(const char* s, const char* at) {
  if (at == s)
    return true;
  unsigned char a = (unsigned char)at[-1], b = (unsigned char)at[0];
  return !isalnum(a) || (islower(a) && isupper(b));  // "MyFlock" counts as two words
}
static bool wordEnd(const char* needle, const char* end) {
  unsigned char last = (unsigned char)needle[strlen(needle) - 1], z = (unsigned char)end[0];
  if (!isalnum(last))
    return true;  // the needle brings its own separator, such as "Ring-"
  if ((z == '\'' && tolower((unsigned char)end[1]) == 's') || (z == 0xE2 && (unsigned char)end[1] == 0x80 && (unsigned char)end[2] == 0x99))
    return false;  // somebody's name: "Axon's iPhone"
  return !isalpha(z) || (islower((unsigned char)end[-1]) && isupper(z));
}
// the needle as a whole word anywhere in s, capitals ignored
static bool wordAt(const char* s, const char* needle) {
  size_t n = strlen(needle);
  for (const char* p = s; n && *p; p++) {
    size_t k = 0;
    while (k < n && p[k] && tolower((unsigned char)p[k]) == tolower((unsigned char)needle[k]))
      k++;
    if (k == n && wordStart(s, p) && wordEnd(needle, p + n))
      return true;
  }
  return false;
}
static bool textMatch(const SigText* t, int n, const char* s, Family* fam, Conf* conf) {
  if (!s || !s[0])
    return false;
  bool hit = false;
  for (int i = 0; i < n; i++)
    if ((!hit || t[i].conf > *conf) && wordAt(s, t[i].needle)) {
      *fam = t[i].fam;
      *conf = t[i].conf;
      hit = true;
    }
  return hit;
}

// ---- the verdict on one frame or advert ----
struct DetSign {
  bool hit;
  Family fam;
  Conf conf;
  const char* tag;
  const char* say;  // a readable name for a device that sends none
};
static void detAdd(DetSign& s, Family fam, Conf conf, const char* tag, const char* say) {
  if (!s.hit || conf > s.conf) {
    bool same = s.hit && s.fam == fam && s.conf >= CONF_MED;
    s.fam = fam;
    s.conf = same ? CONF_HIGH : conf;
    s.tag = tag;
    s.say = say;
    s.hit = true;
  } else if (s.fam == fam && conf >= CONF_MED && s.conf >= CONF_MED) {
    s.conf = CONF_HIGH;
    if (!s.say)
      s.say = say;
  }
}

// ---- Wi-Fi ----
// The probe request of Flock's Liteon radio ends with these four elements: Wi-Fi Alliance (50:6F:9A type 0x16, 03 01 03), HT (45),
// VHT (191), and Microsoft (00:50:F2 type 0x08). Drive-test signature published by colonelpanichacks/flock-you (MIT).
static bool detFlockProbe(const uint8_t* ie, int n) {
  static const uint8_t WFA[9] = {221, 7, 0x50, 0x6F, 0x9A, 0x16, 0x03, 0x01, 0x03};
  static const uint8_t MSF[9] = {221, 7, 0x00, 0x50, 0xF2, 0x08, 0x00, 0x00, 0x00};
  for (int i = 0; ie && i + 9 <= n; i++) {
    if (memcmp(ie + i, WFA, 9) != 0)
      continue;
    int k = i + 9;
    if (k + 2 > n || ie[k] != 45)
      continue;
    k += 2 + ie[k + 1];
    if (k + 2 > n || ie[k] != 191)
      continue;
    k += 2 + ie[k + 1];
    if (k + 9 <= n && memcmp(ie + k, MSF, 9) == 0 && n - (k + 9) <= 4)  // nothing after it but the frame check
      return true;
  }
  return false;
}
enum DetFrame : uint8_t { DET_OTHER = 0, DET_AP, DET_PROBE, DET_WILDPROBE, DET_FLOCKPROBE };
// mac: the sender or receiver. ssid: the network name in the frame, or "".
// kind: DET_AP beacon, probe response or scan result; DET_PROBE asks for a named network; DET_WILDPROBE asks for any network;
// DET_FLOCKPROBE is a DET_WILDPROBE that detFlockProbe() recognised.
static DetSign detWifi(const uint8_t* mac, const char* ssid, DetFrame kind) {
  DetSign s = {false, FAM_UNKNOWN, CONF_LOW, "OUI", nullptr};
  Family f;
  Conf c;
  const char* tag = nullptr;
  if (ouiMatch(WIFI_OUI, WIFI_OUI_N, mac, &f, &c, &tag) || ouiMatchX(WIFI_OUIX, WIFI_OUIX_N, mac, &f, &c, &tag)) {
    // Flock's radio modules (Liteon, USI, Qualcomm) are also in laptops, which send the same kind of probe:
    // asking for any network makes it a good sign, and only the full probe signature makes it a sure one.
    if (f == FAM_FLOCK && c == CONF_LOW && (!strcmp(tag, "FLOCK") || !strcmp(tag, "FLOCK-QCA")))
      c = kind == DET_FLOCKPROBE ? CONF_HIGH : (kind == DET_WILDPROBE ? CONF_MED : CONF_LOW);
    detAdd(s, f, c, tag, nullptr);
  }
  const char *t1 = "SSID", *t2 = nullptr;
  Family f2;
  Conf c2;
  bool a = textMatch(SSID_RULE, SSID_RULE_N, ssid, &f, &c), b = patMatch(SSID_PAT, SSID_PAT_N, ssid, &f2, &c2, &t2);
  if (b && (!a || c2 > c)) {
    f = f2;
    c = c2;
    t1 = t2;
  }
  if (a || b) {
    // a phone or laptop asking for a camera's network is not the camera. Flock cameras do ask for their own test network.
    if (kind == DET_PROBE && f != FAM_FLOCK)
      c = CONF_LOW;
    if (!s.hit || c >= s.conf) {
      s.fam = f;
      s.conf = c;
      s.tag = t1;
      s.hit = true;
    }
  }
  return s;
}

// ---- Bluetooth ----
// the n-th data field of a type in an advert, without its length and type bytes
static const uint8_t* adField(const uint8_t* p, int n, uint8_t type, int nth, int* len) {
  for (int i = 0; p && i + 1 < n;) {
    int l = p[i];
    if (l == 0 || i + l + 1 > n)
      break;
    if (p[i + 1] == type && nth-- == 0) {
      *len = l - 1;
      return p + i + 2;
    }
    i += l + 1;
  }
  return nullptr;
}
// a 16-bit service in the advert, in the service list or as service data. Remote ID and some tags send only the second kind.
static bool adHas16(const uint8_t* p, int n, uint16_t u) {
  int l = 0;
  const uint8_t* d;
  for (uint8_t t = 0x02; t <= 0x03; t++)
    for (int k = 0; (d = adField(p, n, t, k, &l)); k++)
      for (int q = 0; q + 1 < l; q += 2)
        if ((d[q] | (d[q + 1] << 8)) == u)
          return true;
  for (int k = 0; (d = adField(p, n, 0x16, k, &l)); k++)
    if (l >= 2 && (d[0] | (d[1] << 8)) == u)
      return true;
  return false;
}
// Axon's company number with Axon's own layout: 0x02, then a nine character serial number in capitals and digits
static bool detAxonSerial(const uint8_t* p, int n) {
  int l = 0;
  const uint8_t* d;
  for (int k = 0; (d = adField(p, n, 0xFF, k, &l)); k++) {
    if (l < 12 || d[0] != 0x4D || d[1] != 0x03 || d[2] != 0x02)
      continue;
    int q = 3;
    while (q < 12 && (isupper(d[q]) || isdigit(d[q])))
      q++;
    if (q == 12)
      return true;
  }
  return false;
}
// has16(uuid): asks the Bluetooth library too, for adverts it has pieced together from more than one packet.
// flockGatt: the advert lists Flock's accessory service e8ccbb38-9532-46a8-9fe5-1814df172e6f (colonelpanichacks/flock-you, MIT)
template <class HAS16>
static DetSign detBle(const uint8_t* mac, const char* name, const uint8_t* p, int n, uint16_t cid, uint8_t mtype, bool flockGatt, HAS16 has16) {
  DetSign s = {false, FAM_UNKNOWN, CONF_LOW, "BLE", nullptr};
  Family f;
  Conf c;
  const char* tag = nullptr;
  auto has = [&](uint16_t u) { return adHas16(p, n, u) || has16(u); };
  // a published Axon imitator (AxonCadabra) always sends this serial number
  if (adTextFind(p, n, "X87002FP4")) {
    detAdd(s, FAM_BT, CONF_MED, "AXON-FAKE", "Axon imitator");
    return s;
  }
  if (ouiMatch(BLE_OUI, BLE_OUI_N, mac, &f, &c, &tag) || ouiMatchX(BLE_OUIX, BLE_OUIX_N, mac, &f, &c, &tag))
    detAdd(s, f, c, tag, nullptr);
  if (textMatch(BLE_NAME, BLE_NAME_N, name, &f, &c))
    detAdd(s, f, c, "BNAME", nullptr);
  if (patMatch(BLE_PAT, BLE_PAT_N, name, &f, &c, &tag))
    detAdd(s, f, c, tag, nullptr);
  // one maker can list several of its services: that is one sign, so only the best of each type is added
  int raven = 0;
  for (int i = 0; i < BLE_UUID_N; i++) {
    if (!has(BLE_UUID[i].id))
      continue;
    if (BLE_UUID[i].id >= 0x3100 && BLE_UUID[i].id <= 0x3500)
      raven++;
    bool repeat = false;
    for (int k = 0; k < i && !repeat; k++)
      repeat = BLE_UUID[k].fam == BLE_UUID[i].fam && BLE_UUID[k].conf >= BLE_UUID[i].conf && has(BLE_UUID[k].id);
    if (repeat)
      continue;
    const char* say = nullptr;
    switch (BLE_UUID[i].id) {
      case 0xFEED:
      case 0xFEEC:
      case 0xFD84: say = "Tile"; break;
      case 0xFCB2: say = "Tracker (DULT)"; break;
      case 0xFD5A: say = "SmartTag"; break;
      case 0xFE33:
      case 0xFE65: say = "Chipolo"; break;
      case 0xFFFA: say = "RemoteID"; break;
      case 0xFD5F: break;
      default: say = BLE_UUID[i].tag;
    }
    detAdd(s, BLE_UUID[i].fam, BLE_UUID[i].conf, BLE_UUID[i].tag, say);
  }
  // Raven (Flock's gunshot sensor): two or more of its five custom services together is a firm sign, one alone only a hint.
  // The older 1.1.x firmware sent the Health and Location services instead: also only a hint.
  if (raven >= 2)
    detAdd(s, FAM_GUNSHOT, CONF_HIGH, "RAVEN", "Raven");
  else if (!s.hit && has(0x1809) && has(0x1819))
    detAdd(s, FAM_GUNSHOT, CONF_LOW, "RAVEN-OLD", "Raven 1.1?");
  // Axon body camera: the text BWCDEVICE in its service data, in either byte order
  if (adTextFind(p, n, "BWCDEVICE") || adTextFind(p, n, "ECIVEDCWB"))
    detAdd(s, FAM_AXON, CONF_HIGH, "BWC", "Axon body cam");
  // Axon sends its data under service 0xFE6B; just listing the number is weaker
  {
    int l = 0;
    const uint8_t* d;
    for (int k = 0; (d = adField(p, n, 0x16, k, &l)); k++)
      if (l > 2 && d[0] == 0x6B && d[1] == 0xFE)
        detAdd(s, FAM_AXON, CONF_HIGH, "FE6B", "Axon");
  }
  if (detAxonSerial(p, n))
    detAdd(s, FAM_AXON, CONF_HIGH, "AXON-SN", "Axon");
  // Find My (offline finding); type 0x10 is 'Nearby Info' that every iPhone/iPad/watch sends
  if (cid == 0x004C && mtype == 0x12)
    detAdd(s, FAM_TAG, CONF_HIGH, "FIND", "Apple Find");
  for (int i = 0; cid && i < BLE_CID_N; i++)
    if (BLE_CID[i].id == cid) {
      detAdd(s, BLE_CID[i].fam, BLE_CID[i].conf, BLE_CID[i].tag, cid == 0x067C ? "Tile" : nullptr);
      break;
    }
  if (flockGatt)
    detAdd(s, FAM_FLOCK, CONF_HIGH, "FLOCK-GATT", "Flock accessory");
  return s;
}
