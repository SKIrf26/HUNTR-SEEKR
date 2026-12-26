# Changelog

All notable changes are listed here. Each board's folder has its own, more detailed `CHANGELOG.md`.

The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

## [Unreleased]

### Added
- **Feature update (2026-12-26), all eight boards.** Each board gets every feature its hardware can do. Compiled for all eight boards, and the screens were run in a computer simulation (every new screen, plus random taps and random radio data). **Not yet run on real boards.** Each board's own changelog lists exactly what it got.
  - All boards: a Tools screen with Map, BT house (Bluetooth devices sorted by kind), Channels (how busy each Wi-Fi channel is), Drones and pilots, Drone log, Hunt focus and Diagnostics; Inspect on the Track screen (maker, last frame, who it talks to, who sends de-authentication frames); the TACTICAL and CYBERDECK looks; a POLICE type with new address blocks for police-equipment makers; a richer session log.
  - Detection lists: Cradlepoint, Sierra Wireless and Peplink fleet routers go from medium to low confidence. The lists are identical on all eight boards.
  - Boards with GPS pins (both CYDs, both S3 boards, both C6 1.47 boards): GPS screen with satellites and signal bars, waypoints, the walked track, WiGLE export.
  - Boards that use a microSD card (both CYDs, LCD 3.5): Wi-Fi frame capture to `.pcap`.
  - Both CYDs: the SWEEP page.
  - Both S3 boards, both C6 1.47 boards and the CYD 2.8: device fingerprint rules, Drone Remote ID over Wi-Fi Aware and Bluetooth spam detection. The CYD 2.8 also gets the rogue Wi-Fi alerts, `uuid` rules and `sigs_update.txt`.
  - Everything still only listens. Features that transmit were left out.
- Signature update (2026-10-30), checked against colonelpanichacks/flock-you and Unified Blue (MIT) and valleytechsolutions/Dragon-Detector (MIT): Flock "FS Ext Battery" pack Bluetooth address prefixes and 10-digit pack names (low confidence), the Flock accessory Bluetooth service (high), Axon service FE6B, DJI and DJI Baiwang drone prefixes, more Luxottica glasses prefixes, Meta/Snap glasses services (low), Tile service FD84, DULT unwanted-tracker-alert tags, and the Flipper Devices address prefix 0C:FA:22. Shared chip-maker prefixes (Amazon, Espressif, Realtek, Atheros and similar) were left out on purpose because they would flag ordinary gadgets. Not yet run on a real board.
- Signature update (2026-11-28), prefixes checked against the IEEE address registry and the makers' own manuals: dashcam and fleet-camera makers (BlackVue, 70mai, Thinkware, Lytx, Samsara) by hardware-address block and by set-up network name (VIOFO, BlackVue, 70mai, Thinkware, NEXTBASE, ROVE, REDTIGER, VANTRUE); the common hidden WiFi camera apps' set-up network names (LookCam, HDWiFiCam, TinyCam, YCC365, Sricam, Yoosee, Zosi and the UID-shaped name used by the CS2 cameras); Rokid glasses; a Skimmer-module prefix; Flock-related plate-reader and speed-camera makers (Jenoptik, Selex, Neology, Kapsch, Redflex), Motorola Solutions blocks, Safety Vision, SEON, Digital Barriers and Decatur radar; Pwnagotchi, Pineapple, deauther, nyanBOX and HaleHound names; the PLAUD NotePin AI recorder pendant by Bluetooth name. Removed or lowered after the check: four "Meta glasses" prefixes that turned out to belong to Apple and Hewlett Packard Enterprise (or to nobody), an Espressif prefix that had been counted as Flock, a Samsung prefix that had been counted as Flock, an Intel prefix that had been counted as Reolink, a prefix registered to Orient Power, and the generic camera-name hints `A9-`, `CAM-` and `IPCAM`; `Penguin` now needs the hyphen; the locally administered Flock address 82:6B:F2 and Axon E4:05:40 are now graded lower. Not yet run on hardware.
- Signature update (2026-12-15), hardware-address blocks checked against the public IEEE address registry, and the choice of entries cross-checked against the published work of SquachWatch-CYD, Flock-You-Android and Dragon-Detector: 64 more Wi-Fi address blocks that the project's newer builds already had (camera, drone, fleet-router and radar makers such as GoPro, Insta360, Verkada, Cambium, Mimosa, Inseego, Imilab, Lantronix, Selex, Bosch, Genetec, FLIR, Autel, DJI Ronin, Rosco, Kustom Signals, Safety Vision), plus new ones: Adaptive Recognition (plate readers, shown as Flock-type, medium), Insta360 and Snap (cameras and glasses, medium), Shield AI (drone, medium) and PLAUD (recorder pendant, low); Bluetooth company IDs for Insta360 (medium), Axis and PLAUD (low); Bluetooth service IDs for Verkada, GoPro and Insta360 cameras (medium); the Wardrive tool names `WardriveESP` and `iosESP` (low); the Teal Drones and Redflex address blocks raised from low to medium. Left out on purpose: addresses that belong to chip or module makers (a chip maker's address says nothing about the brand), and the Flock QCA9377 default address, which needs new matching code. All eight boards now carry the same detection lists. Not yet run on a real board.
- List sync (2026-12-18): every detection table is now byte-for-byte the same in all eight boards (the Watch, LCD35 and C5 carried one duplicate Elsag row, and the CYD listed some name patterns in a different order; no result changes). The Bluetooth company list gains the 54 newest Bluetooth SIG assigned numbers (0x1117 to 0x114C, e.g. Tive, Hudl, Permobil, Eight Sleep, Hon Hai Precision), so the boards now know 4,076 company names. One-page sheet: `docs/HUNTR-SEEKR_List_Sync_2026-12-18.pdf`. The C5 download still carries the October lists until that board is rebuilt. Compiled and linked; not yet run on a real board with these lists.
- New board: **Waveshare ESP32-S3-Touch-LCD-1.47**, in `devices/s3-lcd147/`. It has the same detection as the other boards, plus a Power screen (SLEEP / RESTART) because the board has no power switch. AIM is shown only if the board has a motion sensor; this one normally does not.
- Gunshot-sensor detection: ShotSpotter (SoundThinking), SDS and Flock's Raven sensor are now shown as GUNSHOT and listed under the ALPR group. Raven is recognised from its custom Bluetooth services (two or more together is high confidence, one alone is medium); the older 1.1.x firmware's Health and Location pair is only a low-confidence hint.
- Police body and in-car cameras from makers other than Axon are shown as BODYCAM and listed under the AXON group: Motorola Solutions and WatchGuard (V300, 4RE, VB and SI500 series), Digital Ally (FirstVu), COBAN, Utility, VIEVU, Pro-Vision, ICOP, L3 Mobile-Vision and Zepcam. Most are found by hardware-address block or set-up network name only, so their confidence is lower than Axon's.
- Many more home-camera and doorbell makers, added from the public IEEE address registry (Wyze, Amcrest, Canary, Eagle Eye, Jooan, Swann, Abode, Eufy and others), plus Bluetooth company IDs for Arlo, Hikvision, SimpliSafe, Vivint, Wyze and Anker.
- Flipper Zero detection over Bluetooth: its case-colour service (strong), a "Flipper" name (medium) or only its chip address (low), shown with a FLIPPER type tag.
- New board (in field testing): **Waveshare ESP32-Touch-LCD-3.5**, in `devices/esp32-lcd35/`. The same detection on a 320 x 480 touch screen, with the Track screens and phone page fitted to the larger panel.

### Changed
- Hardware-address rows that are shared with ordinary products now report low confidence, so they read as hints and not firm matches: the Liteon and Silicon Labs modules used by Flock, an Intel module used by Reolink, a WNC module used by Axon, and some Meta-glasses addresses.
- The Groups page cards now name the makers each group covers (ALPR: Flock, Raven, ShotSpotter, Penguin; CAMS: Ring, Wyze, Arlo, Blink, Hikvision, Dahua and more; AXON: the body-camera makers above).

### Fixed
- The drone card on the Track screen ran out of its box on narrow screens, and was partly hidden behind the buttons or the graph in landscape. All boards. (2026-12-26)
- Phone page (Share): Save on the Signatures page did nothing, and the Update page showed the form again after a firmware upload. The form pages answered every request type, so the Save (POST) was answered by the form itself. The form pages now answer only GET. All boards (the C5 image is not rebuilt yet).
- Bluetooth failed to start on the LCD35 and CYD 2.8 builds made on 2026-11-28 (board package 3.3.5 to 3.3.8 renamed the memory-release header that the sketches included). Fixed in both sketches; use the 2026-11-29 images.
- Detection lists brought in line across all eight boards (2026-11-29): the S3, C6 and CYD boards were missing about 130 camera hardware-address rows and a few names that the Watch, LCD35 and C5 had.
- Spontaneous restarts and slowdowns in busy areas, on every board: Bluetooth now reports each device once per scan cycle instead of every advertisement, which flooded the Bluetooth task (small stack) and starved the rest of the firmware. The scan restarts briefly (every 2 s, every 0.5 s while tracking a Bluetooth device) so signal strength and "still here" keep updating. Found and fixed by Alfa ([@AlfaBeta2000](https://github.com/AlfaBeta2000), [#4](https://github.com/SKIrf26/HUNTR-SEEKR/issues/4)); run on the Watch for more than 5 hours with every group armed and no restart. The other boards have the same change and have not been run with it yet.
- Watch: the Report and Ignored pages scroll, with a scroll bar.

These apply to all boards. Each board's own changelog has the details.

## [Public Beta 1] - 2026-10-15

### Added
- One-button edition for the plain Waveshare ESP32-C6-LCD-1.47 (no touch panel), in `devices/c6-lcd147-button/`: the whole interface runs on the BOOT button (TAP = next, HOLD = select, LONG = back). Built on the current detection code and run on a real board (starts, shows the interface, finds Wi-Fi networks).

### Changed
- Hardware status updated: the Waveshare ESP32-S3-Touch-LCD-1.69 and the ESP32-2432S028 (CYD 2.8) have now been run on real boards by the project and work, including Wi-Fi scanning and Bluetooth. The earlier CYD Bluetooth start-up fault is fixed. Status wording updated in the README, release notes, changelogs and start-here files.

## [Public Beta 1] - 2026-10-14

### Added
- First public release, for five boards: Waveshare ESP32-C6-Touch-AMOLED-2.06, Waveshare ESP32-S3-Touch-LCD-1.69, Waveshare ESP32-C6-Touch-LCD-1.47, NM-CYD-C5 and ESP32-2432S028.
- Full source code, user guide (PDF, normal and two booklet versions), plain-text help, build notes and a code map for each board.
- GNU GPL v3 licence, with third-party notices and licence texts.
