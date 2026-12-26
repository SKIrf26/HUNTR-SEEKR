// names_core.h  -  "what is it" names for a Bluetooth LE advert, an 802.15.4 maker and a MAC prefix.
//
// Pure C++ (no Arduino), so it is built and tested on a PC as well as in the firmware.
// DISPLAY ONLY: nothing here raises an alert or changes what the detection tables do.
//
// What it reads (all of it is in the clear in the advert):
//   * Apple Continuity messages (AirPods and Beats model, Nearby Action and Nearby Info states)
//   * Microsoft Connected Devices beacon (what kind of device sent it)
//   * Google Fast Pair model ids and Samsung Easy Setup model bytes
//   * Matter commissioning adverts (vendor id)
//   * the Theengs Decoder device conditions and the Home Assistant Bluetooth matchers
//   * the Bluetooth appearance value
//   * a MAC prefix, through Home Assistant's own prefix list
//
// Facts about message layouts come from the furiousMAC Continuity research (the layouts are facts; no code is used),
// Microsoft's published [MS-CDP] beacon, the Google Fast Pair and Matter specifications. The Theengs condition
// interpreter below is a port of TheengsDecoder::checkDeviceMatch (GPL-3.0, same licence as this project).
#pragma once
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "htype.h"
#include "names_data.h"

// ------------------------------------------------------------------------------------------------------------
// small helpers
// ------------------------------------------------------------------------------------------------------------
// the nth AD structure of a given type; returns the value and its length (the type byte is not in it)
static inline const uint8_t* nmField(const uint8_t* p, int n, uint8_t type, int* len, int nth = 0) {
  int i = 0;
  while (i + 1 < n) {
    int l = p[i];
    if (!l || i + 1 + l > n)
      break;
    if (p[i + 1] == type && nth-- == 0) {
      *len = l - 1;
      return p + i + 2;
    }
    i += l + 1;
  }
  return nullptr;
}
static inline void nmHex(const uint8_t* d, int n, char* out) {
  static const char* H = "0123456789abcdef";
  for (int i = 0; i < n; i++) {
    out[2 * i] = H[d[i] >> 4];
    out[2 * i + 1] = H[d[i] & 15];
  }
  out[2 * n] = 0;
}
// * and ? only, case sensitive (what Home Assistant's fnmatch does for these patterns)
static bool nmGlob(const char* p, const char* s) {
  const char* star = nullptr;
  const char* ss = s;
  while (*s) {
    if (*p == '*') {
      star = p++;
      ss = s;
    } else if (*p == '?' || *p == *s) {
      p++;
      s++;
    } else if (star) {
      p = star + 1;
      s = ++ss;
    } else
      return false;
  }
  while (*p == '*')
    p++;
  return !*p;
}
static inline uint32_t nmBe24(const uint8_t* p) { return ((uint32_t)p[0] << 16) | ((uint32_t)p[1] << 8) | p[2]; }

// ------------------------------------------------------------------------------------------------------------
// Theengs condition interpreter (a port of TheengsDecoder::checkDeviceMatch, keeping its habits)
// ------------------------------------------------------------------------------------------------------------
struct NmTgIn {
  const char* svc;   // service data as lower case hex, without the service number
  const char* mfg;   // manufacturer data as lower case hex, company id first (little endian, as on air)
  const char* name;  // local name
  const char* uuid;  // service data number, "0x181a"
  const char* mac;   // "aa:bb:cc:dd:ee:ff" or null
};
#define NM_T_STR 0
#define NM_T_INT 1
#define NM_T_ARR 2
static inline uint32_t tgN(uint32_t a) { return NM_TG_E[a]; }
static inline int tgType(uint32_t a, int i) { return (i < 0 || (uint32_t)i >= tgN(a)) ? 3 : (int)(NM_TG_E[a + 1 + i] >> 24); }
static inline uint32_t tgVal(uint32_t a, int i) { return NM_TG_E[a + 1 + i] & 0xFFFFFF; }
static inline const char* tgStr(uint32_t a, int i) { return tgType(a, i) == NM_T_STR ? NM_TG_STR[tgVal(a, i)] : nullptr; }
static inline bool tgIsStr(uint32_t a, int i) { return tgType(a, i) == NM_T_STR; }
static inline bool tgIsInt(uint32_t a, int i) { return tgType(a, i) == NM_T_INT; }
static inline bool tgIsArr(uint32_t a, int i) { return tgType(a, i) == NM_T_ARR; }

static bool tgLenOk(size_t data_len, size_t def_min, uint32_t a, int* idx) {
  // the operator as text: its length decides between "index"/"contain" style tests and a length test
  size_t oplen = 0;
  const char* op = tgStr(a, *idx + 1);
  if (op)
    oplen = strlen(op);
  else if (tgIsInt(a, *idx + 1)) {
    uint32_t v = tgVal(a, *idx + 1);
    oplen = v >= 100000 ? 6 : v >= 10000 ? 5 : v >= 1000 ? 4 : v >= 100 ? 3 : v >= 10 ? 2 : 1;
  }
  if (oplen > 2)
    return data_len >= def_min;
  if (!tgIsInt(a, *idx + 2)) {
    *idx = -1;
    return false;
  }
  size_t req = tgVal(a, *idx + 2);
  *idx += 2;
  if (!op)
    return false;
  if (!strcmp(op, "=") && data_len == req) return true;
  if (!strcmp(op, ">=") && data_len >= req) return true;
  if (!strcmp(op, ">") && data_len > req) return true;
  if (!strcmp(op, "<=") && data_len <= req) return true;
  if (!strcmp(op, "<") && data_len < req) return true;
  return false;
}
static bool tgIdxOk(const char* s, size_t index, size_t len) {
  return s && strlen(s) >= index + len;
}
static bool tgMatch(uint32_t a, const NmTgIn& in) {
  const size_t MIN_SVC = 4, MIN_MFG = 10;
  bool match = false;
  int cond_size = (int)tgN(a);
  for (int i = 0; i < cond_size;) {
    if (tgIsArr(a, i)) {
      match = tgMatch(tgVal(a, i), in);
      if (++i < cond_size) {
        const char* o = tgStr(a, i);
        if (!match && o && *o == '|') {
        } else if (match && o && *o == '&') {
          match = false;
        } else
          break;
        i++;
      } else
        break;
    }
    const char* cmp = nullptr;
    const char* cs = tgStr(a, i);
    if (!cs)
      break;
    if (in.svc && strstr(cs, "servicedata")) {
      if (tgLenOk(strlen(in.svc), MIN_SVC, a, &i)) {
        cmp = in.svc;
        match = true;
      } else {
        match = false;
        if (i < 0)
          break;
      }
    } else if (in.mfg && strstr(cs, "manufacturerdata")) {
      if (tgLenOk(strlen(in.mfg), MIN_MFG, a, &i)) {
        cmp = in.mfg;
        match = true;
      } else {
        match = false;
        if (i < 0)
          break;
      }
    } else if (!in.mfg && strstr(cs, "no-mfgdata")) {
      match = true;
    } else if (in.name && strstr(cs, "name")) {
      cmp = in.name;
    } else if (in.uuid && strstr(cs, "uuid")) {
      cmp = in.uuid;
    } else {
      break;
    }

    if (!match && cmp == nullptr) {
      while (i < cond_size && *cs != '|') {
        ++i;
        if (!tgIsStr(a, i))
          continue;
        cs = tgStr(a, i);
      }
      if (i < cond_size && cs) {
        i++;
        continue;
      }
    }

    cs = tgStr(a, ++i);
    if (cmp && cs && *cs != '&' && *cs != '|') {
      if (cmp == in.uuid && !strncmp(cmp, "0x", 2))
        cmp += 2;
      if (strstr(cs, "contain")) {
        const char* needle = tgStr(a, ++i);
        match = needle && strstr(cmp, needle) != nullptr;
        i++;
      } else if (strstr(cs, "mac@index")) {
        size_t ci = tgVal(a, ++i);
        const size_t cl = 12;
        char norm[13], rev[13];
        const char* cmpmac = norm;
        if (!in.mac) {
          match = false;
          break;
        }
        size_t o = 0;
        for (const char* p = in.mac; *p && o < cl; ++p)
          if (*p != ':')
            norm[o++] = (char)((*p >= 'A' && *p <= 'Z') ? *p + 32 : *p);
        if (o != cl) {
          match = false;
          break;
        }
        norm[cl] = 0;
        if (strstr(cs, "revmac@index")) {
          // Theengs reverses the hex string byte by byte
          for (size_t k = 0; k < cl; k += 2) {
            rev[k] = norm[cl - 2 - k];
            rev[k + 1] = norm[cl - 1 - k];
          }
          rev[cl] = 0;
          cmpmac = rev;
        }
        if (!tgIdxOk(cmp, ci, cl)) {
          match = false;
          break;
        }
        match = strncmp(cmp + ci, cmpmac, cl) == 0;
        i++;
      } else if (strstr(cs, "index")) {
        size_t ci = tgVal(a, ++i);
        const char* want = tgStr(a, ++i);
        size_t cl = want ? strlen(want) : 0;
        if (!tgIdxOk(cmp, ci, cl)) {
          match = false;
          break;
        }
        bool inverse = false;
        if (want && *want == '!') {
          inverse = true;
          i++;
          want = tgStr(a, i);
        }
        if (want && strncmp(cmp + ci, want, cl) == 0)
          match = inverse ? false : true;
        else
          match = inverse ? true : false;
        i++;
      }
      cs = tgStr(a, i);
    }

    if (i < cond_size && cs) {
      if (!match && *cs == '|') {
        i++;
        continue;
      } else if (match && *cs == '&') {
        i++;
        match = false;
        continue;
      } else if (match) {
        while (i < cond_size && *cs != '&') {
          ++i;
          if (!tgIsStr(a, i))
            continue;
          cs = tgStr(a, i);
        }
        if (i < cond_size && cs) {
          i++;
          match = false;
          continue;
        }
      }
    }
    break;
  }
  return match;
}
// the first Theengs device that matches, or -1
static int nmTheengs(const NmTgIn& in) {
  if (!in.svc && !in.mfg && !in.name)
    return -1;
  for (int k = 0; k < NM_TG_N; k++)
    if (tgMatch(NM_TG[k].cond, in))
      return k;
  return -1;
}
static const char* nmTgKindName(uint8_t tc) {
  switch (tc) {
    case 1: return "temperature, humidity";
    case 2: return "temperature, humidity, more";
    case 3: return "probe thermometer";
    case 4: return "contact or motion sensor";
    case 5: return "scale";
    case 6: return "beacon";
    case 7: return "motion sensor";
    case 8: return "battery";
    case 9: return "plant sensor";
    case 10: return "tyre pressure";
    case 11: return "health";
    case 12: return "energy";
    case 13: return "window covering";
    case 14: return "switch";
    case 15: return "air quality";
    case 16: return "tracker";
    case 17: return "button";
    case 18: return "audio";
    case 19: return "wind";
    default: return nullptr;
  }
}

// ------------------------------------------------------------------------------------------------------------
// Home Assistant Bluetooth matchers
// ------------------------------------------------------------------------------------------------------------
static bool nmHasUuid(const uint8_t* p, int n, uint32_t u32, const uint8_t* u128) {
  static const uint8_t BASE[12] = {0x00, 0x10, 0x00, 0x00, 0x80, 0x00, 0x00, 0x80, 0x5F, 0x9B, 0x34, 0xFB};
  for (int ty = 0x02; ty <= 0x07; ty++) {
    int l = 0;
    for (int nth = 0;; nth++) {
      const uint8_t* v = nmField(p, n, (uint8_t)ty, &l, nth);
      if (!v)
        break;
      int w = (ty <= 3) ? 2 : (ty <= 5) ? 4 : 16;
      for (int i = 0; i + w <= l; i += w) {
        if (u128) {
          if (w == 16 && !memcmp(v + i, u128, 16))
            return true;
        } else if (w == 2) {
          if ((uint32_t)(v[i] | (v[i + 1] << 8)) == u32)
            return true;
        } else if (w == 4) {
          if ((uint32_t)(v[i] | (v[i + 1] << 8) | ((uint32_t)v[i + 2] << 16) | ((uint32_t)v[i + 3] << 24)) == u32)
            return true;
        } else if (!memcmp(v + i, BASE, 12)) {
          if ((uint32_t)(v[i + 12] | (v[i + 13] << 8) | ((uint32_t)v[i + 14] << 16) | ((uint32_t)v[i + 15] << 24)) == u32)
            return true;
        }
      }
    }
  }
  return false;
}
static bool nmHasSvcData(const uint8_t* p, int n, uint32_t u32) {
  int l = 0;
  for (int nth = 0;; nth++) {
    const uint8_t* v = nmField(p, n, 0x16, &l, nth);
    if (!v)
      break;
    if (l >= 2 && (uint32_t)(v[0] | (v[1] << 8)) == u32)
      return true;
  }
  for (int nth = 0;; nth++) {
    const uint8_t* v = nmField(p, n, 0x20, &l, nth);
    if (!v)
      break;
    if (l >= 4 && (uint32_t)(v[0] | (v[1] << 8) | ((uint32_t)v[2] << 16) | ((uint32_t)v[3] << 24)) == u32)
      return true;
  }
  return false;
}
// one rule: every key it has must match
static bool nmHaRule(const NmHaBt& r, const uint8_t* p, int n, const char* name) {
  if (r.has & NMB_NAME) {
    if (!name || !nmGlob(r.lname, name))
      return false;
  }
  if (r.has & (NMB_MID | NMB_MDATA)) {
    bool ok = false;
    int l = 0;
    for (int nth = 0; !ok; nth++) {
      const uint8_t* v = nmField(p, n, 0xFF, &l, nth);
      if (!v)
        break;
      if (l < 2 || (uint16_t)(v[0] | (v[1] << 8)) != r.mid)
        continue;
      if ((r.has & NMB_MDATA) && (l - 2 < r.mdn || memcmp(v + 2, r.md, r.mdn)))
        continue;
      ok = true;
    }
    if (!ok)
      return false;
  }
  if ((r.has & NMB_SUUID) && !nmHasUuid(p, n, r.suuid, r.sul))
    return false;
  if ((r.has & NMB_SDUUID) && !nmHasSvcData(p, n, r.sduuid))
    return false;
  return true;
}
// the index of the first rule that matches, or -1. Rules that look at a name, maker or maker data come before rules that
// only look at a service number.
static int nmHomeAssistantRule(const uint8_t* p, int n, const char* name) {
  for (int pass = 0; pass < 2; pass++)
    for (int k = 0; k < NM_HABT_N; k++) {
      bool specific = (NM_HABT[k].has & (NMB_NAME | NMB_MID | NMB_MDATA)) != 0;
      if (specific != (pass == 0))
        continue;
      if (nmHaRule(NM_HABT[k], p, n, name))
        return k;
    }
  return -1;
}
static int nmHomeAssistant(const uint8_t* p, int n, const char* name) {
  int k = nmHomeAssistantRule(p, n, name);
  return k < 0 ? -1 : NM_HABT[k].dom;
}
// a MAC prefix as Home Assistant knows it; mac is in reading order (aa:bb:cc ...)
static const char* nmMacName(const uint8_t* mac) {
  uint64_t v = 0;
  for (int i = 0; i < 6; i++)
    v = (v << 8) | mac[i];
  for (int k = 0; k < NM_HAMAC_N; k++) {
    int sh = (12 - NM_HAMAC[k].nib) * 4;
    if ((v >> sh) == NM_HAMAC[k].v)
      return NM_DOM[NM_HAMAC[k].dom].name;
  }
  return nullptr;
}

// ------------------------------------------------------------------------------------------------------------
// Apple Continuity
// ------------------------------------------------------------------------------------------------------------
struct NmN8 {
  uint8_t id;
  const char* n;
};
static const NmN8 NM_AP_ACTION[] = {
    {0x01, "Apple TV setup"}, {0x02, "Transfer phone number"}, {0x04, "Mobile backup"}, {0x05, "Apple Watch setup"},
    {0x06, "Apple TV pairing"}, {0x07, "Internet relay"}, {0x08, "Wi-Fi password share"}, {0x09, "New iPhone setup"},
    {0x0A, "Repair"}, {0x0B, "HomePod, speaker setup"}, {0x0C, "Apple Pay"}, {0x0D, "Home audio, HomeKit TV setup"},
    {0x0E, "Developer pairing"}, {0x0F, "Answered call"}, {0x10, "Ended call"}, {0x11, "DD ping"}, {0x12, "DD pong"},
    {0x13, "Remote auto fill"}, {0x14, "Companion link"}, {0x15, "Remote management"}, {0x16, "Remote auto fill pong"},
    {0x17, "Remote display"}, {0x19, "Apple TV audio sync"}, {0x1E, "Apple TV colour balance"}, {0x20, "Join this Apple TV"},
    {0x24, "Apple Vision Pro"}, {0x27, "Apple TV connecting"}, {0x2B, "Apple ID for Apple TV"}, {0x2F, "Sign in to other device"},
};
static const char* nmApAction(uint8_t t) {
  for (unsigned i = 0; i < sizeof(NM_AP_ACTION) / sizeof(NM_AP_ACTION[0]); i++)
    if (NM_AP_ACTION[i].id == t)
      return NM_AP_ACTION[i].n;
  return nullptr;
}
static const char* nmApActivity(uint8_t c) {
  switch (c) {
    case 0: return "activity not known";
    case 1: return "activity reporting off";
    case 3: return "idle, screen locked";
    case 5: return "audio playing, screen locked";
    case 7: return "just woken or unlocked";
    case 9: return "screen on, video playing";
    case 10: return "locked, watch notifications";
    case 11: return "in use";
    case 13: return "driving, CarPlay";
    case 14: return "on a call";
    default: return nullptr;
  }
}
struct NmN16 {
  uint16_t id;
  const char* n;
};
static const NmN16 NM_AP_PP[] = {
    {0x0220, "AirPods"}, {0x0F20, "AirPods 2"}, {0x1320, "AirPods 3"}, {0x0E20, "AirPods Pro"}, {0x1420, "AirPods Pro 2"},
    {0x0A20, "AirPods Max"}, {0x0320, "Powerbeats3"}, {0x0520, "BeatsX"}, {0x0620, "Beats Solo3"}, {0x0B20, "Powerbeats Pro"},
    {0x0C20, "Beats Solo Pro"}, {0x1120, "Beats Studio Buds"}, {0x1020, "Beats Flex"}, {0x0920, "Beats Studio3"},
    {0x1720, "Beats Studio Pro"}, {0x1220, "Beats Fit Pro"}, {0x1620, "Beats Studio Buds+"},
};
static const char* nmApModel(uint16_t be) {
  for (unsigned i = 0; i < sizeof(NM_AP_PP) / sizeof(NM_AP_PP[0]); i++)
    if (NM_AP_PP[i].id == be)
      return NM_AP_PP[i].n;
  return nullptr;
}
static const char* nmApColour(uint8_t c) {
  static const char* const N[] = {"white", "black", "red", "blue", "pink", "gray", "silver", "gold", "rose gold", "space gray",
                                  "dark blue", "light blue", "yellow"};
  return c < 13 ? N[c] : nullptr;
}
// the AirPods / Beats model out of a Proximity Pairing message; md is the maker data (company id first), i the offset of the
// message's type byte. Returns null if it is not a long enough pairing message.
static const char* nmApPairModel(const uint8_t* md, int ml, int i, uint8_t* colour) {
  // type 07, length, 01, model hi, model lo, status, battery, case, lid, colour
  if (i + 2 + 8 > ml || md[i] != 0x07 || md[i + 1] < 8 || md[i + 2] != 0x01)
    return nullptr;
  if (colour)
    *colour = md[i + 2 + 7];
  return nmApModel((uint16_t)((md[i + 3] << 8) | md[i + 4]));
}

// ------------------------------------------------------------------------------------------------------------
// Microsoft CDP beacon
// ------------------------------------------------------------------------------------------------------------
// md = maker data with the company id (06 00) first; byte 2 is the scenario (1), byte 3 the version and device type
static const char* nmMsDevice(const uint8_t* md, int ml, uint8_t* kind) {
  if (ml < 4 || md[2] != 0x01)
    return nullptr;
  switch (md[3] & 0x1F) {
    case 1: *kind = HT_GAMING; return "Xbox One";
    case 6: *kind = HT_PHONE; return "iPhone (Windows nearby sharing)";
    case 7: *kind = HT_TABLET; return "iPad (Windows nearby sharing)";
    case 8: *kind = HT_PHONE; return "Android (Windows nearby sharing)";
    case 9: *kind = HT_COMPUTER; return "Windows 10 PC";
    case 11: *kind = HT_PHONE; return "Windows phone";
    case 12: *kind = HT_COMPUTER; return "Linux PC";
    case 13: *kind = HT_HOME; return "Windows IoT";
    case 14: *kind = HT_TV; return "Surface Hub";
    case 15: *kind = HT_COMPUTER; return "Windows laptop";
    case 16: *kind = HT_TABLET; return "Windows tablet";
    default: *kind = HT_COMPUTER; return "Windows device";
  }
}

// ------------------------------------------------------------------------------------------------------------
// id tables
// ------------------------------------------------------------------------------------------------------------
static const char* nmFind32(const NmId32* t, int n, uint32_t id) {
  int lo = 0, hi = n - 1;
  while (lo <= hi) {
    int m = (lo + hi) / 2;
    if (t[m].id == id)
      return t[m].name;
    if (t[m].id < id)
      lo = m + 1;
    else
      hi = m - 1;
  }
  return nullptr;
}
static const char* nmCsaName(uint16_t id) {
  int lo = 0, hi = NM_CSA_N - 1;
  while (lo <= hi) {
    int m = (lo + hi) / 2;
    if (NM_CSA[m].id == id)
      return NM_CSA[m].name;
    if (NM_CSA[m].id < id)
      lo = m + 1;
    else
      hi = m - 1;
  }
  return nullptr;
}
// Bluetooth appearance: the exact value first, then its category. Returns the kind (255 if none) and a fixed label.
static uint8_t nmAppearance(uint16_t ap, const char** lab) {
  int lo = 0, hi = NM_APP_N - 1;
  while (lo <= hi) {
    int m = (lo + hi) / 2;
    if (NM_APP[m].v == ap) {
      *lab = NM_APP[m].name;
      return NM_APP[m].type;
    }
    if (NM_APP[m].v < ap)
      lo = m + 1;
    else
      hi = m - 1;
  }
  for (int k = 0; k < NM_APPCAT_N; k++)
    if (NM_APPCAT[k].cat == (ap >> 6)) {
      *lab = NM_APPCAT[k].name;
      return NM_APPCAT[k].type;
    }
  return 255;
}
// a kind for a Fast Pair model, from its name (Fast Pair is mostly audio)
static uint8_t nmFpKind(const char* n) {
  if (strstr(n, "Galaxy S") || strstr(n, "Phone") || strstr(n, "Gphones"))
    return HT_PHONE;
  if (strstr(n, "Flip") || strstr(n, "WONDERBOOM") || strstr(n, "SRS-") || strstr(n, "Nest Hub") || strstr(n, "Boom"))
    return HT_SPEAKER;
  if (strstr(n, "Android TV") || strstr(n, "Android Auto"))
    return HT_CAR;
  return HT_HEADPHONES;
}

// ------------------------------------------------------------------------------------------------------------
// the answer
// ------------------------------------------------------------------------------------------------------------
// source of a name, for the Inspect screen
enum { NMS_NONE, NMS_APPLE, NMS_MS, NMS_FASTPAIR, NMS_SAMSUNG, NMS_MATTER, NMS_THEENGS, NMS_HA, NMS_APPEAR };
struct NmHit {
  uint8_t kind;      // HType
  uint8_t src;       // NMS_*
  const char* lab;   // fixed text, safe to keep
  const char* more;  // optional second fixed text (the type, the model id ...), may be null
  uint16_t a, b;     // numbers for the detail line (Matter vendor and product)
};

static void nmHexName(const uint8_t* p, int n, char* name, int cap) {
  int l = 0;
  const uint8_t* d = nmField(p, n, 0x09, &l);
  if (!d)
    d = nmField(p, n, 0x08, &l);
  name[0] = 0;
  if (!d || l <= 0)
    return;
  if (l > cap - 1)
    l = cap - 1;
  for (int i = 0; i < l; i++)
    name[i] = (d[i] >= 32 && d[i] < 127) ? (char)d[i] : '_';
  name[l] = 0;
}

// the most specific thing known about this advert, or src NMS_NONE
static NmHit nmPlace(const uint8_t* p, int n, const uint8_t* mac /* reading order, may be null */) {
  NmHit h;
  memset(&h, 0, sizeof(h));
  h.kind = HT_UNKNOWN;
  int ml = 0;
  const uint8_t* md = nmField(p, n, 0xFF, &ml);
  uint16_t cid = (md && ml >= 2) ? (uint16_t)(md[0] | (md[1] << 8)) : 0;

  // Apple: the AirPods or Beats model
  if (md && cid == 0x004C) {
    for (int i = 2; i + 1 < ml; i += 2 + md[i + 1]) {
      if (md[i] == 0x07) {
        const char* m = nmApPairModel(md, ml, i, nullptr);
        if (m) {
          h.kind = HT_HEADPHONES;
          h.src = NMS_APPLE;
          h.lab = m;
          return h;
        }
      }
    }
  }
  // Microsoft nearby sharing beacon
  if (md && cid == 0x0006) {
    uint8_t k = HT_COMPUTER;
    const char* m = nmMsDevice(md, ml, &k);
    if (m) {
      h.kind = k;
      h.src = NMS_MS;
      h.lab = m;
      return h;
    }
  }
  // Samsung Easy Setup
  if (md && cid == 0x0075) {
    static const uint8_t BUDS[10] = {0x42, 0x09, 0x81, 0x02, 0x14, 0x15, 0x03, 0x21, 0x01, 0x09};
    if (ml >= 2 + 14 && !memcmp(md + 2, BUDS, 10)) {
      const char* m = nmFind32(NM_SAMSUNG_BUDS, NM_SAMSUNG_BUDS_N, ((uint32_t)md[12] << 16) | ((uint32_t)md[13] << 8) | md[15]);
      h.kind = HT_HEADPHONES;
      h.src = NMS_SAMSUNG;
      h.lab = m ? m : "Galaxy Buds";
      return h;
    }
    static const uint8_t WATCH[6] = {0x01, 0x00, 0x02, 0x00, 0x01, 0x01};
    if (ml >= 2 + 11 && !memcmp(md + 2, WATCH, 6) && md[2 + 9] == 0x43) {
      const char* m = nmFind32(NM_SAMSUNG_WATCH, NM_SAMSUNG_WATCH_N, md[2 + 10]);
      h.kind = HT_WATCH;
      h.src = NMS_SAMSUNG;
      h.lab = m ? m : "Galaxy Watch";
      return h;
    }
  }
  // service data: Fast Pair (3 byte model id) and Matter
  for (int nth = 0;; nth++) {
    int sl = 0;
    const uint8_t* s = nmField(p, n, 0x16, &sl, nth);
    if (!s)
      break;
    if (sl < 2)
      continue;
    uint16_t u = (uint16_t)(s[0] | (s[1] << 8));
    if (u == 0xFE2C && sl == 5) {
      const char* m = nmFind32(NM_FASTPAIR, NM_FASTPAIR_N, nmBe24(s + 2));
      h.src = NMS_FASTPAIR;
      h.lab = m ? m : "Fast Pair device";
      h.kind = m ? nmFpKind(m) : (uint8_t)HT_HEADPHONES;
      return h;
    }
    if (u == 0xFFF6 && sl >= 9 && s[2] == 0x00) {
      // opcode 0, discriminator and version (2), vendor id (2), product id (2), flags
      uint16_t vid = (uint16_t)(s[5] | (s[6] << 8)), pid = (uint16_t)(s[7] | (s[8] << 8));
      const char* v = nmCsaName(vid);
      h.src = NMS_MATTER;
      h.kind = HT_HOME;
      h.lab = v ? v : "Matter device";
      h.more = "Matter";
      h.a = vid;
      h.b = pid;
      return h;
    }
  }
  // Theengs
  char svc[2 * 62 + 1], mfg[2 * 62 + 1], nm[34], uu[8], mc[18];
  NmTgIn in;
  in.svc = in.mfg = in.name = in.uuid = in.mac = nullptr;
  int sl = 0;
  const uint8_t* s = nmField(p, n, 0x16, &sl);
  if (s && sl >= 2) {
    nmHex(s + 2, sl - 2 > 61 ? 61 : sl - 2, svc);
    snprintf(uu, sizeof(uu), "0x%04x", s[0] | (s[1] << 8));
    in.svc = svc;
    in.uuid = uu;
  }
  if (md && ml > 0) {
    nmHex(md, ml > 61 ? 61 : ml, mfg);
    in.mfg = mfg;
  }
  nmHexName(p, n, nm, sizeof(nm));
  if (nm[0])
    in.name = nm;
  if (mac) {
    snprintf(mc, sizeof(mc), "%02x:%02x:%02x:%02x:%02x:%02x", mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
    in.mac = mc;
  }
  int t = nmTheengs(in);
  if (t >= 0) {
    h.src = NMS_THEENGS;
    h.lab = NM_TG[t].label;
    h.more = nmTgKindName(NM_TG[t].tcode);
    h.kind = NM_TG[t].kind;
    return h;
  }
  // Home Assistant
  int d = nmHomeAssistant(p, n, nm[0] ? nm : nullptr);
  if (d >= 0) {
    h.src = NMS_HA;
    h.lab = NM_DOM[d].name;
    h.kind = NM_DOM[d].type == 255 ? (uint8_t)HT_HOME : NM_DOM[d].type;
    return h;
  }
  // appearance
  int al = 0;
  const uint8_t* ap = nmField(p, n, 0x19, &al);
  if (ap && al >= 2) {
    const char* l = nullptr;
    uint8_t k = nmAppearance((uint16_t)(ap[0] | (ap[1] << 8)), &l);
    if (k != 255) {
      h.src = NMS_APPEAR;
      h.kind = k;
      h.lab = l;
      return h;
    }
  }
  return h;
}
