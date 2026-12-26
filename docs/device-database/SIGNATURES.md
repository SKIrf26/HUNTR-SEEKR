# Every signature, by group

Made by `python3 tools/detection.py database` from the firmware source. Do not edit by hand. How the signs are weighed is in [README.md](README.md); the same list for a spreadsheet is [signatures.csv](signatures.csv).

## ALPR: plate readers and gunshot sensors

96 signs.

| Type | Shown as | Radio | Looks at | Confidence | Values |
|---|---|---|---|---|---|
| FLOCK | FLOCK-GATT | Bluetooth | 128-bit service | HIGH | `e8ccbb38-9532-46a8-9fe5-1814df172e6f` |
| FLOCK | FLOCK | Bluetooth | address | HIGH | `B4:1E:52` |
| FLOCK | FS-BATT | Bluetooth | address | LOW | `04:0D:84` `1C:34:F1` `38:5B:44` `58:8E:81` `90:35:EA` `94:34:69` `B4:E3:F9` `EC:1B:BD` `F0:82:C0` |
| FLOCK | UBICQUIA | Bluetooth | address | MED | `94:7B:BE` |
| FLOCK | FLOCK | Bluetooth | company number | HIGH | `0x09C8` |
| FLOCK | FLOCK | Bluetooth | name, pattern | LOW | `^FS-[0-9A-Fa-f]{6,}$` |
| FLOCK | FLOCK | Bluetooth | name, pattern | HIGH | `^Penguin-[0-9]{10}$` |
| FLOCK | FS-BATT | Bluetooth | name, pattern | LOW | `^[0-9]{10}$` |
| FLOCK | BNAME | Bluetooth | name, word | HIGH | FS Ext Battery |
| FLOCK | BNAME | Bluetooth | name, word | MED | `Flock` `Penguin-` `Pigvision` |
| FLOCK | BNAME | Bluetooth | name, word | LOW | `Penguin` |
| FLOCK | EKIN | Wi-Fi | 28-bit address | LOW | `04:C3:E6:9` |
| FLOCK | ELSAG | Wi-Fi | 36-bit address | LOW | `70:B3:D5:1C:5` |
| FLOCK | GENETEC | Wi-Fi | 36-bit address | LOW | `00:50:C2:BE:7` |
| FLOCK | PERCEPTICS | Wi-Fi | 36-bit address | LOW | `70:B3:D5:88:A` |
| FLOCK | SELEX | Wi-Fi | 36-bit address | LOW | `70:B3:D5:52:1` `70:B3:D5:F5:E` |
| FLOCK | CARMEN | Wi-Fi | address | MED | `00:1D:4D` |
| FLOCK | ELSAG | Wi-Fi | address | LOW | `00:40:DE` |
| FLOCK | FLOCK | Wi-Fi | address | LOW | `00:F4:8D` `08:3A:88` `14:5A:FC` `14:B5:CD` `24:B2:B9` `3C:91:80` `58:00:E3` `5C:93:A2` `64:6E:69` `70:08:94` `70:C9:4E` `74:4C:A1` `80:30:49` `82:6B:F2` `90:35:EA` `94:08:53` `9C:2F:9D` `B8:1E:A4` `B8:35:32` `C0:35:32` `D0:39:57` `D8:F3:BC` `E0:0A:F6` `E0:4F:43` `E4:AA:EA` `E8:D0:FC` `F4:6A:DD` |
| FLOCK | FLOCK | Wi-Fi | address | HIGH | `B4:1E:52` |
| FLOCK | FLOCK-QCA | Wi-Fi | address | LOW | `00:03:7F` |
| FLOCK | FS-BATT | Wi-Fi | address | LOW | `58:8E:81` `EC:1B:BD` |
| FLOCK | GENETEC | Wi-Fi | address | LOW | `00:0A:B1` `00:BF:15` `0C:BF:15` |
| FLOCK | JENOPTIK | Wi-Fi | address | LOW | `00:04:4C` `48:E3:C3` |
| FLOCK | KAPSCH | Wi-Fi | address | LOW | `00:E0:6A` |
| FLOCK | NEOLOGY | Wi-Fi | address | LOW | `00:17:3D` |
| FLOCK | REDFLEX | Wi-Fi | address | MED | `00:30:7E` |
| FLOCK | SELEX | Wi-Fi | address | LOW | `00:17:28` `00:80:E7` |
| FLOCK | UBICQUIA | Wi-Fi | address | MED | `94:7B:BE` |
| FLOCK | FLOCK | Wi-Fi | network name, pattern | HIGH | `^Flock$` `^Flock-[0-9A-Fa-f]{6}$` `^Penguin-[0-9]{10}$` |
| FLOCK | SSID | Wi-Fi | network name, word | HIGH | `FS Ext Battery` `Flock Camera` `Pigvision` `test_flck` |
| FLOCK | SSID | Wi-Fi | network name, word | MED | `Flock` `Penguin-` |
| FLOCK | SSID | Wi-Fi | network name, word | LOW | `flck` |
| FLOCK | WILDPROBE | Wi-Fi | probe | MED | Flock module address (rows tagged FLOCK or FLOCK-QCA) + probe for any network |
| FLOCK | FLOCK-PROBE | Wi-Fi | probe signature | HIGH | Flock module address + probe for any network ending in elements 221:506F9A16030103, 45, 191, 221:0050F208000000 |
| GUNSHOT | SDS | Bluetooth | 36-bit address | MED | `70:B3:D5:EB:2` |
| GUNSHOT | SDS | Bluetooth | address | MED | `64:74:F6` |
| GUNSHOT | SHOTSPOTTER | Bluetooth | address | MED | `D4:11:D6` |
| GUNSHOT | RAVEN | Bluetooth | service | LOW | 0x3100 0x3200 0x3300 0x3400 0x3500 |
| GUNSHOT | RAVEN | Bluetooth | two services | HIGH | any two of 0x3100 0x3200 0x3300 0x3400 0x3500 |
| GUNSHOT | RAVEN-OLD | Bluetooth | two services | LOW | 0x1809 and 0x1819, nothing else recognised |
| GUNSHOT | SDS | Wi-Fi | 36-bit address | MED | `70:B3:D5:EB:2` |
| GUNSHOT | SDS | Wi-Fi | address | MED | `64:74:F6` |
| GUNSHOT | SHOTSPOTTER | Wi-Fi | address | MED | `D4:11:D6` |

## AXON: body cameras, in-car video, police equipment

81 signs.

| Type | Shown as | Radio | Looks at | Confidence | Values |
|---|---|---|---|---|---|
| AXON | AXON | Bluetooth | address | HIGH | `00:25:DF` |
| AXON | AXON | Bluetooth | company number | LOW | `0x034D` |
| AXON | AXON-SN | Bluetooth | manufacturer data | HIGH | 0x034D, then 0x02 and a nine character serial number (capitals and digits) |
| AXON | BNAME | Bluetooth | name, word | MED | `AXON` `TASER` |
| AXON | BNAME | Bluetooth | name, word | HIGH | `BWCDEVICE` |
| AXON | AXON | Bluetooth | service | MED | 0xFC81 0xFE6B 0xFE6C |
| AXON | FE6B | Bluetooth | service data | HIGH | 0xFE6B carrying data |
| AXON | BWC | Bluetooth | service data text | HIGH | BWCDEVICE (or reversed: ECIVEDCWB) |
| AXON | AXON | Wi-Fi | address | HIGH | `00:25:DF` |
| AXON | AXON | Wi-Fi | address | LOW | `D8:1F:65` `E4:05:40` |
| AXON | AXON | Wi-Fi | network name, pattern | LOW | `^ABX-[0-9A-Fa-f]{6}$` `^AF3-[0-9A-Fa-f]{6}$` |
| AXON | AXON | Wi-Fi | network name, pattern | HIGH | `^AB[234]-[0-9A-Fa-f]{4,}$` |
| AXON | SSID | Wi-Fi | network name, word | MED | `AB2-` `AB3-` `AB4-` `AXON-` |
| BODYCAM | DIGITAL ALLY | Bluetooth | address | MED | `00:23:BD` |
| BODYCAM | UTILITY | Bluetooth | address | MED | `00:09:BC` `00:16:ED` |
| BODYCAM | WATCHGUARD | Bluetooth | address | MED | `00:1D:96` |
| BODYCAM | BNAME | Bluetooth | name, word | MED | BodyWorn Remote |
| BODYCAM | L3-MOBILEVISION | Wi-Fi | 28-bit address | MED | `38:73:EA:0` |
| BODYCAM | DIGITAL ALLY | Wi-Fi | address | MED | `00:23:BD` |
| BODYCAM | ICOP | Wi-Fi | address | MED | `00:1B:BE` |
| BODYCAM | PRO-VISION | Wi-Fi | address | MED | `9C:83:BF` |
| BODYCAM | VIEVU | Wi-Fi | address | MED | `FC:01:9E` |
| BODYCAM | WATCHGUARD | Wi-Fi | address | MED | `00:1D:96` |
| BODYCAM | ZEPCAM | Wi-Fi | address | MED | `48:46:8D` |
| BODYCAM | COBAN | Wi-Fi | network name, pattern | LOW | ^COBAN[-_ ]?[0-9A-Fa-f]{3,}$ |
| BODYCAM | DIGITAL ALLY | Wi-Fi | network name, pattern | LOW | `^FirstVu-[0-9A-Fa-f]{4,}$` |
| BODYCAM | MOTOROLA | Wi-Fi | network name, pattern | LOW | `^SI500-[0-9A-Fa-f]{4,}$` `^VM-[0-9A-Fa-f]{6,}$` |
| BODYCAM | WATCHGUARD | Wi-Fi | network name, pattern | LOW | `^4RE-[0-9A-Fa-f]{4,}$` `^V300-[0-9A-Fa-f]{4,}$` |
| POLICE | FEDSIGNAL | Bluetooth | 28-bit address | LOW | `08:3C:03:0` |
| POLICE | TAIT | Bluetooth | 36-bit address | LOW | `8C:1F:64:A7:8` |
| POLICE | BK RADIO | Bluetooth | address | LOW | `00:E1:F8` |
| POLICE | HYTERA | Bluetooth | address | LOW | `64:69:BC` `9C:06:6E` |
| POLICE | L3HARRIS | Bluetooth | address | LOW | `00:06:EC` `00:17:F3` |
| POLICE | MOTOROLA | Bluetooth | address | LOW | `00:04:7D` `00:18:85` `00:1F:92` `4C:CC:34` |
| POLICE | MOTOROLA | Bluetooth | address | MED | `10:74:6F` `9C:86:2B` `B8:E2:8C` |
| POLICE | SEPURA | Bluetooth | address | LOW | `00:1E:96` |
| POLICE | TAIT | Bluetooth | address | LOW | `00:0D:CA` |
| POLICE | UNICATION | Bluetooth | address | LOW | `00:0A:C7` |
| POLICE | MOTOROLA | Bluetooth | company number | LOW | `0x04EC` |
| POLICE | TAIT | Bluetooth | company number | LOW | `0x088F` |
| POLICE | FENIEX | Bluetooth | name, pattern | HIGH | ^Feniex 4200$ |
| POLICE | L3HARRIS | Bluetooth | name, pattern | LOW | `^XL200-[0-9A-Z]+$` |
| POLICE | MOTOROLA | Bluetooth | name, pattern | LOW | ^APX[- ]?[0-9]{3,4} |
| POLICE | SOUNDOFF | Bluetooth | name, pattern | LOW | `^ConfigureIT` `^ECTBM` `^SOS-` |
| POLICE | TAIT | Bluetooth | name, pattern | LOW | `^TAIT-[0-9A-Z]+$` |
| POLICE | WHELEN | Bluetooth | name, pattern | LOW | `^PROGRAM2` `^SL\+` `^ScanLock` |
| POLICE | FEDSIGNAL | Wi-Fi | 28-bit address | LOW | `08:3C:03:0` |
| POLICE | KUSTOM SIGNALS | Wi-Fi | 28-bit address | LOW | `58:E8:76:C` |
| POLICE | STALKER RADAR | Wi-Fi | 28-bit address | LOW | `1C:82:59:D` |
| POLICE | HAVIS | Wi-Fi | 36-bit address | LOW | `70:B3:D5:98:3` |
| POLICE | TAIT | Wi-Fi | 36-bit address | LOW | `8C:1F:64:A7:8` |
| POLICE | BK RADIO | Wi-Fi | address | LOW | `00:E1:F8` |
| POLICE | DECATUR RADAR | Wi-Fi | address | LOW | `6C:18:11` |
| POLICE | HAVIS | Wi-Fi | address | LOW | `00:1F:9C` |
| POLICE | L3HARRIS | Wi-Fi | address | LOW | `00:06:EC` `00:17:F3` |
| POLICE | SEPURA | Wi-Fi | address | LOW | `00:1E:96` |
| POLICE | TAIT | Wi-Fi | address | LOW | `00:0D:CA` |
| POLICE | UNICATION | Wi-Fi | address | LOW | `00:0A:C7` |

## CAMS: cameras and doorbells

350 signs.

| Type | Shown as | Radio | Looks at | Confidence | Values |
|---|---|---|---|---|---|
| CAM | AVIGILON | Bluetooth | address | LOW | `70:1A:D5` |
| CAM | I-PRO | Bluetooth | address | MED | `D4:2D:C5` |
| CAM | INSTA360 | Bluetooth | address | MED | `F0:55:82` |
| CAM | RING | Bluetooth | address | LOW | `18:7F:88` `24:2B:D6` `34:3E:A4` `54:E0:19` `5C:47:5E` `64:9A:63` `90:48:6C` `9C:76:13` `AC:9F:C3` `C4:DB:AD` `CC:3B:FB` |
| CAM | VERKADA | Bluetooth | address | MED | `E0:A7:00` |
| CAM | ARLO | Bluetooth | company number | MED | `0x0C19` |
| CAM | AXIS | Bluetooth | company number | LOW | `0x0D5B` |
| CAM | HIKVISION | Bluetooth | company number | MED | `0x0E25` |
| CAM | INSTA360 | Bluetooth | company number | MED | `0x10D7` |
| CAM | SIMPLISAFE | Bluetooth | company number | MED | `0x06B1` |
| CAM | VIVINT | Bluetooth | company number | MED | `0x0DE8` |
| CAM | GOPRO | Bluetooth | service | MED | 0xFEA5 0xFEA6 |
| CAM | INSTA360 | Bluetooth | service | MED | 0xFC2D 0xFC2E 0xFC2F 0xFC30 |
| CAM | VERKADA | Bluetooth | service | MED | 0xFC2C 0xFD3A 0xFD3B |
| CAM | ABODE | Wi-Fi | 28-bit address | MED | `2C:69:1D:2` `B0:C5:CA:3` |
| CAM | AMCREST | Wi-Fi | 28-bit address | MED | `34:46:63:2` |
| CAM | CANARY | Wi-Fi | 28-bit address | MED | `7C:70:BC:5` |
| CAM | EAGLEEYE | Wi-Fi | 28-bit address | MED | `64:33:B5:4` |
| CAM | JOOAN | Wi-Fi | 28-bit address | MED | `0C:CC:47:0` `18:74:E2:B` `34:C8:D6:A` `4C:6E:44:E` `4C:81:BE:9` `5C:5C:75:D` `74:33:36:A` `9C:E5:49:3` `A0:24:90:A` `CC:E7:DE:0` |
| CAM | ROSCO | Wi-Fi | 28-bit address | LOW | `F4:69:D5:7` |
| CAM | SAFETY VISION | Wi-Fi | 28-bit address | LOW | `E4:1E:0A:B` |
| CAM | SWANN | Wi-Fi | 28-bit address | MED | `0C:0E:C1:4` |
| CAM | ABODE | Wi-Fi | 36-bit address | MED | `8C:1F:64:B1:3` |
| CAM | AXIS | Wi-Fi | 36-bit address | LOW | `70:B3:D5:98:7` |
| CAM | 70MAI | Wi-Fi | address | MED | `44:27:F3` `B8:59:C8` |
| CAM | AMCREST | Wi-Fi | address | MED | `00:65:1E` `9C:8E:CD` `A0:60:32` |
| CAM | ARLO | Wi-Fi | address | MED | `48:62:64` `A4:11:62` `FC:9C:98` |
| CAM | AVIGILON | Wi-Fi | address | LOW | `70:1A:D5` |
| CAM | AXIS | Wi-Fi | address | MED | `00:40:8C` `AC:CC:8E` `B8:A4:4F` `E8:27:25` |
| CAM | BLACKVUE | Wi-Fi | address | MED | `00:25:42` |
| CAM | BLINK | Wi-Fi | address | MED | `3C:A0:70` `70:AD:43` `74:13:48` `74:AB:93` `C8:19:D8` `F0:74:C1` |
| CAM | BOSCH | Wi-Fi | address | MED | `00:01:31` `00:04:63` |
| CAM | CANARY | Wi-Fi | address | MED | `00:C0:FA` `D8:42:E2` |
| CAM | DAHUA | Wi-Fi | address | MED | `08:ED:ED` `14:A7:8B` `20:2C:05` `24:52:6A` `30:DD:AA` `38:AF:29` `3C:E3:6B` `3C:EF:8C` `40:12:33` `40:7A:A4` `4C:11:BF` `4C:99:E8` `5C:F5:1A` `64:FD:29` `6C:1C:71` `74:C9:29` `8C:E9:B4` `90:02:A9` `98:F9:CC` `9C:14:63` `A0:BD:1D` `A8:CA:87` `B4:4C:3B` `BC:32:5F` `C0:39:5A` `C4:AA:C4` `D4:43:0E` `E0:2E:FE` `E0:50:8B` `E4:24:6C` `F4:B1:C2` `F8:CE:07` `FC:5F:49` `FC:B6:9D` |
| CAM | DIGITAL BARRIERS | Wi-Fi | address | LOW | `00:24:39` |
| CAM | EZVIZ | Wi-Fi | address | MED | `08:53:B1` `0C:A6:4C` `20:BB:BC` `34:C6:DD` `38:F2:5D` `54:D6:0D` `58:8F:CF` `64:24:4D` `64:F2:FB` `78:A6:A0` `78:C1:AE` `94:EC:13` `AC:1C:26` `EC:97:E0` `F4:70:18` `FC:24:22` |
| CAM | FLIR | Wi-Fi | address | LOW | `00:1B:D8` `00:40:7F` |
| CAM | GEOVISION | Wi-Fi | address | MED | `00:13:E2` |
| CAM | GOPRO | Wi-Fi | address | MED | `04:41:69` `04:57:47` `24:74:F7` `AC:04:AA` `D4:32:60` `D4:D9:19` `D8:96:85` `F4:DD:9E` |
| CAM | HANKVISION | Wi-Fi | address | MED | `70:B9:BB` |
| CAM | HANWHA | Wi-Fi | address | MED | `00:09:18` `44:B4:23` `8C:1D:55` `E4:30:22` |
| CAM | HIKVISION | Wi-Fi | address | MED | `00:BC:99` `04:03:12` `04:EE:CD` `08:3B:C1` `08:54:11` `08:A1:89` `08:CC:81` `0C:75:D2` `10:12:FB` `18:68:CB` `18:80:25` `24:0F:9B` `24:28:FD` `24:32:AE` `24:48:45` `24:B1:05` `28:57:BE` `2C:A5:9C` `34:09:62` `3C:1B:F8` `40:AC:BF` `40:B5:70` `44:19:B6` `44:47:CC` `44:A6:42` `48:78:5B` `4C:1F:86` `4C:62:DF` `4C:BD:8F` `4C:F5:DC` `50:E5:38` `54:8C:81` `54:C4:15` `58:03:FB` `58:50:ED` `5C:34:5B` `64:DB:8B` `68:6D:BC` `74:3F:C2` `80:48:9F` `80:7C:62` `80:BE:AF` `80:F5:AE` `84:94:59` `84:9A:40` `88:DE:39` `8C:22:D2` `8C:E7:48` `94:E1:AC` `98:8B:0A` `98:9D:E5` `98:DF:82` `98:F1:12` `A0:FF:0C` `A4:14:37` `A4:29:02` `A4:4B:D9` `A4:A4:59` `A4:D5:C2` `AC:B9:2F` `AC:CB:51` `B0:FF:0D` `B4:A3:82` `BC:29:78` `BC:5E:33` `BC:9B:5E` `BC:AD:28` `BC:BA:C2` `C0:51:7E` `C0:56:E3` `C0:6D:ED` `C4:2F:90` `C8:A7:02` `CC:13:F3` `D4:E8:53` `DC:07:F8` `DC:D2:6A` `E0:BA:AD` `E0:CA:3C` `E0:DF:13` `E4:D5:8B` `E8:A0:ED` `EC:A9:71` `EC:C8:9C` `F8:4D:FC` `FC:9F:FD` |
| CAM | I-PRO | Wi-Fi | address | MED | `D4:2D:C5` |
| CAM | IMILAB | Wi-Fi | address | LOW | `60:7E:A4` `78:DF:72` `94:F8:27` `B4:10:1C` `B8:88:80` |
| CAM | INSTA360 | Wi-Fi | address | MED | `F0:55:82` |
| CAM | INTERCOM | Wi-Fi | address | LOW | `00:0B:AA` `0C:11:05` `7C:1E:B3` `BC:F8:11` |
| CAM | LOREX | Wi-Fi | address | MED | `00:1F:54` |
| CAM | LYTX | Wi-Fi | address | MED | `00:16:B2` `2C:42:05` `50:DF:95` `58:A7:48` `70:E4:6E` |
| CAM | MOBOTIX | Wi-Fi | address | MED | `00:03:C5` |
| CAM | NETATMO | Wi-Fi | address | LOW | `70:EE:50` |
| CAM | NIGHTOWL | Wi-Fi | address | MED | `54:2B:57` |
| CAM | SAFETY VISION | Wi-Fi | address | MED | `00:22:AF` |
| CAM | SAMSARA | Wi-Fi | address | LOW | `28:EA:5B` `FC:DB:21` |
| CAM | SEON | Wi-Fi | address | LOW | `00:1C:3C` |
| CAM | SIMPLISAFE | Wi-Fi | address | MED | `F8:51:28` |
| CAM | SKYBELL | Wi-Fi | address | MED | `68:F0:D0` `9C:54:DA` `D0:C1:93` |
| CAM | SWANN | Wi-Fi | address | MED | `BC:51:FE` |
| CAM | THINKWARE | Wi-Fi | address | MED | `00:1F:4F` |
| CAM | TIANDY | Wi-Fi | address | MED | `3C:DA:6D` `BC:51:6C` `E4:E6:6C` |
| CAM | TVT | Wi-Fi | address | MED | `00:18:AE` `58:5B:69` |
| CAM | UNIVIEW | Wi-Fi | address | MED | `14:BA:88` `48:EA:63` `6C:F1:7E` `88:26:3F` `C4:79:05` |
| CAM | VERKADA | Wi-Fi | address | MED | `E0:A7:00` |
| CAM | VIVINT | Wi-Fi | address | MED | `5C:2B:F5` `84:EB:3E` `84:EB:3F` `A0:FE:61` |
| CAM | VIVOTEK | Wi-Fi | address | MED | `00:02:D1` |
| CAM | YI | Wi-Fi | address | MED | `58:70:C6` |
| CAM | ZMODO | Wi-Fi | address | MED | `04:5C:06` |
| CAM | 70MAI | Wi-Fi | network name, pattern | MED | ^70mai[-_ ] |
| CAM | BLACKVUE | Wi-Fi | network name, pattern | MED | `^BlackVue` |
| CAM | CAMHINT | Wi-Fi | network name, pattern | LOW | `^HDWiFiCam` `^IPC-?[0-9A-Fa-f]{5,}$` `^MV[0-9]{6,}` `^P2P[-_ ]?[0-9A-Za-z]{4,}$` `^WiFiCam[-_ ]?[0-9A-Za-z]{3,}$` `^YsxLite` |
| CAM | HDWIFICAM | Wi-Fi | network name, pattern | LOW | `^DGK-` |
| CAM | LOOKCAM | Wi-Fi | network name, pattern | LOW | `^[ABX]CCQ-` |
| CAM | NEXTBASE | Wi-Fi | network name, pattern | MED | ^NEXTBASE  |
| CAM | P2P-CAM | Wi-Fi | network name, pattern | MED | `^[A-Z]{3,4}-[0-9]{6}-[A-Z]{5}$` |
| CAM | REDTIGER | Wi-Fi | network name, pattern | LOW | `^REDTIGER_` |
| CAM | ROVE | Wi-Fi | network name, pattern | LOW | `^ROVE_R` |
| CAM | SRICAM | Wi-Fi | network name, pattern | LOW | `^MEYE_` |
| CAM | THINKWARE | Wi-Fi | network name, pattern | MED | `^thinkware` |
| CAM | TINYCAM | Wi-Fi | network name, pattern | LOW | `^HCAM-` |
| CAM | VANTRUE | Wi-Fi | network name, pattern | LOW | `_VANTRUE_` |
| CAM | VIOFO | Wi-Fi | network name, pattern | MED | `^VIOFO[-_]` |
| CAM | YCC365 | Wi-Fi | network name, pattern | LOW | `^CLOUDCAM_` |
| CAM | YOOSEE | Wi-Fi | network name, pattern | LOW | `^GW_IPC` |
| CAM | ZOSI | Wi-Fi | network name, pattern | LOW | `^IPC_AP_` |
| CAM | SSID | Wi-Fi | network name, word | MED | `Arlo` `Blink-` |
| CAM | SSID | Wi-Fi | network name, word | LOW | `IPC-` |
| EUFY | ANKER | Bluetooth | company number | LOW | `0x0CC2` |
| EUFY | EUFY | Wi-Fi | 36-bit address | LOW | `70:B3:D5:C4:B` |
| EUFY | EUFY | Wi-Fi | address | LOW | `00:7F:1D` `04:17:B6` `10:2C:B1` `2C:8D:48` `5C:D1:9C` `7C:E9:13` `8C:85:80` `90:BF:D9` `AC:12:2F` `E8:EE:CC` `F4:9D:8A` |
| EUFY | SSID | Wi-Fi | network name, word | MED | `eufy` |
| EUFY | SSID | Wi-Fi | network name, word | HIGH | `eufyCam` |
| NEST | NEST | Wi-Fi | address | LOW | `18:B4:30` `64:16:66` |
| NEST | SSID | Wi-Fi | network name, word | LOW | `Nest` |
| REOLINK | REOLINK | Wi-Fi | address | MED | `EC:71:DB` |
| REOLINK | SSID | Wi-Fi | network name, word | HIGH | `Reolink` |
| RING | AMAZON | Wi-Fi | address | LOW | `68:37:E9` `FC:65:DE` |
| RING | RING | Wi-Fi | address | MED | `00:B4:63` `18:7F:88` `24:2B:D6` `34:3E:A4` `50:E4:67` `54:E0:19` `5C:47:5E` `64:9A:63` `90:48:6C` `9C:76:13` `AC:9F:C3` `C4:DB:AD` `CC:3B:FB` |
| RING | SSID | Wi-Fi | network name, word | MED | `Ring-` |
| RING | SSID | Wi-Fi | network name, word | HIGH | `ring-doorbell` |
| TAPO | SSID | Wi-Fi | network name, word | MED | `Tapo_` |
| TAPO | SSID | Wi-Fi | network name, word | HIGH | `Tapo_C` `Tapo_Cam` |
| WYZE | WYZE | Bluetooth | company number | LOW | `0x0870` |
| WYZE | WYZE | Wi-Fi | 28-bit address | MED | `A4:DA:22:2` |
| WYZE | WYZE | Wi-Fi | address | MED | `2C:AA:8E` `7C:78:B2` `80:48:2C` `D0:3F:27` `F0:C8:8B` |
| WYZE | SSID | Wi-Fi | network name, word | MED | `WYZE` |
| WYZE | SSID | Wi-Fi | network name, word | HIGH | `WyzeCam` `wzap` |

## GLASS: camera glasses

35 signs.

| Type | Shown as | Radio | Looks at | Confidence | Values |
|---|---|---|---|---|---|
| GLASS | LUXOTTICA | Bluetooth | address | LOW | `38:47:12` `80:AA:1C` |
| GLASS | LUXOTTICA | Bluetooth | address | MED | `98:59:49` |
| GLASS | ROKID | Bluetooth | address | LOW | `28:E8:88` |
| GLASS | SNAP | Bluetooth | address | MED | `98:A4:0E` |
| GLASS | VUZIX | Bluetooth | address | MED | `60:99:D1` `98:DA:92` |
| GLASS | LUXOTTICA | Bluetooth | company number | HIGH | `0x0D53` |
| GLASS | META | Bluetooth | company number | HIGH | `0x01AB` |
| GLASS | META-TECH | Bluetooth | company number | LOW | `0x058E` |
| GLASS | RAYNEO | Bluetooth | company number | LOW | `0x0BC6` |
| GLASS | SNAP | Bluetooth | company number | HIGH | `0x03C2` |
| GLASS | VUZIX | Bluetooth | company number | HIGH | `0x060C` |
| GLASS | BNAME | Bluetooth | name, word | MED | `Oakley Meta` `Wayfarer` `spectacles` |
| GLASS | BNAME | Bluetooth | name, word | HIGH | `meta_rb` `moverio` `ray-ban` `rayban` `rayneo` `vuzix` |
| GLASS | FD5F | Bluetooth | service | HIGH | 0xFD5F |
| GLASS | GLASS-SVC | Bluetooth | service | LOW | 0xFE45 0xFEB7 0xFEB8 |
| GLASS | LUXOTTICA | Wi-Fi | address | LOW | `38:47:12` `80:AA:1C` |
| GLASS | LUXOTTICA | Wi-Fi | address | MED | `98:59:49` |
| GLASS | ROKID | Wi-Fi | address | LOW | `28:E8:88` |
| GLASS | SNAP | Wi-Fi | address | MED | `98:A4:0E` |
| GLASS | VUZIX | Wi-Fi | address | MED | `60:99:D1` `98:DA:92` |
| GLASS | SSID | Wi-Fi | network name, word | HIGH | `Ray-Ban` `RayBan` |

## DRONE: drones

57 signs.

| Type | Shown as | Radio | Looks at | Confidence | Values |
|---|---|---|---|---|---|
| DRONE | DJI | Bluetooth | address | HIGH | `34:D2:62` `60:60:1F` |
| DRONE | DJI | Bluetooth | company number | MED | `0x08AA` |
| DRONE | BNAME | Bluetooth | name, word | HIGH | `DJI` |
| DRONE | BNAME | Bluetooth | name, word | MED | `MAVIC` |
| DRONE | RID | Bluetooth | service | HIGH | 0xFFFA |
| DRONE | AUTEL | Wi-Fi | 28-bit address | MED | `18:D7:93:6` `EC:5B:CD:E` |
| DRONE | FIMI | Wi-Fi | 28-bit address | MED | `6C:DF:FB:E` |
| DRONE | HUBSAN | Wi-Fi | 28-bit address | MED | `98:AA:FC:7` |
| DRONE | YUNEEC | Wi-Fi | 28-bit address | MED | `E0:B6:F5:8` |
| DRONE | RID | Wi-Fi | Remote ID beacon | HIGH | vendor element FA:0B:BC type 0x0D (ASTM F3411) |
| DRONE | RID | Wi-Fi | Remote ID, Wi-Fi Aware | HIGH | action frame to 51:6F:9A:01:00:00 |
| DRONE | DJI | Wi-Fi | address | LOW | `04:A8:5A` `0C:9A:E6` `58:B8:58` `8C:58:23` `E4:7A:2C` |
| DRONE | DJI | Wi-Fi | address | HIGH | `34:D2:62` `60:60:1F` |
| DRONE | DJI | Wi-Fi | address | MED | `48:1C:B9` `4C:43:F6` `88:29:85` |
| DRONE | DJI-BW | Wi-Fi | address | LOW | `34:91:F0` `9C:5A:8A` `C8:A1:62` `EC:72:F7` |
| DRONE | DJI-OSMO | Wi-Fi | address | LOW | `20:1F:55` |
| DRONE | DJI-RONIN | Wi-Fi | address | LOW | `24:91:23` `F8:40:68` |
| DRONE | FREEFLY | Wi-Fi | address | MED | `EC:71:5E` |
| DRONE | HOVERAIR | Wi-Fi | address | MED | `84:83:19` |
| DRONE | IFLIGHT | Wi-Fi | address | LOW | `9C:4B:6B` |
| DRONE | PARROT | Wi-Fi | address | MED | `00:12:1C` `90:03:B7` `A0:14:3D` |
| DRONE | PARROT | Wi-Fi | address | LOW | `00:26:7E` `90:3A:E6` |
| DRONE | POWERVISION | Wi-Fi | address | LOW | `54:7D:40` |
| DRONE | SHIELDAI | Wi-Fi | address | MED | `14:DD:48` |
| DRONE | SKYDIO | Wi-Fi | address | MED | `38:1D:14` |
| DRONE | TEAL | Wi-Fi | address | MED | `B0:30:C8` |
| DRONE | XAG | Wi-Fi | address | MED | `A4:51:29` |
| DRONE | SSID | Wi-Fi | network name, word | LOW | `AIR2` `FPV-` `Inspire` `MINI-` `Parrot` `Phantom` |
| DRONE | SSID | Wi-Fi | network name, word | HIGH | `ANAFI` `DJI-` `DJI_` `Skydio` |
| DRONE | SSID | Wi-Fi | network name, word | MED | `AVATA` `Autel` `MAVIC` `Mini2` |

## TAGS: trackers

25 signs.

| Type | Shown as | Radio | Looks at | Confidence | Values |
|---|---|---|---|---|---|
| TAG | CHIPOLO | Bluetooth | company number | MED | `0x08C3` |
| TAG | TILE | Bluetooth | company number | HIGH | `0x067C` |
| TAG | FIND | Bluetooth | manufacturer data | HIGH | 0x004C (Apple) message type 0x12: Find My |
| TAG | BNAME | Bluetooth | name, word | HIGH | `AirTag` `Chipolo` `Galaxy SmartTag` `Pebblebee` `SmartTag` `eufy SmartTrack` `tile_` |
| TAG | BNAME | Bluetooth | name, word | MED | `Cube Tracker` `Jiobit` `Nutale` `Orbit Track` `Tile` `TrackR` |
| TAG | CHIPOLO | Bluetooth | service | MED | 0xFE33 0xFE65 |
| TAG | DULT | Bluetooth | service | MED | 0xFCB2 |
| TAG | FINDMY | Bluetooth | service | MED | 0xFD44 |
| TAG | STAG | Bluetooth | service | HIGH | 0xFD5A |
| TAG | TILE | Bluetooth | service | HIGH | 0xFD84 0xFEEC 0xFEED |
| TAG | FINDHUB | Bluetooth | service data | MED | 0xFEAA frame type 0x40 or 0x41: Google Find Hub |

## BT: other Bluetooth devices

65 signs.

| Type | Shown as | Radio | Looks at | Confidence | Values |
|---|---|---|---|---|---|
| BT | XPLORE | Bluetooth | 36-bit address | LOW | `00:50:C2:E8:2` |
| BT | CRADLEPOINT | Bluetooth | address | LOW | `00:30:44` `00:E0:1C` |
| BT | DATALOGIC | Bluetooth | address | LOW | `00:07:BE` `00:11:83` `00:18:67` |
| BT | FLIPPER | Bluetooth | address | LOW | 80:E1:26  80:E1:27  0C:FA:22 |
| BT | PEPLINK | Bluetooth | address | LOW | `00:11:6E` `10:56:CA` `6C:A3:D3` `D4:13:F8` |
| BT | PLAUD | Bluetooth | address | LOW | `9C:06:CF` |
| BT | SIERRA | Bluetooth | address | LOW | `00:A0:D5` `28:A3:31` `50:13:9D` `64:CE:6E` `84:DB:2F` `CC:93:4A` |
| BT | SKIMMER? | Bluetooth | address | LOW | `00:1A:7D` `20:13:00` `98:D3:31` |
| BT | TOUGHBOOK | Bluetooth | address | LOW | `4C:36:4E` `B8:20:8E` `BC:3E:0B` |
| BT | ZEBRA | Bluetooth | address | LOW | `00:05:12` `00:07:4D` `00:15:70` `00:23:68` `00:A0:F8` `40:83:DE` `48:8E:B7` `60:95:32` `74:93:A4` `78:B8:D6` `84:24:8D` `88:BC:AC` `90:75:DE` `94:FB:29` `C4:7D:CC` `C8:1C:FE` `FC:59:7A` |
| BT | BLESPAM | Bluetooth | behaviour | MED | the same Apple, Fast Pair or Swift Pair advert from 10 addresses within 3 s |
| BT | MOTOROLA | Bluetooth | company number | LOW | `0x0008` |
| BT | PLAUD | Bluetooth | company number | LOW | `0x0FB2` |
| BT | ALTBEACON | Bluetooth | manufacturer data | LOW | code BEAC |
| BT | IBEACON | Bluetooth | manufacturer data | LOW | 0x004C type 0x02 length 0x15 |
| BT | FLIPPER | Bluetooth | name | MED | `Flipper` |
| BT | SKIMMER | Bluetooth | name | MED | HC-03 HC-05 HC-06 HC-08 HC05 HC06 LINVOR RNBT-xxxx (the whole name): possible card skimmer |
| BT | BISCUIT | Bluetooth | name, pattern | LOW | `^biscuit` |
| BT | DEAUTHER | Bluetooth | name, pattern | LOW | `^deauther` |
| BT | HALEHOUND | Bluetooth | name, pattern | LOW | `halehound` |
| BT | NYANBOX | Bluetooth | name, pattern | LOW | `nyanbox` |
| BT | PINEAPPLE | Bluetooth | name, pattern | LOW | `hak5` `pineapple` |
| BT | PLAUD | Bluetooth | name, pattern | LOW | `NotePin` `^PLAUD` |
| BT | PWNAGOTCHI | Bluetooth | name, pattern | MED | `pwnagotchi` |
| BT | WARDRIVE | Bluetooth | name, pattern | LOW | `^WardriveESP` `^iosESP` |
| BT | BNAME | Bluetooth | name, word | LOW | `MeshCore-` |
| BT | FASTPAIR | Bluetooth | service | LOW | 0xFE2C |
| BT | FLIPPER | Bluetooth | service | HIGH | 0x3081 black, 0x3082 white, 0x3083 clear case; 0x3080 colour not set (MED) |
| BT | MESH | Bluetooth | service | LOW | 0x1827 or 0x1828 |
| BT | EDDYSTONE | Bluetooth | service data | LOW | 0xFEAA frame type 0x00, 0x10, 0x20 or 0x30 |
| BT | AXON-FAKE | Bluetooth | service data text | MED | X87002FP4: the fixed serial number of a published Axon imitator |

## WIFI: other Wi-Fi devices

99 signs.

| Type | Shown as | Radio | Looks at | Confidence | Values |
|---|---|---|---|---|---|
| WIFI | SILVUS | Wi-Fi | 28-bit address | LOW | `C4:7C:8D:A` |
| WIFI | PWNAGOTCHI | Wi-Fi | 36-bit address | HIGH | `DE:AD:BE:EF:D` |
| WIFI | XPLORE | Wi-Fi | 36-bit address | LOW | `00:50:C2:E8:2` |
| WIFI | CAMBIUM | Wi-Fi | address | LOW | `00:04:56` `30:CB:C7` `58:C1:7A` `90:14:AF` `90:6D:62` `B4:A2:5C` `BC:A9:93` `BC:E6:7C` `FC:11:65` |
| WIFI | CRADLEPOINT | Wi-Fi | address | LOW | `00:30:44` `00:E0:1C` |
| WIFI | DATALOGIC | Wi-Fi | address | LOW | `00:07:BE` `00:11:83` `00:18:67` |
| WIFI | INSEEGO | Wi-Fi | address | LOW | `00:15:FF` `18:EE:86` `28:80:A2` `78:0C:71` `E0:86:14` |
| WIFI | LANTRONIX | Wi-Fi | address | LOW | `00:0D:2C` `00:0F:2C` `00:80:A3` `00:C0:F2` |
| WIFI | MIMOSA | Wi-Fi | address | LOW | `20:B5:C6` `84:9C:A4` `8C:B6:C5` `90:70:BF` `CC:54:FE` `D0:B0:DF` |
| WIFI | MOTOROLA | Wi-Fi | address | LOW | `00:04:7D` `00:18:85` `00:1F:92` `10:74:6F` `4C:CC:34` `9C:86:2B` `B8:E2:8C` |
| WIFI | PEPLINK | Wi-Fi | address | LOW | `00:11:6E` `10:56:CA` `6C:A3:D3` `D4:13:F8` |
| WIFI | PEPWAVE | Wi-Fi | address | LOW | `00:1A:DD` `A8:C0:EA` |
| WIFI | PERSISTENT | Wi-Fi | address | LOW | `00:18:A6` |
| WIFI | PINEAPPLE? | Wi-Fi | address | LOW | `02:13:37` `02:C0:CA` |
| WIFI | PLAUD | Wi-Fi | address | LOW | `9C:06:CF` |
| WIFI | RAJANT | Wi-Fi | address | LOW | `84:8D:84` |
| WIFI | SIERRA | Wi-Fi | address | LOW | `00:14:3E` `00:A0:D5` `28:A3:31` `50:13:9D` `64:CE:6E` `84:DB:2F` `CC:93:4A` |
| WIFI | SIKLU | Wi-Fi | address | LOW | `00:24:A4` |
| WIFI | TOUGHBOOK | Wi-Fi | address | LOW | `4C:36:4E` `B8:20:8E` `BC:3E:0B` |
| WIFI | ZEBRA | Wi-Fi | address | LOW | `00:05:12` `00:07:4D` `00:15:70` `00:23:68` `00:A0:F8` `40:83:DE` `48:8E:B7` `60:95:32` `74:93:A4` `78:B8:D6` `84:24:8D` `88:BC:AC` `90:75:DE` `94:FB:29` `C4:7D:CC` `C8:1C:FE` `FC:59:7A` |
| WIFI | DEAUTH | Wi-Fi | behaviour | MED | 15 or more deauthentication or disassociation frames from one sender within 1 s |
| WIFI | KARMA | Wi-Fi | behaviour | MED | one sender answers for 5 or more network names within 30 s |
| WIFI | TWIN | Wi-Fi | behaviour | MED | one name on an open and on a protected access point of different makers |
| WIFI | CRADLEPOINT | Wi-Fi | network name, pattern | LOW | `^Cradlepoint-[0-9A-Fa-f]{4}$` `^IBR[0-9]{3,4}-[0-9A-Fa-f]{4}$` `^R[12][0-9]{3}-[0-9A-Fa-f]{4}$` |
| WIFI | DEAUTHER | Wi-Fi | network name, pattern | LOW | `^pwned$` |
| WIFI | HALEHOUND | Wi-Fi | network name, pattern | LOW | `halehound` |
| WIFI | LE NETWORK | Wi-Fi | network name, pattern | LOW | `^PD[- _]?[A-Z]{2,4}$` `^SO[- _]?[A-Z]{2,4}$` |
| WIFI | NYANBOX | Wi-Fi | network name, pattern | LOW | `nyanbox` |
| WIFI | PEPLINK | Wi-Fi | network name, pattern | MED | `^PEPWAVE_[0-9A-F]{4}$` |
| WIFI | PINEAPPLE | Wi-Fi | network name, pattern | MED | `^hak5` `^pineapple` |
| WIFI | PWNAGOTCHI | Wi-Fi | network name, pattern | MED | `pwnagotchi` |
| WIFI | SIERRA | Wi-Fi | network name, pattern | LOW | `^AirLink[-_ ]?[0-9A-Fa-f]{4,}$` `^MP70_[0-9A-Fa-f]{4}$` `^RV50_[0-9A-Fa-f]{4}$` `^Sierra[0-9]+_[0-9A-Fa-f]{4}$` |
| WIFI | SSID | Wi-Fi | network name, word | LOW | `FIRSTNET` `LEnet` |
