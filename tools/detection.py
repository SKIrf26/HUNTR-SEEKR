#!/usr/bin/env python3
"""Keeps the detection rules and the device database honest. Needs Python 3.9+ and, for the sample signals, g++.

  python3 tools/detection.py check       the rules are the same file on every board, the tables hold no doubles,
                                         the database is up to date, and every sample signal is judged as expected
  python3 tools/detection.py database    write docs/device-database again after a change to the tables
  python3 tools/detection.py sync BOARD  copy the detection files of one board (a folder name in devices/) to the others
"""
import collections
import csv
import glob
import io
import os
import re
import shutil
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "docs", "device-database")
SHARED = ["Detect_Tables.h", "Detect_Rules.h", "Vendors.h", "names_data.h", "names_core.h", "house_bt.h", "htype.h"]
GROUP = {"FLOCK": "ALPR", "GUNSHOT": "ALPR", "AXON": "AXON", "BODYCAM": "AXON", "POLICE": "AXON", "RING": "CAMS", "WYZE": "CAMS",
         "TAPO": "CAMS", "REOLINK": "CAMS", "EUFY": "CAMS", "NEST": "CAMS", "CAM": "CAMS", "GLASS": "GLASS", "DRONE": "DRONE",
         "BT": "BT", "TAG": "TAGS", "WIFI": "WIFI"}
ORDER = ["ALPR", "AXON", "CAMS", "GLASS", "DRONE", "TAGS", "BT", "WIFI"]
TITLE = {"ALPR": "ALPR: plate readers and gunshot sensors", "AXON": "AXON: body cameras, in-car video, police equipment",
         "CAMS": "CAMS: cameras and doorbells", "GLASS": "GLASS: camera glasses", "DRONE": "DRONE: drones",
         "TAGS": "TAGS: trackers", "BT": "BT: other Bluetooth devices", "WIFI": "WIFI: other Wi-Fi devices"}

# Signs that are decided in code instead of in a table: group, type, radio, what is looked at, value, confidence, shown as
CODE = [
    ("ALPR", "FLOCK", "Wi-Fi", "probe signature", "Flock module address + probe for any network ending in elements 221:506F9A16030103, 45, 191, 221:0050F208000000", "HIGH", "FLOCK-PROBE"),
    ("ALPR", "FLOCK", "Wi-Fi", "probe", "Flock module address (rows tagged FLOCK or FLOCK-QCA) + probe for any network", "MED", "WILDPROBE"),
    ("ALPR", "FLOCK", "Bluetooth", "128-bit service", "e8ccbb38-9532-46a8-9fe5-1814df172e6f", "HIGH", "FLOCK-GATT"),
    ("ALPR", "GUNSHOT", "Bluetooth", "two services", "any two of 0x3100 0x3200 0x3300 0x3400 0x3500", "HIGH", "RAVEN"),
    ("ALPR", "GUNSHOT", "Bluetooth", "two services", "0x1809 and 0x1819, nothing else recognised", "LOW", "RAVEN-OLD"),
    ("AXON", "AXON", "Bluetooth", "service data text", "BWCDEVICE (or reversed: ECIVEDCWB)", "HIGH", "BWC"),
    ("AXON", "AXON", "Bluetooth", "service data", "0xFE6B carrying data", "HIGH", "FE6B"),
    ("AXON", "AXON", "Bluetooth", "manufacturer data", "0x034D, then 0x02 and a nine character serial number (capitals and digits)", "HIGH", "AXON-SN"),
    ("BT", "BT", "Bluetooth", "service data text", "X87002FP4: the fixed serial number of a published Axon imitator", "MED", "AXON-FAKE"),
    ("DRONE", "DRONE", "Wi-Fi", "Remote ID beacon", "vendor element FA:0B:BC type 0x0D (ASTM F3411)", "HIGH", "RID"),
    ("DRONE", "DRONE", "Wi-Fi", "Remote ID, Wi-Fi Aware", "action frame to 51:6F:9A:01:00:00", "HIGH", "RID"),
    ("TAGS", "TAG", "Bluetooth", "manufacturer data", "0x004C (Apple) message type 0x12: Find My", "HIGH", "FIND"),
    ("TAGS", "TAG", "Bluetooth", "service data", "0xFEAA frame type 0x40 or 0x41: Google Find Hub", "MED", "FINDHUB"),
    ("BT", "BT", "Bluetooth", "service", "0x3081 black, 0x3082 white, 0x3083 clear case; 0x3080 colour not set (MED)", "HIGH", "FLIPPER"),
    ("BT", "BT", "Bluetooth", "name", "Flipper", "MED", "FLIPPER"),
    ("BT", "BT", "Bluetooth", "address", "80:E1:26  80:E1:27  0C:FA:22", "LOW", "FLIPPER"),
    ("BT", "BT", "Bluetooth", "name", "HC-03 HC-05 HC-06 HC-08 HC05 HC06 LINVOR RNBT-xxxx (the whole name): possible card skimmer", "MED", "SKIMMER"),
    ("BT", "BT", "Bluetooth", "behaviour", "the same Apple, Fast Pair or Swift Pair advert from 10 addresses within 3 s", "MED", "BLESPAM"),
    ("BT", "BT", "Bluetooth", "manufacturer data", "0x004C type 0x02 length 0x15", "LOW", "IBEACON"),
    ("BT", "BT", "Bluetooth", "service data", "0xFEAA frame type 0x00, 0x10, 0x20 or 0x30", "LOW", "EDDYSTONE"),
    ("BT", "BT", "Bluetooth", "manufacturer data", "code BEAC", "LOW", "ALTBEACON"),
    ("BT", "BT", "Bluetooth", "service", "0xFE2C", "LOW", "FASTPAIR"),
    ("BT", "BT", "Bluetooth", "service", "0x1827 or 0x1828", "LOW", "MESH"),
    ("WIFI", "WIFI", "Wi-Fi", "behaviour", "15 or more deauthentication or disassociation frames from one sender within 1 s", "MED", "DEAUTH"),
    ("WIFI", "WIFI", "Wi-Fi", "behaviour", "one name on an open and on a protected access point of different makers", "MED", "TWIN"),
    ("WIFI", "WIFI", "Wi-Fi", "behaviour", "one sender answers for 5 or more network names within 30 s", "MED", "KARMA"),
]


def read(p):
    with open(p, encoding="utf-8") as f:
        return f.read()


def boards():
    return sorted(os.path.basename(os.path.dirname(os.path.dirname(os.path.dirname(p)))) for p in glob.glob(os.path.join(ROOT, "devices", "*", "src", "*", "*.ino")))


def sketch(board):
    return glob.glob(os.path.join(ROOT, "devices", board, "src", "*", "*.ino"))[0]


def folder(board):
    return os.path.dirname(sketch(board))


def body(src, name):
    m = re.search(r"static const [^=;]*\b" + name + r"\[[^\]]*\](?: PROGMEM)? = \{(.*?)\n?\s*\};", src, re.S)
    return re.sub(r"^\s*//.*$", "", m[1], flags=re.M)


def tables(src):
    """every table row as (table, radio, looks at, value, family, confidence, tag, note)"""
    rows = []
    note = r"[ \t]*,?[ \t]*(?://[ \t]*(.*))?"
    fc = r"FAM_(\w+),\s*CONF_(\w+)"
    for t, radio in (("WIFI_OUI", "Wi-Fi"), ("BLE_OUI", "Bluetooth")):
        for m in re.finditer(r"\{(0x\w\w),\s*(0x\w\w),\s*(0x\w\w),\s*" + fc + r',\s*"([^"]*)"\}' + note, body(src, t)):
            rows.append((t, radio, "address", ":".join(x[2:].upper() for x in m.group(1, 2, 3)), m[4], m[5], m[6], m[7] or ""))
    for t, radio in (("WIFI_OUIX", "Wi-Fi"), ("BLE_OUIX", "Bluetooth")):
        for m in re.finditer(r"\{\{([^}]*)\},\s*(\d+),\s*" + fc + r',\s*"([^"]*)"\}' + note, body(src, t)):
            if m[2] != "0":
                h = "".join("%02X" % int(x, 16) for x in m[1].split(","))[: int(m[2]) // 4]
                rows.append((t, radio, m[2] + "-bit address", ":".join(h[i : i + 2] for i in range(0, len(h), 2)), m[3], m[4], m[5], m[6] or ""))
    for t, radio, what in (("SSID_RULE", "Wi-Fi", "network name, word"), ("BLE_NAME", "Bluetooth", "name, word")):
        for m in re.finditer(r'\{"([^"]+)",\s*' + fc + r"\}" + note, body(src, t)):
            rows.append((t, radio, what, m[1], m[2], m[3], "SSID" if t == "SSID_RULE" else "BNAME", m[4] or ""))
    for t, radio, what in (("SSID_PAT", "Wi-Fi", "network name, pattern"), ("BLE_PAT", "Bluetooth", "name, pattern")):
        for m in re.finditer(r'\{"([^"]+)",\s*' + fc + r',\s*"([^"]*)"\}' + note, body(src, t)):
            rows.append((t, radio, what, m[1].replace("\\\\", "\\"), m[2], m[3], m[4], m[5] or ""))
    for t, what in (("BLE_CID", "company number"), ("BLE_UUID", "service")):
        for m in re.finditer(r"\{(0x\w+),\s*" + fc + r',\s*"([^"]*)"\}' + note, body(src, t)):
            if int(m[1], 16):
                rows.append((t, "Bluetooth", what, m[1], m[2], m[3], m[4], m[5] or ""))
    return rows


def address_makers(src):
    """the packed IEEE list of Vendors.h: {hex prefix: name}"""
    num = lambda n: [int(x, 0) for x in body(src, n).replace("\n", "").split(",") if x.strip()]
    pair, pool = num("VN_PAIR"), num("VN_POOL")

    def full(c):
        return chr(c) if c < 128 else full(pair[(c - 128) * 2]) + full(pair[(c - 128) * 2 + 1])

    code = [full(c) if c else "\0" for c in range(256)]
    names = "".join(code[c] for c in pool).split("\0")
    out = {}
    k = num("OUI_L_KEY")
    for i, n in enumerate(num("OUI_L_NM")):
        out["%02X%02X%02X" % tuple(k[i * 3 : i * 3 + 3])] = names[n]
    for v, n in zip(num("OUI_M_KEY"), num("OUI_M_NM")):
        out["%07X" % v] = names[n]
    k = num("OUI_S_KEY")
    for i, n in enumerate(num("OUI_S_NM")):
        out["%09X" % int.from_bytes(bytes(k[i * 5 : i * 5 + 5]), "big")] = names[n]
    return out


def companies(ino):
    ids = [int(x, 16) for x in re.findall(r"0x\w+", body(ino, "BT_CO_ID"))]
    names = [n.replace('\\"', '"') for n in re.findall(r'"((?:[^"\\]|\\.)*)"', body(ino, "BT_CO_NAME"))]
    assert len(ids) == len(names), "company numbers and names do not line up"
    return list(zip(ids, names))


def device_names(d, ino):
    """names and numbers that only put a readable name on a device; they never raise an alert"""
    h, n = read(os.path.join(d, "house_bt.h")), read(os.path.join(d, "names_data.h"))
    kinds = re.findall(r'"([^"]*)"', body(h, "HT_NAME"))
    ht = [x for x in re.findall(r"HT_\w+", re.search(r"enum HType[^{]*\{(.*?)\}", read(os.path.join(d, "htype.h")), re.S)[1])]
    kind = lambda i: kinds[i] if i < len(kinds) else ""
    rows = []
    for m in re.finditer(r'\{"([^"]+)",\s*(HT_\w+),\s*"([^"]*)",\s*HM_(\w+)\}', body(h, "HRULES")):
        rows.append(("Bluetooth name " + ("starts with" if m[4] == "PRE" else "contains"), m[1], m[3], kind(ht.index(m[2]))))
    for m in re.finditer(r'\{\{(0x\w+), (0x\w+), (0x\w+)\},\s*(HT_\w+),\s*"([^"]*)"\}', body(h, "HOUIS")):
        rows.append(("address", ":".join(x[2:] for x in m.group(1, 2, 3)), m[5], kind(ht.index(m[4]))))
    dom = [(m[1], int(m[2])) for m in re.finditer(r'\{"([^"]*)", (\d+)\}', body(n, "NM_DOM"))]
    for m in re.finditer(r'\{(\d+), (\d+), (\d+), (\d+), \{([^}]*)\}, (\w+), (\w+), (\w+), (?:nullptr|"([^"]*)")\}', body(n, "NM_HABT")):
        has, w = int(m[2]), []
        if has & 1:
            w.append("name " + m[9])
        if has & 2:
            w.append("company 0x%04X" % int(m[4]))
        if has & 4:
            w.append("data " + "".join("%02X" % int(x) for x in m[5].split(",")[: int(m[3])]))
        if has & 8:
            if m[7] == "nullptr":
                w.append("service 0x%04X" % int(m[6], 16))
            else:
                b = bytes(int(x, 16) for x in body(n, m[7]).split(","))[::-1].hex()
                w.append("service %s-%s-%s-%s-%s" % (b[:8], b[8:12], b[12:16], b[16:20], b[20:]))
        if has & 16:
            w.append("service data 0x%04X" % int(m[8], 16))
        name, k = dom[int(m[1])]
        rows.append(("Bluetooth advert", " + ".join(w), name, kind(k)))
    for m in re.finditer(r"\{0x(\w+)ULL, (\d+), (\d+)\}", body(n, "NM_HAMAC")):
        name, k = dom[int(m[3])]
        rows.append(("address", m[1].zfill(int(m[2])), name, kind(k)))
    for m in re.finditer(r'\{"([^"]*)", "([^"]*)", \d+, (\d+), \d+\}', body(n, "NM_TG")):
        rows.append(("Bluetooth advert (Theengs decoder)", m[2], m[1], kind(int(m[3]))))
    for t, what, digits in (("NM_FASTPAIR", "Fast Pair model", 6), ("NM_SAMSUNG_BUDS", "Samsung earbuds model", 6), ("NM_SAMSUNG_WATCH", "Samsung watch model", 2)):
        for m in re.finditer(r'\{(0x\w+), "([^"]*)"\}', body(n, t)):
            rows.append((what, "0x%0*X" % (digits, int(m[1], 16)), m[2], ""))
    for m in re.finditer(r'\{(0x\w+), (\d+), "([^"]*)"\}', body(n, "NM_APP")):
        rows.append(("Bluetooth appearance", m[1], m[3], kind(int(m[2]))))
    for m in re.finditer(r'\{(0x\w+), "([^"]*)"\}', body(n, "NM_CSA")):
        rows.append(("Zigbee / Matter maker", m[1], m[2], ""))
    strs = lambda t: re.findall(r'"([^"]+)"', body(ino, t))
    for x in strs("BT_LIGHT_NAMES"):
        rows.append(("Bluetooth name contains", x, "LIGHT", "Smart light"))
    for x in strs("BT_WEAR_NAMES"):
        rows.append(("Bluetooth name contains", x, "WEARABLE", "Wearable"))
    for t, a, b in (("BT_LIGHT_CIDS", "LIGHT", "Smart light"), ("BT_WEAR_CIDS", "WEARABLE", "Wearable")):
        for x in re.findall(r"0x\w+", body(ino, t)):
            rows.append(("company number", x, a, b))
    for x in re.findall(r'"([^"]+)"', re.search(r"static bool wifiLightSsid\(.*?\n\}", ino, re.S)[0].split("};")[0]):
        rows.append(("network name contains", x, "LIGHT", "Smart light"))
    return rows


def to_csv(head, rows):
    f = io.StringIO()
    w = csv.writer(f, lineterminator="\n")
    w.writerow(head)
    w.writerows(rows)
    return f.getvalue()


def build():
    b = "c5-cyd" if "c5-cyd" in boards() else boards()[0]
    d, ino = folder(b), read(sketch(b))
    rows = tables(read(os.path.join(d, "Detect_Tables.h")))
    makers, comp = address_makers(read(os.path.join(d, "Vendors.h"))), companies(ino)
    cname = dict(comp)

    def owner(r):
        if r[0] == "BLE_CID":
            return cname.get(int(r[3], 16), "")
        if "address" not in r[2]:
            return ""
        h = r[3].replace(":", "")
        for n in (9, 7, 6):
            if len(h) >= n and h[:n] in makers:
                return makers[h[:n]]
        return "not in the IEEE list"

    sig = [(GROUP[r[4]], r[4], r[1], r[2], r[3], r[5], r[6], owner(r), r[7].strip()) for r in rows]
    sig += [(g, f, radio, what, v, c, tag, "", "decided in code") for g, f, radio, what, v, c, tag in CODE]
    sig.sort(key=lambda r: (ORDER.index(r[0]), r[1], r[2], r[3], r[6], r[4]))
    names = device_names(d, ino)
    files = {
        "signatures.csv": to_csv(["group", "type", "radio", "looks_at", "value", "confidence", "shown_as", "registered_to", "note"], sig),
        "device-names.csv": to_csv(["looks_at", "value", "name", "kind"], names),
        "bluetooth-companies.csv": to_csv(["number", "company"], [("0x%04X" % i, n) for i, n in comp]),
        "address-makers.csv": to_csv(["prefix", "maker"], [(k, makers[k]) for k in sorted(makers, key=lambda k: (len(k), k))]),
    }
    # the readable list: one line per maker and kind of sign
    esc = lambda s: s.replace("|", "\\|")
    md = ["# Every signature, by group", "",
          "Made by `python3 tools/detection.py database` from the firmware source. Do not edit by hand. "
          "How the signs are weighed is in [README.md](README.md); the same list for a spreadsheet is [signatures.csv](signatures.csv).", ""]
    for g in ORDER:
        mine = [r for r in sig if r[0] == g]
        md += ["## " + TITLE[g], "", "%d signs." % len(mine), "", "| Type | Shown as | Radio | Looks at | Confidence | Values |", "|---|---|---|---|---|---|"]
        lines = collections.OrderedDict()
        for r in mine:
            lines.setdefault((r[1], r[6], r[2], r[3], r[5]), []).append(r[4])
        for k, v in lines.items():
            code = k[3] in ("service", "behaviour") or len(v) == 1 and " " in v[0]
            md.append("| %s | %s | %s | %s | %s | %s |" % (k[0], esc(k[1]), k[2], k[3], k[4], " ".join(esc(x) for x in v) if code else " ".join("`%s`" % esc(x) for x in v)))
        md.append("")
    files["SIGNATURES.md"] = "\n".join(md)
    count = collections.Counter(r[0] for r in rows)
    files["_counts"] = {"tables": count, "signatures": len(sig), "code": len(CODE), "groups": collections.Counter(r[0] for r in sig),
                        "conf": collections.Counter(r[5] for r in sig), "names": len(names), "companies": len(comp), "makers": len(makers)}
    return files


def database():
    os.makedirs(OUT, exist_ok=True)
    files = build()
    c = files.pop("_counts")
    for n, t in files.items():
        with open(os.path.join(OUT, n), "w", encoding="utf-8", newline="\n") as f:
            f.write(t)
    print(c)


def check():
    bad = []
    bs = boards()
    for f in SHARED:
        if len({read(os.path.join(folder(b), f)) for b in bs}) != 1:
            bad.append(f + " is not the same on every board")
    for t in ("BT_CO_ID", "BT_CO_NAME"):
        if len({re.sub(r"\s", "", body(read(sketch(b)), t)) for b in bs}) != 1:
            bad.append(t + " is not the same on every board")
    d = folder(bs[0])
    seen = {}
    for r in tables(read(os.path.join(d, "Detect_Tables.h"))):
        k = (r[0], r[3].lower())
        if k in seen:
            bad.append("listed twice in %s: %s" % k)
        seen[k] = r
    files = build()
    c = files.pop("_counts")
    for n, t in files.items():
        p = os.path.join(OUT, n)
        if not os.path.exists(p) or read(p) != t:
            bad.append("docs/device-database/%s is out of date: run  python3 tools/detection.py database" % n)
    readme = read(os.path.join(OUT, "README.md"))
    for k in ("signatures", "names", "companies", "makers"):
        if format(c[k], ",") not in readme:
            bad.append("docs/device-database/README.md does not say %s %s" % (format(c[k], ","), k))
    print("%d boards, %d signatures, %d device names, %d companies, %d address blocks" % (len(bs), c["signatures"], c["names"], c["companies"], c["makers"]))
    if shutil.which("g++"):
        ino = read(sketch(bs[0]))
        parts = [re.search(p, ino, re.S | re.M)[0] for p in (r"^enum Family.*?^\};", r"^enum Conf[^\n]*", r"^struct SigOUI \{.*?^\};", r"^struct SigText \{.*?^\};",
                                                             r"^struct SigCid \{.*?^\};", r"^struct SigOUIX \{.*?^\};", r"^struct SigPat \{.*?^\};")]
        with tempfile.TemporaryDirectory() as tmp:
            with open(os.path.join(tmp, "detect_types.h"), "w") as f:
                f.write("#pragma once\n#include <stdint.h>\n" + "\n".join(parts) + "\n")
            exe = os.path.join(tmp, "t")
            r = subprocess.run(["g++", "-std=c++17", "-O1", "-g", "-fsanitize=address,undefined", "-I" + tmp, "-I" + d, os.path.join(ROOT, "tools", "detect_test.cpp"), "-o", exe])
            if r.returncode or subprocess.run([exe]).returncode:
                bad.append("a sample signal is judged wrong")
    else:
        print("g++ not found: sample signals not run")
    for b in bad:
        print("PROBLEM: " + b)
    print("detection check: " + ("%d problem(s)" % len(bad) if bad else "all good"))
    return 1 if bad else 0


def sync(board):
    for b in boards():
        if b != board:
            for f in SHARED:
                shutil.copyfile(os.path.join(folder(board), f), os.path.join(folder(b), f))
    print("copied from " + board)


if __name__ == "__main__":
    a = sys.argv[1:]
    if a == ["check"]:
        sys.exit(check())
    elif a == ["database"]:
        database()
    elif len(a) == 2 and a[0] == "sync" and a[1] in boards():
        sync(a[1])
    else:
        print(__doc__)
        sys.exit(2)
