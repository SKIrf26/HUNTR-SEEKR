# Changelog

All notable changes to this project are listed here.
The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

## [Unreleased]

### Added
- **Device database (2026-12-26)**: every signature, number and rule the firmware uses, in one place: [device database](../../docs/device-database/README.md).
- **Detection check (2026-12-26)**: every list and rule was checked against the IEEE and Bluetooth registries and the work of other projects. Compiled for every board and checked on a computer against 91 sample signals. **Not yet run on a real board.** The changes are under Changed.
- **Feature update (2026-12-26)**. Run on this board by the project on 26 Dec 2026: it flashes, starts, finds devices and runs without trouble. Not every new screen has been tried one by one.
  - **Tools screen** (**SETUP > Tools**): one place for the new screens below.
  - **GPS**: fix, position, height, speed, heading, grid square, satellites used and in view, a sky plot and signal bars, and SAVE for a waypoint. It needs a GPS module (optional extra).
  - **Drones and pilots**, on the GPS screen: every drone heard by Remote ID with its position, height, speed and heading, and the position its pilot broadcast.
  - **Map**: a plain north-up plot with a scale bar (no map pictures). You, the track you walked, your finds at the place their signal was strongest, drones and pilots.
  - **BT house**: every Bluetooth address heard, sorted by the kind of device (TV, speaker, light, phone, printer and so on). Tap a kind for the list, then a device to track it.
  - **Channels**: how busy each 2.4 GHz Wi-Fi channel is, with a history and the strongest networks. It only listens. Normal scanning pauses while it runs.
  - **Inspect** (INFO on the Track screen): the maker of the tracked device, what its last frame said (security, Wi-Fi generation, country, services), its first bytes, who it is talking to (LINKS), and who is sending de-authentication frames with their reason codes.
  - **Drone log**: every Remote ID position heard, one line each, in `skiscan_rid_<session>.csv`.
  - **Hunt focus**: while you track one device, the radio stays with it instead of scanning everything.
  - **Diagnostics**: writes a short report (`skiscan_diag.txt`) that helps with bug reports. It holds no device addresses.
  - **Restart** in Tools.
  - **Two new looks**, TACTICAL and CYBERDECK, in SETUP.
  - **Detection checks this board was missing**: device fingerprint codes with `ie` rules for them, Drone Remote ID over Wi-Fi Aware, and Bluetooth spam detection.
  - **Richer session log**: GPS height, accuracy, satellites and time, the place where the signal was strongest, drone speed and heading, and the pilot position and operator ID. With a GPS fix the log is also saved as a WiGLE upload file (`_wigle.csv`), next to the KML and GeoJSON files.
  - **POLICE type**: police radios, light bars and sirens, speed radar and car docks get their own label and are listed under the AXON group. New address blocks for these makers were added.
  - **Detection lists**: the fleet routers from Cradlepoint, Sierra Wireless and Peplink are now low confidence instead of medium, because ordinary businesses use them too. The lists are identical on all eight boards.
  - Left out here: frame capture (this firmware does not use an SD card on this board).
- Signature update (2026-10-30), checked against colonelpanichacks/flock-you and Unified Blue (MIT) and valleytechsolutions/Dragon-Detector (MIT): Flock "FS Ext Battery" pack Bluetooth address prefixes and 10-digit pack names (low confidence), the Flock accessory Bluetooth service (high), Axon service FE6B, DJI and DJI Baiwang drone prefixes, more Luxottica glasses prefixes, Meta/Snap glasses services (low), Tile service FD84, DULT unwanted-tracker-alert tags, and the Flipper Devices address prefix 0C:FA:22. Shared chip-maker prefixes (Amazon, Espressif, Realtek, Atheros and similar) were left out on purpose because they would flag ordinary gadgets. Not yet run on a real board.
- Signature update (2026-11-28), prefixes checked against the IEEE address registry and the makers' own manuals: dashcam and fleet-camera makers (BlackVue, 70mai, Thinkware, Lytx, Samsara) by hardware-address block and by set-up network name (VIOFO, BlackVue, 70mai, Thinkware, NEXTBASE, ROVE, REDTIGER, VANTRUE); the common hidden WiFi camera apps' set-up network names (LookCam, HDWiFiCam, TinyCam, YCC365, Sricam, Yoosee, Zosi and the UID-shaped name used by the CS2 cameras); Rokid glasses; a Skimmer-module prefix; Flock-related plate-reader and speed-camera makers (Jenoptik, Selex, Neology, Kapsch, Redflex), Motorola Solutions blocks, Safety Vision, SEON, Digital Barriers and Decatur radar; Pwnagotchi, Pineapple, deauther, nyanBOX and HaleHound names; the PLAUD NotePin AI recorder pendant by Bluetooth name. Removed or lowered after the check: four "Meta glasses" prefixes that turned out to belong to Apple and Hewlett Packard Enterprise (or to nobody), an Espressif prefix that had been counted as Flock, a Samsung prefix that had been counted as Flock, an Intel prefix that had been counted as Reolink, a prefix registered to Orient Power, and the generic camera-name hints `A9-`, `CAM-` and `IPCAM`; `Penguin` now needs the hyphen; the locally administered Flock address 82:6B:F2 and Axon E4:05:40 are now graded lower. Not yet run on hardware.
- Signature update (2026-12-15), hardware-address blocks checked against the public IEEE address registry, and the choice of entries cross-checked against the published work of SquachWatch-CYD, Flock-You-Android and Dragon-Detector: 64 more Wi-Fi address blocks that the project's newer builds already had (camera, drone, fleet-router and radar makers such as GoPro, Insta360, Verkada, Cambium, Mimosa, Inseego, Imilab, Lantronix, Selex, Bosch, Genetec, FLIR, Autel, DJI Ronin, Rosco, Kustom Signals, Safety Vision), plus new ones: Adaptive Recognition (plate readers, shown as Flock-type, medium), Insta360 and Snap (cameras and glasses, medium), Shield AI (drone, medium) and PLAUD (recorder pendant, low); Bluetooth company IDs for Insta360 (medium), Axis and PLAUD (low); Bluetooth service IDs for Verkada, GoPro and Insta360 cameras (medium); the Wardrive tool names `WardriveESP` and `iosESP` (low); the Teal Drones and Redflex address blocks raised from low to medium. Left out on purpose: addresses that belong to chip or module makers (a chip maker's address says nothing about the brand), and the Flock QCA9377 default address, which needs new matching code. All eight boards now carry the same detection lists. Not yet run on a real board.
- List sync (2026-12-18): every detection table is now byte-for-byte the same in all eight boards (the Watch, LCD35 and C5 carried one duplicate Elsag row, and the CYD listed some name patterns in a different order; no result changes). The Bluetooth company list gains the 54 newest Bluetooth SIG assigned numbers (0x1117 to 0x114C, e.g. Tive, Hudl, Permobil, Eight Sleep, Hon Hai Precision), so the boards now know 4,076 company names. Compiled and linked; not yet run on a real board with these lists.
- Gunshot-sensor detection: ShotSpotter (SoundThinking), SDS and Flock's Raven sensor are now shown as GUNSHOT and listed under the ALPR group. Raven is recognised from its custom Bluetooth services (two or more together is high confidence, one alone is medium); the older 1.1.x firmware's Health and Location pair is only a low-confidence hint.
- Police body and in-car cameras from makers other than Axon are shown as BODYCAM and listed under the AXON group: Motorola Solutions and WatchGuard (V300, 4RE, VB and SI500 series), Digital Ally (FirstVu), COBAN, Utility, VIEVU, Pro-Vision, ICOP, L3 Mobile-Vision and Zepcam. Most are found by hardware-address block or set-up network name only, so their confidence is lower than Axon's.
- Many more home-camera and doorbell makers, added from the public IEEE address registry (Wyze, Amcrest, Canary, Eagle Eye, Jooan, Swann, Abode, Eufy and others), plus Bluetooth company IDs for Arlo, Hikvision, SimpliSafe, Vivint, Wyze and Anker.
- Flipper Zero detection over Bluetooth: its case-colour service (strong), a "Flipper" name (medium) or only its chip address (low), shown with a FLIPPER type tag.

### Changed
- **False Axon and Flock reports.** A brand name now has to stand as a whole word. Before, "Jaxon's iPhone" or "Saxon" was reported as Axon with high confidence, and "Flockhart" as Flock. The same fix covers every name in the lists (Tile in "Textile", Nest in "Honest", Ring- in "Spring-" and so on).
- **Axon is judged by what it really sends**: its own address block, its service with data, its company number with an Axon serial number, or the `BWCDEVICE` text in either byte order. The bare company number is now only a hint. A Wistron Neweb address block that many other makers share was removed, and `E4:05:40`, which is not in the IEEE registry, went from medium to low. A published Axon imitator is shown as AXON-FAKE.
- **Flock cameras and ordinary laptops**: Flock uses radio modules that are also in laptops. Such a module looking for any network is now medium instead of high. It is high only with Flock's own address block or the published Flock probe signature, which is now checked.
- **Confidence no longer leaks between types.** A strong sign of one type used to lend its confidence to a weaker sign of another type on the same device. The strongest sign now decides both, and a device already in the list changes type when a stronger sign arrives.
- **Bluetooth Remote ID and tags sent as service data are now recognised.** The check only looked at the list of services, so a drone that sends Remote ID over Bluetooth the usual way, and some Tile and SmartTag trackers, were missed.
- A phone asking for a camera's or drone's network is no longer shown as that camera or drone with high confidence. A Bluetooth serial module (service `0xFFE0`) is no longer called a DJI drone.
- The access point scan that takes over when listening stalls now uses the same rules as normal listening, your own rules included.
- 129 doubled rows were removed from the address lists, plus three blocks that belong to others (Sony/Liteon, Wistron Neweb, NEC) and one that is not a real address. No camera maker was dropped.
- Flash layout is now the 4 MB "Huge APP" layout. The same image works on 4 MB and 8 MB boards and no longer fails to start when a flasher rewrites it to the flash size it detects.
- The blue ALIENS tracker now matches the one on the ESP32-S3-Touch-LCD-1.69: in AIM it shows the real bearing, the uncertainty arc and turn chevrons, and the network name is the title. Text is laid out for the narrow screen and the short landscape.
- Hardware-address rows that are shared with ordinary products now report low confidence, so they read as hints and not firm matches: the Liteon and Silicon Labs modules used by Flock, an Intel module used by Reolink, a WNC module used by Axon, and some Meta-glasses addresses.
- The Groups page cards now name the makers each group covers (ALPR: Flock, Raven, ShotSpotter, Penguin; CAMS: Ring, Wyze, Arlo, Blink, Hikvision, Dahua and more; AXON: the body-camera makers above).

### Fixed
- The drone card on the Track screen ran out of its box on narrow screens, and was partly hidden behind the buttons or the graph in landscape. (2026-12-26)
- Phone page (Share): Save on the Signatures page did nothing, and the Update page showed the form again after a firmware upload. The form pages answered every request type, so the Save (POST) was answered by the form itself. The form pages now answer only GET.
- Detection lists brought in line across boards (2026-11-29): the S3, C6 and CYD boards were missing about 130 camera hardware-address rows (Hikvision, Dahua, Axis, Amcrest, Hanwha, Lorex, Vivotek and others) and the MeshCore- name that the Watch, LCD35 and C5 had; the CYD also lacked seven tracker names (Nutale, eufy SmartTrack, Orbit Track, TrackR, Jiobit, Cube Tracker, Galaxy SmartTag). All eight boards now carry the same rows. Not yet run on hardware.
- Spontaneous restarts and slowdowns in busy areas: Bluetooth now reports each device once per scan cycle instead of every advertisement, which flooded the Bluetooth task (small stack). The scan restarts briefly (every 2 s, every 0.5 s while tracking a Bluetooth device) so signal strength and "still here" keep updating. Found and fixed by Alfa ([@AlfaBeta2000](https://github.com/AlfaBeta2000), [#4](https://github.com/SKIrf26/HUNTR-SEEKR/issues/4)). The same change is in this board's firmware; it has not been run on this board yet.

## [Public Beta 1] - 2026-10-14

First public release, for the **Waveshare ESP32-C6-Touch-LCD-1.47**.

### Included
- Passive scanning: Wi-Fi (2.4 GHz), Bluetooth LE, Zigbee/Thread (802.15.4), and Drone Remote ID.
- Detection groups (ALPR, AXON, CAMS, GLASS, DRONE, BT, TAGS, WIFI, ZIGBEE/THREAD) with built-in maker and name lists, including the camera makers Amcrest, Lorex, Hikvision, Dahua, Axis, Uniview, Vivotek and Hanwha, and many tracker makers.
- Rogue Wi-Fi alerts (DEAUTH, TWIN, KARMA), fixed-address probe listing (PROBE), device fingerprint codes, Bluetooth spam detection.
- Bluetooth share option for running Wi-Fi and Bluetooth groups together.
- Custom signatures (oui, ssid, ble, cid, uuid, ie; up to 128 rules) and a signature update file (sigs_update.txt).
- Finds list with signal strength, Track screen with a live dBm display and audible feedback.
- **AIM**: a gyro check, a 5-point calibration, then a direction arrow with an uncertainty arc. REDO, FLIP and NUM buttons.
- SWEEP page: walkthrough marks, a baseline of a place and a list of what is new.
- Possible card-skimmer tags (Bluetooth modules still wearing a factory name), Bluetooth type tags, tracker "following" alert.
- Session report, logs (a GPS module adds your position to the log), ignore list, scenes, discreet mode, power saver, landscape and portrait screens, touch calibration.
- Phone page over the board's own Wi-Fi hotspot (live view, clock sync).
- Setup and self-test screens.
- Complete, illustrated user guide (PDF, normal and two booklet versions) and plain-text help files.
- Full source code, build notes and a code map.

### Known limitations
- AIM is the newest feature and the least proven. It is an estimate, never better than +/-15 degrees.
- Hardware status: This release has been run on the real board by the project (start-up, scanning and the Track screen); the other screens were checked in a desktop simulation of the interface, so some features have had less testing on hardware. Please report what you see, good or bad, with the Bug report form.
- The board listens on 2.4 GHz only (the chip has no 5 GHz Wi-Fi), and Wi-Fi and Bluetooth share one radio.
- Updates are done over USB; the phone update page is not supported on this board in this release.
- Detection lists are not exhaustive. Results are hints, not proof.
