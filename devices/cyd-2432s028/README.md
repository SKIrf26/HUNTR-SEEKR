<div align="center">

# HUNTR/SEEKR

**Counter-surveillance signal scanner for the ESP32-2432S028 ("cheap yellow display", CYD 2.8)**

![Status](https://img.shields.io/badge/status-Public%20Beta%201-orange)
![Board](https://img.shields.io/badge/board-ESP32--2432S028-blue)
![Licence](https://img.shields.io/badge/licence-GPL%20v3-green)

![The board: groups, finds, track and report screens](docs/images/overview.png)

<sub>Screen pictures are renderings of the interface produced by a simulator, not photographs of the board.</sub>

</div>

## What it is

HUNTR/SEEKR turns the ESP32-2432S028 (CYD 2.8) into a pocket radio scanner. It **listens** on the 2.4 GHz band for the wireless signals that certain kinds of devices give off, compares them with built-in lists of known makers and names, and shows you what it heard, how strong each signal is, and lets you follow a signal toward its source.

It is passive: it only receives. It does not jam, attack, or connect to anyone's network.

> **Results are hints, not proof.** Names and addresses can be changed or randomized, many devices are not in the lists, and a quiet device may simply be out of range. "Nothing found" never proves nothing is there.

## What it can find

- **Wi-Fi** devices such as security cameras, doorbells, smart glasses, drones and license-plate readers, from their network names and hardware addresses
- **Rogue Wi-Fi signs**: de-authentication floods, open "evil twin" copies of a protected network name, and one transmitter answering to many names - flagged as warnings, not proof
- **Bluetooth LE** devices such as trackers (AirTag and other Find My trackers, Tile, SmartTag, Google Find Hub, Chipolo, Pebblebee), body cameras, smart glasses, Flipper Zero devices, drones, beacons, wearables, smart lights and Fast Pair accessories, each with a type tag
- **Gunshot sensors and police cameras**: ShotSpotter (SoundThinking) and Flock Raven sensors (shown as GUNSHOT), and body or in-car cameras from makers other than Axon, such as Motorola Solutions and WatchGuard, Digital Ally, COBAN and Utility (shown as BODYCAM). Most are matched by address block or set-up network name, so confidence is lower than for Axon.
- **Dash cameras and hidden cameras** (shown as CAMS): dashcams and fleet cameras such as BlackVue, 70mai, Thinkware, Lytx and Samsara, and the set-up network names of the common hidden Wi-Fi camera apps, matched by address block or network name. These are hints with lower confidence than a named brand; a home router can occasionally match. Also the Bluetooth name of PLAUD NotePin AI recorder pendants (shown as BT).
- **Drone Remote ID**: the serial number and position many drones broadcast
- **Possible card skimmers**: Bluetooth modules still wearing a factory name (the kind sometimes hidden in gas pumps and ATM readers). This is a clue, not a verdict.

## Features

- Detection groups with live counts: ALPR, AXON, CAMS, GLASS, DRONE, BT, TAGS, WIFI
- Groups can be armed and disarmed in any order; Wi-Fi and Bluetooth groups keep working together, with a **Bluetooth share** option for when Bluetooth finds are slow
- **Track** screen: a live signal-strength (dBm) display with audible feedback so you can walk toward a source
- Wide maker lists, including many camera makers (Amcrest, Lorex, Hikvision, Dahua, Axis, Uniview, Vivotek, Hanwha), home-camera and doorbell makers (Ring, Wyze, Arlo, Blink, Eufy, Canary, Swann, Abode), gunshot sensors, device-fingerprint codes and Bluetooth spam detection
- Custom signatures (oui, ssid, ble, cid, uuid and ie rules, up to 64) and a signature update file (`sigs_update.txt`)
- Tracker "following" alert, ignore list, scenes, session report and logs (saved to a microSD card or the board's flash; a GPS module adds your position to the log)
- Discreet mode, power saver, landscape and portrait screens, touch calibration, and a Screen colors setting that corrects boards whose display shows swapped or inverted colours
- Phone page over the board's own Wi-Fi hotspot: live view and clock sync
- Self-test screen that checks every part of the hardware

<table>
<tr>
<td><img src="docs/images/arm.png" width="230" alt="Groups"></td>
<td><img src="docs/images/finds.png" width="230" alt="Finds"></td>
<td><img src="docs/images/hunt.png" width="230" alt="Track"></td>
<td><img src="docs/images/report.png" width="230" alt="Report"></td>
</tr>
<tr align="center"><td>Groups</td><td>Finds</td><td>Track</td><td>Report</td></tr>
</table>

## How it decides

Every find shows a confidence: high, medium or low. A maker's own address block or a format nobody else uses is high. A name, or a part that several makers use, is medium or low. The [device database](../../docs/device-database/README.md) lists every signature with its confidence and says how they are combined. The rules were checked and corrected on 26 Dec 2026: compiled and checked on a computer against 91 sample signals, not yet run on a real board.

## New: the Tools screens (26 Dec 2026)

- **Tools screen** (**SETUP > Tools**): one place for the new screens below.
- **GPS**: fix, position, height, speed, heading, grid square, satellites used and in view, a sky plot and signal bars, and SAVE for a waypoint. It needs a GPS module (optional extra).
- **Drones and pilots**, on the GPS screen: every drone heard by Remote ID with its position, height, speed and heading, and the position its pilot broadcast.
- **Map**: a plain north-up plot with a scale bar (no map pictures). You, the track you walked, your finds at the place their signal was strongest, drones and pilots.
- **BT house**: every Bluetooth address heard, sorted by the kind of device (TV, speaker, light, phone, printer and so on). Tap a kind for the list, then a device to track it.
- **Channels**: how busy each 2.4 GHz Wi-Fi channel is, with a history and the strongest networks. It only listens. Normal scanning pauses while it runs.
- **Inspect** (INFO on the Track screen): the maker of the tracked device, what its last frame said (security, Wi-Fi generation, country, services), its first bytes, who it is talking to (LINKS), and who is sending de-authentication frames with their reason codes.
- **Capture**: Wi-Fi frames saved to the microSD card as `skiscan_pcap_<session>_<part>.pcap`, which opens in Wireshark. Off at every start.
- **Drone log**: every Remote ID position heard, one line each, in `skiscan_rid_<session>.csv`.
- **Hunt focus**: while you track one device, the radio stays with it instead of scanning everything.
- **Diagnostics**: writes a short report (`skiscan_diag.txt`) that helps with bug reports. It holds no device addresses.
- **Restart** in Tools.
- **Two new looks**, TACTICAL and CYBERDECK, in SETUP.
- **SWEEP page**: walk through rooms and mark each one, learn a baseline of what is normally there, and see what is new. This board did not have it before.
- **Detection checks this board was missing**: rogue Wi-Fi alerts (DEAUTH, TWIN, KARMA) and fixed-address probe listing (PROBE), device fingerprint codes with `ie` rules for them, Drone Remote ID over Wi-Fi Aware, and Bluetooth spam detection, `uuid` rules and the `sigs_update.txt` file.
- **Richer session log**: GPS height, accuracy, satellites and time, the place where the signal was strongest, drone speed and heading, and the pilot position. With a GPS fix the log is also saved as a WiGLE upload file (`_wigle.csv`), next to the KML and GeoJSON files.
- **POLICE type**: police radios, light bars and sirens, speed radar and car docks get their own label and are listed under the AXON group. New address blocks for these makers were added.
- **Detection lists**: the fleet routers from Cradlepoint, Sierra Wireless and Peplink are now low confidence instead of medium, because ordinary businesses use them too. The lists are identical on all eight boards.

> Run on this board by the project on 26 Dec 2026: it flashes, starts, finds devices and runs without trouble. Not every new screen has been tried one by one.

Not on this board: AIM (no motion sensor); a drone's operator ID, and room for more than 64 custom rules (this chip has the least memory).

How to use them: [help/5_TOOLS.txt](help/5_TOOLS.txt). The PDF user guide does not describe them yet.

## Install

You need an **ESP32-2432S028 (CYD 2.8)** board and a USB **data** cable. Not sure where to start? Read [READ_ME_FIRST.txt](READ_ME_FIRST.txt) and the [help folder](help/).

### Flash the firmware file

1. Download `HUNTR-SEEKR_CYD_2432S028_Public_Beta_1.bin` and `SHA256SUMS.txt` from the [Releases page](https://github.com/SKIrf26/HUNTR-SEEKR/releases).
2. Install Python 3, then `pip install esptool`.
3. Plug in the board and run:

   ```
   esptool --chip esp32 --port YOUR_PORT --baud 460800 write-flash 0x0 HUNTR-SEEKR_CYD_2432S028_Public_Beta_1.bin
   ```
4. The board restarts. The boot screen shows **Public Beta 1** at the bottom. The first start asks you to calibrate the touch screen: press and hold each of the four crosses.

Writing the image resets saved settings (including the touch calibration); logs on the microSD card stay. Step-by-step help, including checking the download, is in [help/2_FLASHING.txt](help/2_FLASHING.txt) and [firmware/README.md](firmware/README.md).

Prefer a browser? The project's [web flasher](https://skirf-labs.tech/) writes the same file from Chrome or Edge, with nothing to install.

### Build it yourself

The complete source is in [`src/`](src/). [docs/BUILDING.md](docs/BUILDING.md) lists the libraries, the Arduino IDE settings and the command-line build; the display set-up for this board is in [`config/`](config/).

## Documentation

The illustrated user guide covers set-up, every screen, the settings, troubleshooting and care:

- [User guide (PDF)](docs/HUNTR-SEEKR_CYD_2432S028_Public_Beta_1_User_Guide.pdf)
- Booklet versions for printing two-sided: [flip on long edge](docs/HUNTR-SEEKR_CYD_2432S028_Public_Beta_1_User_Guide_BOOKLET_flip-long-edge.pdf) / [flip on short edge](docs/HUNTR-SEEKR_CYD_2432S028_Public_Beta_1_User_Guide_BOOKLET_flip-short-edge.pdf)
- Plain-text help: [help/](help/) (getting started, flashing, troubleshooting, FAQ)
- For developers: [docs/BUILDING.md](docs/BUILDING.md) and [docs/CODE_MAP.md](docs/CODE_MAP.md)

## Beta status - what to expect

This is the **first public release**. It is a beta: expect rough edges, and expect some behaviour to change.

- **Hardware status.** The feature update of 26 Dec 2026 was run on the board the same day: it starts, finds devices and runs without trouble. This release has been run on the real board by the project and works, including Wi-Fi scanning and Bluetooth. A Bluetooth start-up fault found on an earlier build is fixed. Not every feature has been tried one by one on the board yet, so some may have had less testing on hardware. Please report what you see, good or bad, with the Bug report form.
- Signal strength is only a rough guide to distance, and one antenna cannot tell which direction a signal comes from. Use the warmer / colder reading and walk around.
- Sound needs a small 8 ohm speaker fitted to the board (see the user guide).
- Update over USB: the phone update page is not supported on this board in this release.
- The board listens on the 2.4 GHz band only. A device on 5 GHz Wi-Fi is not heard.
- The board has one radio shared by Wi-Fi and Bluetooth, so with both armed each hears a little less than it would alone. Turn on SETUP > Bluetooth share if Bluetooth finds are slow.
- The detection lists are not exhaustive.

Found a problem? Open an issue with the **Bug report** form and include what the Serial Monitor (115200 baud) printed.

## Responsible use

This project is meant for defensive, privacy-protecting use: finding out what is around you. Receiving radio signals that are openly broadcast is lawful in many places, but laws differ, and some places restrict particular uses of scanners or of the information you collect. You are responsible for following the laws where you are. Do not use it to identify, follow or harass individual people. A match is a clue about a device, not evidence about a person or a place.

## Credits

Thanks to Alfa ([@AlfaBeta2000](https://github.com/AlfaBeta2000)), who reported the Watch's slowdowns and spontaneous reboots ([#4](https://github.com/SKIrf26/HUNTR-SEEKR/issues/4)), traced them in the serial monitor to Bluetooth duplicate reports and found the fix that is now in every board's firmware. See [CONTRIBUTORS.md](CONTRIBUTORS.md).

## Licence

HUNTR/SEEKR is free software released under the **GNU General Public License v3.0** - see [LICENSE](LICENSE). It comes with **no warranty**. Copyright (C) 2026 SKIrf Labs.

It is built with third-party components under their own licences (LGPL, Apache 2.0, BSD, SIL OFL): see [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

Espressif, Arduino and all brand and product names that appear in the detection lists or screenshots belong to their owners. This project is not affiliated with, or endorsed by, any of them.

## Project files

| Path | Contents |
|---|---|
| `src/` | The firmware source (Arduino sketch) |
| `config/` | Display library set-up for this board |
| `help/` | Plain-text help: getting started, flashing, troubleshooting, FAQ |
| `firmware/` | How the release `.bin` is flashed and checked |
| `docs/` | User guide PDFs, build notes, code map, images |
| `tools/` | Script that turns a build into the release `.bin` and checksum |
| `licenses/` | Licence texts of the third-party components |
| `CHANGELOG.md`, `RELEASE_NOTES.md` | What is in each release |
