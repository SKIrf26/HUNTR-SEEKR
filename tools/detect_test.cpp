// Sample signals for Detect_Rules.h, run on a computer by:  python3 tools/detection.py check
// detect_types.h is made from the sketch by that script (the Family, Conf and Sig types).
#include "detect_types.h"
#include "Detect_Tables.h"
#include "Detect_Rules.h"

#include <cstdio>
#include <string>
#include <vector>

static int bad = 0, run = 0;
static void expect(const char* what, const DetSign& s, Family fam, int conf) {
  run++;
  bool ok = fam == FAM_UNKNOWN ? !s.hit : (s.hit && s.fam == fam && s.conf == conf);
  if (ok)
    return;
  bad++;
  printf("WRONG %-48s got hit=%d family=%d confidence=%d (%s), expected family=%d confidence=%d\n", what, s.hit, s.fam, s.conf, s.tag, fam, conf);
}
static std::vector<uint8_t> hex(const char* t) {
  std::vector<uint8_t> v;
  for (; *t; t++) {
    if (*t == ' ' || *t == ':')
      continue;
    unsigned x = 0;
    sscanf(t, "%2x", &x);
    v.push_back((uint8_t)x);
    t++;
  }
  return v;
}
static void wifi(const char* what, const char* mac, const char* ssid, DetFrame k, Family f, int c = 0) {
  expect(what, detWifi(hex(mac).data(), ssid, k), f, c);
}
struct Ad {  // builds an advert the way a device would
  std::vector<uint8_t> p;
  Ad& add(uint8_t type, std::vector<uint8_t> d) {
    p.push_back((uint8_t)(d.size() + 1));
    p.push_back(type);
    p.insert(p.end(), d.begin(), d.end());
    return *this;
  }
  Ad& list16(uint16_t u) { return add(0x03, {(uint8_t)u, (uint8_t)(u >> 8)}); }
  Ad& data16(uint16_t u, std::string t) {
    std::vector<uint8_t> d = {(uint8_t)u, (uint8_t)(u >> 8)};
    d.insert(d.end(), t.begin(), t.end());
    return add(0x16, d);
  }
  Ad& maker(uint16_t c, std::string t) {
    std::vector<uint8_t> d = {(uint8_t)c, (uint8_t)(c >> 8)};
    d.insert(d.end(), t.begin(), t.end());
    return add(0xFF, d);
  }
  Ad& name(std::string t) { return add(0x09, std::vector<uint8_t>(t.begin(), t.end())); }
};
static DetSign judge(const Ad& a, const char* mac) {
  std::string name;
  int l = 0;
  const uint8_t* d = adField(a.p.data(), (int)a.p.size(), 0x09, 0, &l);
  if (d)
    name.assign((const char*)d, l);
  uint16_t cid = 0;
  uint8_t mt = 0;
  d = adField(a.p.data(), (int)a.p.size(), 0xFF, 0, &l);
  if (d && l >= 2)
    cid = d[0] | (d[1] << 8);
  if (d && l >= 3)
    mt = d[2];
  return detBle(hex(mac).data(), name.c_str(), a.p.data(), (int)a.p.size(), cid, mt, false, [](uint16_t) { return false; });
}
static const char* RND = "5A1122334455";  // a random phone address
static void ble(const char* what, const Ad& a, Family f, int c = 0, const char* mac = RND) { expect(what, judge(a, mac), f, c); }

int main() {
  const int L = CONF_LOW, M = CONF_MED, H = CONF_HIGH;
  // ---- false Axon reports ----
  for (const char* n : {"Jaxon's iPhone", "JAXON", "Saxon", "Maxon Motor", "Paxon WiFi", "Klaxon", "Axon's iPhone", "Axon\xE2\x80\x99s iPhone", "Axonometric"})
    ble(n, Ad().name(n), FAM_UNKNOWN), wifi(n, "5A1122334455", n, DET_AP, FAM_UNKNOWN);
  ble("Nordic address is not Axon", Ad().name("x"), FAM_UNKNOWN, 0, "F4CE36112233");
  wifi("Wistron Neweb module is not Axon", "2824FF112233", "", DET_OTHER, FAM_UNKNOWN);
  wifi("LAB3-printer", "5A1122334455", "LAB3-printer", DET_AP, FAM_UNKNOWN);
  ble("Axon imitator", Ad().data16(0xFE6C, std::string("\x01") + "X87002FP4"), FAM_BT, M);
  ble("TASER number, no serial", Ad().maker(0x034D, "\x01\x02\x03"), FAM_AXON, L);
  // ---- real Axon ----
  ble("Axon Body 3 (name)", Ad().name("Axon Body 3"), FAM_AXON, M);
  ble("Axon serial number", Ad().maker(0x034D, std::string("\x02") + "X60A12345"), FAM_AXON, H);
  ble("Axon service data", Ad().data16(0xFE6B, "\x01\x02\x03"), FAM_AXON, H);
  ble("Axon service listed", Ad().list16(0xFE6B), FAM_AXON, M);
  ble("Axon name and service listed", Ad().list16(0xFC81).name("Axon Body 4"), FAM_AXON, H);
  ble("BWCDEVICE", Ad().data16(0x1234, "BWCDEVICE"), FAM_AXON, H);
  ble("BWCDEVICE reversed", Ad().data16(0x1234, "ECIVEDCWB"), FAM_AXON, H);
  ble("Axon address", Ad().add(0x01, {6}), FAM_AXON, H, "0025DF112233");
  wifi("Axon address", "0025DF112233", "", DET_OTHER, FAM_AXON, H);
  wifi("AB3-1A2B3C", "5A1122334455", "AB3-1A2B3C", DET_AP, FAM_AXON, H);
  wifi("AB3-Guest", "5A1122334455", "AB3-Guest", DET_AP, FAM_AXON, M);
  // ---- Flock ----
  wifi("Flock's own block", "B41E52112233", "", DET_OTHER, FAM_FLOCK, H);
  wifi("Liteon laptop, data", "70C94E112233", "", DET_OTHER, FAM_FLOCK, L);
  wifi("Liteon, probe for any network", "70C94E112233", "", DET_WILDPROBE, FAM_FLOCK, M);
  wifi("Liteon, Flock probe signature", "70C94E112233", "", DET_FLOCKPROBE, FAM_FLOCK, H);
  wifi("ELSAG block stays a hint on any probe", "0040DE112233", "", DET_WILDPROBE, FAM_FLOCK, L);
  wifi("Sony player block", "F8A2D6112233", "", DET_WILDPROBE, FAM_UNKNOWN);
  wifi("SSID Flock-1A2B3C", "5A1122334455", "Flock-1A2B3C", DET_AP, FAM_FLOCK, H);
  wifi("SSID Flock", "5A1122334455", "Flock", DET_AP, FAM_FLOCK, H);
  wifi("SSID test_flck", "5A1122334455", "test_flck", DET_PROBE, FAM_FLOCK, H);
  wifi("Flockhart Family WiFi", "5A1122334455", "Flockhart Family WiFi", DET_AP, FAM_UNKNOWN);
  wifi("The Flock Church", "5A1122334455", "The Flock Church", DET_AP, FAM_FLOCK, M);
  wifi("Liteon laptop sharing a Ring- network", "70C94E112233", "Ring-1a2b", DET_AP, FAM_RING, M);
  ble("Penguin-2090900347", Ad().name("Penguin-2090900347"), FAM_FLOCK, H);
  ble("FS Ext Battery", Ad().name("FS Ext Battery"), FAM_FLOCK, H);
  ble("Penguins fan phone", Ad().name("Penguins fan"), FAM_UNKNOWN);
  ble("Flock battery maker number", Ad().maker(0x09C8, "123"), FAM_FLOCK, H);
  // Flock probe signature: rates, extended capabilities, then the four elements
  std::string wfa = "DD07506F9A16030103", ht = "2D02AAAA", vht = "BF02BBBB", ms = "DD070050F208000000";
  auto sig = [&](std::string t) { auto v = hex(t.c_str()); return detFlockProbe(v.data(), (int)v.size()); };
  auto yes = [&](const char* w, bool got, bool want) { run++; if (got != want) { bad++; printf("WRONG %s\n", w); } };
  yes("Flock probe", sig("000001020204" + wfa + ht + vht + ms), true);
  yes("Flock probe, other element behind it", sig("0000" + wfa + ht + vht + ms + "7F080102030405060708"), false);
  yes("Flock probe without VHT", sig("0000" + wfa + ht + ms), false);
  yes("cut short", sig("0000" + wfa + "2DFF"), false);
  // ---- names that only contain a brand ----
  for (const char* n : {"Honest Cafe", "FinestHotel", "Textile Shop", "Reptile House", "Spring-Guest", "Valenet", "Marlow", "Charlotte", "Barloworld", "Gemini-Lab", "Prefab2", "Parrotfish"})
    wifi(n, "5A1122334455", n, DET_AP, FAM_UNKNOWN);
  for (const char* n : {"Textile", "Tiles R Us", "Reptile", "Adjira", "MyTileset"})
    ble(n, Ad().name(n), FAM_UNKNOWN);
  wifi("Nest Cafe", "5A1122334455", "Nest Cafe", DET_AP, FAM_NEST, L);
  // ---- cameras ----
  wifi("Tapo_C200_1234", "5A1122334455", "Tapo_C200_1234", DET_AP, FAM_TAPO, H);
  wifi("Tapo_Cam_1234, own address", "001122334455", "Tapo_Cam_1234", DET_AP, FAM_TAPO, H);
  wifi("WYZE_CAM", "001122334455", "WYZE_1234ABCD", DET_AP, FAM_WYZE, M);
  wifi("Hikvision block", "4419B6112233", "", DET_OTHER, FAM_CAM, M);
  wifi("Phone asking for a drone's network", "001122334455", "DJI-MINI2-1234", DET_PROBE, FAM_DRONE, L);
  wifi("DJI drone network", "001122334455", "DJI-MINI2-1234", DET_AP, FAM_DRONE, H);
  // ---- Bluetooth services ----
  ble("Remote ID as service data only", Ad().data16(0xFFFA, std::string("\x0D\x01\x02", 3)), FAM_DRONE, H);
  ble("HM-10 serial module", Ad().list16(0xFFE0).name("HMSoft"), FAM_UNKNOWN);
  ble("DJI company number", Ad().maker(0x08AA, "123"), FAM_DRONE, M);
  ble("One Raven service", Ad().list16(0x3100), FAM_GUNSHOT, L);
  ble("Two Raven services", Ad().list16(0x3100).list16(0x3400), FAM_GUNSHOT, H);
  ble("Old Raven", Ad().list16(0x1809).list16(0x1819), FAM_GUNSHOT, L);
  ble("Quest headset", Ad().maker(0x058E, "123"), FAM_GLASS, L);
  ble("Ray-Ban Meta", Ad().list16(0xFD5F), FAM_GLASS, H);
  ble("Tile as service data", Ad().data16(0xFEED, "123"), FAM_TAG, H);
  ble("SmartTag", Ad().data16(0xFD5A, "123"), FAM_TAG, H);
  ble("Chipolo", Ad().list16(0xFE65), FAM_TAG, M);
  ble("iPhone nearby info", Ad().maker(0x004C, "\x10\x05"), FAM_UNKNOWN);
  ble("Find My", Ad().maker(0x004C, "\x12\x19"), FAM_TAG, H);
  // ---- broken adverts must not be read past their end ----
  for (int n = 0; n < 200000; n++) {
    static uint32_t r = 1;
    std::vector<uint8_t> v;
    int len = (r = r * 1664525u + 1013904223u) >> 27;
    for (int i = 0; i < len; i++)
      v.push_back((uint8_t)((r = r * 1664525u + 1013904223u) >> 24) & (i % 3 ? 0xFF : 0x1F));
    Ad a;
    a.p = v;
    judge(a, RND);
    detFlockProbe(v.data(), len);
  }
  printf("%d sample signals, %d wrong\n", run, bad);
  return bad != 0;
}
