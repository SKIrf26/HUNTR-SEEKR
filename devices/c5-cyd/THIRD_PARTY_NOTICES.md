# Third-party notices

HUNTR/SEEKR itself is released under the **GNU General Public License v3.0** (see [LICENSE](LICENSE)). Copyright (C) 2026 SKIrf Labs.

It is built with, and links against, the open-source components below. Their licences are all compatible with distributing a combined GPL v3 firmware. Copies of the licence texts are in the `licenses/` folder.

| Component | Used for | Licence | Copy of licence |
|---|---|---|---|
| Arduino-ESP32 core (Espressif Systems), incl. ESP-IDF components | Runtime, Wi-Fi, Bluetooth, 802.15.4, file system | LGPL 2.1 or later, with Apache 2.0 and other permissive parts for the underlying ESP-IDF | [licenses/LGPL-2.1.txt](licenses/LGPL-2.1.txt), [licenses/Apache-2.0.txt](licenses/Apache-2.0.txt); see the core's own repository for the full per-component list |
| TFT_eSPI (Bodmer), with the ESP32-C5 files supplied by the board maker (RockBase-iot/NM-CYD-C5) | Display driver and drawing | FreeBSD (BSD 2-clause); parts derived from Adafruit libraries (BSD / MIT) | [licenses/BSD-TFT_eSPI.txt](licenses/BSD-TFT_eSPI.txt) |
| XPT2046_Touchscreen (Paul Stoffregen) | Touch controller | MIT | [licenses/MIT-XPT2046_Touchscreen.txt](licenses/MIT-XPT2046_Touchscreen.txt) |
| TinyGPSPlus (Mikal Hart) | NMEA parsing (only used if a GPS module is wired) | LGPL 2.1 or later | [licenses/LGPL-2.1.txt](licenses/LGPL-2.1.txt) |
| bluetooth-numbers-database (Nordic Semiconductor) | Bluetooth company names in the built-in lists (shortened) | BSD 3-Clause | [licenses/BSD-3-Clause-Nordic-bluetooth-numbers-database.txt](licenses/BSD-3-Clause-Nordic-bluetooth-numbers-database.txt) |
| Inter typeface (The Inter Project Authors) | Glyph shapes drawn on screen | SIL Open Font License 1.1 | [licenses/OFL-1.1-Inter.txt](licenses/OFL-1.1-Inter.txt) |
| Share Tech Mono (Carrois Type Design) | Glyph shapes drawn on screen | SIL Open Font License 1.1 | [licenses/OFL-1.1-Share-Tech-Mono.txt](licenses/OFL-1.1-Share-Tech-Mono.txt) |
| Oxanium (The Oxanium Project Authors) | Glyph shapes drawn on screen | SIL Open Font License 1.1 | [licenses/OFL-1.1-Oxanium.txt](licenses/OFL-1.1-Oxanium.txt) |

## About the font data
The firmware contains pre-rendered, anti-aliased glyph bitmaps generated from the typefaces above (SIL OFL 1.1). The bitmaps are derivatives of the font software and remain under the OFL; they are not sold on their own. The copyright lines are in the licence files in `licenses/`. They are in `src/HUNTR-SEEKR_C5_CYD/Fonts_Standard.h` and `Fonts_Terminal.h`.

## About the Bluetooth company names
The Bluetooth company names in the built-in lists come from the Bluetooth SIG assigned numbers, as published by Nordic Semiconductor in the bluetooth-numbers-database (BSD 3-Clause, Copyright (c) 2019 - 2020, Nordic Semiconductor ASA). The names are shortened for the display.

## About the hardware-address prefixes
Many of the maker address prefixes in the built-in lists (the first 3, 7 or 9 characters of a device's hardware address) were checked against, or taken from, the public address-block listings of the IEEE Registration Authority (MA-L, MA-M and MA-S). The firmware keeps only the prefix and a short maker tag. Which maker a block was assigned to says nothing about who owns or uses a particular device.

## Trademarks
Names such as RockBase, NMTech, Espressif, Arduino, AirTag, Tile, SmartTag, Wyze, Axon, Flock, and the other brand and product names that appear in the detection lists or screenshots belong to their respective owners. They are used only to describe what the scanner recognises. This project is not affiliated with, endorsed by, or sponsored by any of them.

## Binary releases
A pre-built `.bin` attached to a GitHub Release contains compiled code from the components above. The library sources are available from the projects named in the table.

## About the Flock, Axon and drone signature additions (30 Oct 2026)
Some Bluetooth address prefixes, names and service identifiers for Flock accessories (the "FS Ext Battery" pack prefixes, the 10-digit pack name and the accessory Bluetooth service) come from the public research in [colonelpanichacks/flock-you](https://github.com/colonelpanichacks/flock-you) and [oui-spy-unified-blue](https://github.com/colonelpanichacks/oui-spy-unified-blue) (MIT, Copyright (c) 2026 colonelpanichacks), which in turn credit NitekryDPaul, DeFlockJoplin and Will Greenberg (wgreenberg). The Axon service, DJI, DJI Baiwang and Luxottica prefixes, glasses and tracker service identifiers and the Flipper address prefix were cross-checked against [valleytechsolutions/Dragon-Detector](https://github.com/valleytechsolutions/Dragon-Detector) (MIT, Copyright (c) 2026 Valleytech Custom Solutions). Only facts (identifiers) were used; no source code was copied. A match on a hardware address, name or service identifier does not prove what a device is.

## About the 28 Nov 2026 signature update
Hardware-address blocks were read from the public IEEE registry (a registered address block is a fact, not a creative work); dashcam, fleet-camera and hidden-camera network names come from the makers' manuals and support pages. The choice of what to include, what to grade low, and what to leave out was cross-checked against the published audits in [skizzophrenic/SquachWatch-CYD](https://github.com/skizzophrenic/SquachWatch-CYD) (GPL v3, the same licence as this project), [valleytechsolutions/Dragon-Detector](https://github.com/valleytechsolutions/Dragon-Detector) (MIT) and [ReconGrunt/FlipDeFlock](https://github.com/ReconGrunt/FlipDeFlock) (GPL v3), which also found that several widely circulated "Meta glasses" and "Flock" prefixes belong to Apple, Hewlett Packard Enterprise, Espressif and Samsung; those were removed here. Only facts (identifiers) were used; no source code was copied. A match on a hardware address or a network name is a hint, not proof of what a device is.

## About the 15 Dec 2026 signature update
Hardware-address blocks were read from the public IEEE registry (a registered address block is a fact, not a creative work). The choice of what to include, what to grade low, and what to leave out was cross-checked against the published lists and audits in [skizzophrenic/SquachWatch-CYD](https://github.com/skizzophrenic/SquachWatch-CYD) (GPL v3, the same licence as this project), [MaxwellDPS/Flock-You-Android](https://github.com/MaxwellDPS/Flock-You-Android) (GPL-3.0; its own audit found that F4:CE:36 belongs to Nordic Semiconductor, not Axon, and that two sightings a few minutes apart is traffic, not a tail), [valleytechsolutions/Dragon-Detector](https://github.com/valleytechsolutions/Dragon-Detector) (MIT), and the WardriveESP tool names from RocketGod's WardriveESP (MIT). Only facts (identifiers) were used; no source code was copied. A match on a hardware address, a name or a service identifier is a hint, never proof.

## About the detection check of 26 Dec 2026
The rules were checked against the public registries (IEEE address blocks through oui-data 2.1.89; Bluetooth company numbers through Nordic Semiconductor's database) and against the published notes of these projects. Only facts (identifiers and message formats) were used; no source code was copied.

- [colonelpanichacks/flock-you](https://github.com/colonelpanichacks/flock-you) (MIT): the Flock probe signature, credited there to NitekryDPaul and DeFlockJoplin, and the idea of grading a find by how it was heard
- [MaxwellDPS/Flock-You-Android](https://github.com/MaxwellDPS/Flock-You-Android) (GPL 3.0): which Axon messages are genuine, and the imitator's fixed serial number
- [skizzophrenic/SquachWatch-CYD](https://github.com/skizzophrenic/SquachWatch-CYD) (GPL 3.0): false-positive notes, and its credits to all-cameras-are-beacons (soyboi1312, Apache 2.0) for the `BWCDEVICE` byte orders and the `FS-` names

## About the "what is it" names, maker names and BT HOUSE (26 Dec 2026)
These tables only name things on the BT HOUSE and Inspect screens. They never raise an alert.

| Source | Used for | Licence |
|---|---|---|
| Theengs Decoder | Device conditions and names; the condition check in `names_core.h` is a port of its `checkDeviceMatch` | GPL 3.0, the same licence as this project ([LICENSE](LICENSE)) |
| Home Assistant | Bluetooth matchers, address prefixes and integration names | Apache 2.0, [licenses/Apache-2.0.txt](licenses/Apache-2.0.txt) |
| Zephyr Project | Names of the Bluetooth appearance values | Apache 2.0, [licenses/Apache-2.0.txt](licenses/Apache-2.0.txt) |
| GhostESP | Model numbers only | GPL 3.0 ([LICENSE](LICENSE)) |
| zigbee-herdsman | Zigbee and Matter manufacturer codes | MIT, [licenses/MIT-zigbee-herdsman.txt](licenses/MIT-zigbee-herdsman.txt) |
| oui-data (silverwind) | The IEEE address-block list in machine-readable form | BSD 2-Clause, [licenses/BSD-2-Clause-oui-data.txt](licenses/BSD-2-Clause-oui-data.txt) |
| Wireshark manufacturer list | Older IEEE address blocks (IAB) that are no longer in the current list | GPL 2.0 or later; used here under GPL 3.0 ([LICENSE](LICENSE)) |
| bluetooth-numbers-database (Nordic Semiconductor) | Standard Bluetooth service names | BSD 3-Clause, [licenses/BSD-3-Clause-Nordic-bluetooth-numbers-database.txt](licenses/BSD-3-Clause-Nordic-bluetooth-numbers-database.txt) |

The data was converted to C tables, shortened and packed for this project (changed files). The maker of an address block says nothing about who owns or uses a device.
