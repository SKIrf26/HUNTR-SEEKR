# Changelog

All notable changes to this project are listed here.
The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

## [Port Test 6]

### Added
- **Device database (2026-12-26)**: every signature, number and rule the firmware uses, in one place: [device database](../../docs/device-database/README.md).
- **Detection check (2026-12-26)**: every list and rule was checked against the IEEE and Bluetooth registries and the work of other projects. Compiled for every board and checked on a computer against 91 sample signals. **Not yet run on a real board.** The changes are under Changed.
- **Feature update (2026-12-26)**. Run on this board by the project on 26 Dec 2026: it flashes, starts, finds devices and runs without trouble. Not every new screen has been tried one by one.
  - **Tools screen** (**SETUP > Tools**): one place for the new screens below.
  - **Drones**: every drone heard by Remote ID with its position, height, speed and heading, and the position its pilot broadcast.
  - **Map**: a plain north-up plot with a scale bar (no map pictures). This board has no GPS input, so it shows the positions that drones and pilots broadcast, not your own.
  - **BT house**: every Bluetooth address heard, sorted by the kind of device (TV, speaker, light, phone, printer and so on). Tap a kind for the list, then a device to track it.
  - **Channels**: how busy each 2.4 GHz Wi-Fi channel is, with a history and the strongest networks. It only listens. Normal scanning pauses while it runs.
  - **Inspect** (INFO on the Track screen): the maker of the tracked device, what its last frame said (security, Wi-Fi generation, country, services), its first bytes, who it is talking to (LINKS), and who is sending de-authentication frames with their reason codes.
  - **Capture**: Wi-Fi frames saved to the microSD card as `skiscan_pcap_<session>_<part>.pcap`, which opens in Wireshark. Off at every start.
  - **Drone log**: every Remote ID position heard, one line each, in `skiscan_rid_<session>.csv`.
  - **Hunt focus**: while you track one device, the radio stays with it instead of scanning everything.
  - **Diagnostics**: writes a short report (`skiscan_diag.txt`) that helps with bug reports. It holds no device addresses.
  - **Power** (sleep or restart) in Tools.
  - **Two new looks**, TACTICAL and CYBERDECK, in SETUP.
  - **Richer session log**: drone speed and heading, and the pilot position and operator ID.
  - **POLICE type**: police radios, light bars and sirens, speed radar and car docks get their own label and are listed under the AXON group. New address blocks for these makers were added.
  - **Detection lists**: the fleet routers from Cradlepoint, Sierra Wireless and Peplink are now low confidence instead of medium, because ordinary businesses use them too. The lists are identical on all eight boards.
  - Left out here: GPS (no free pins for a module); AIM (no motion sensor).
- `tools/make_release_bin.py` refuses to make an image when less than 1,024 bytes of instruction RAM are left (see the next line).
- Fix for the first build of the feature update, which stopped before start-up with a black screen on a real board: the instruction RAM was full to the last 212 bytes. The board now has its own small date functions instead of the C library's, which leaves about 4,400 bytes free. Checked in an emulator, where the first build stops the same way and this one starts.
- Documentation: a user guide PDF (`docs/HUNTR-SEEKR_ESP32_LCD35_Port_Test_6_User_Guide.pdf`) and a code map (`docs/CODE_MAP.md`); the README and READ_ME_FIRST now say Port Test 6.
- Signature update (2026-10-30), checked against colonelpanichacks/flock-you and Unified Blue (MIT) and valleytechsolutions/Dragon-Detector (MIT): Flock "FS Ext Battery" pack Bluetooth address prefixes and 10-digit pack names (low confidence), the Flock accessory Bluetooth service (high), Axon service FE6B, DJI and DJI Baiwang drone prefixes, more Luxottica glasses prefixes, Meta/Snap glasses services (low), Tile service FD84, DULT unwanted-tracker-alert tags, and the Flipper Devices address prefix 0C:FA:22. Shared chip-maker prefixes (Amazon, Espressif, Realtek, Atheros and similar) were left out on purpose because they would flag ordinary gadgets. Not yet run on a real board.
- Signature update (2026-11-28), prefixes checked against the IEEE address registry and the makers' own manuals: dashcam and fleet-camera makers (BlackVue, 70mai, Thinkware, Lytx, Samsara) by hardware-address block and by set-up network name (VIOFO, BlackVue, 70mai, Thinkware, NEXTBASE, ROVE, REDTIGER, VANTRUE); the common hidden WiFi camera apps' set-up network names (LookCam, HDWiFiCam, TinyCam, YCC365, Sricam, Yoosee, Zosi and the UID-shaped name used by the CS2 cameras); Rokid glasses; a Skimmer-module prefix; Flock-related plate-reader and speed-camera makers (Jenoptik, Selex, Neology, Kapsch, Redflex), Motorola Solutions blocks, Safety Vision, SEON, Digital Barriers and Decatur radar; Pwnagotchi, Pineapple, deauther, nyanBOX and HaleHound names; the PLAUD NotePin AI recorder pendant by Bluetooth name. Removed or lowered after the check: four "Meta glasses" prefixes that turned out to belong to Apple and Hewlett Packard Enterprise (or to nobody), an Espressif prefix that had been counted as Flock, a Samsung prefix that had been counted as Flock, an Intel prefix that had been counted as Reolink, a prefix registered to Orient Power, and the generic camera-name hints `A9-`, `CAM-` and `IPCAM`; `Penguin` now needs the hyphen; the locally administered Flock address 82:6B:F2 and Axon E4:05:40 are now graded lower. Running on the board since it was built, no problems so far.
- Signature update (2026-12-15), hardware-address blocks checked against the public IEEE address registry, and the choice of entries cross-checked against the published work of SquachWatch-CYD, Flock-You-Android and Dragon-Detector: 64 more Wi-Fi address blocks that the project's newer builds already had (camera, drone, fleet-router and radar makers such as GoPro, Insta360, Verkada, Cambium, Mimosa, Inseego, Imilab, Lantronix, Selex, Bosch, Genetec, FLIR, Autel, DJI Ronin, Rosco, Kustom Signals, Safety Vision), plus new ones: Adaptive Recognition (plate readers, shown as Flock-type, medium), Insta360 and Snap (cameras and glasses, medium), Shield AI (drone, medium) and PLAUD (recorder pendant, low); Bluetooth company IDs for Insta360 (medium), Axis and PLAUD (low); Bluetooth service IDs for Verkada, GoPro and Insta360 cameras (medium); the Wardrive tool names `WardriveESP` and `iosESP` (low); the Teal Drones and Redflex address blocks raised from low to medium. Left out on purpose: addresses that belong to chip or module makers (a chip maker's address says nothing about the brand), and the Flock QCA9377 default address, which needs new matching code. All eight boards now carry the same detection lists. Not yet run on a real board.
- List sync (2026-12-18): every detection table is now byte-for-byte the same in all eight boards (the Watch, LCD35 and C5 carried one duplicate Elsag row, and the CYD listed some name patterns in a different order; no result changes). The Bluetooth company list gains the 54 newest Bluetooth SIG assigned numbers (0x1117 to 0x114C, e.g. Tive, Hudl, Permobil, Eight Sleep, Hon Hai Precision), so the boards now know 4,076 company names. Compiled and linked; not yet run on a real board with these lists.

### Changed
- **False Axon and Flock reports.** A brand name now has to stand as a whole word. Before, "Jaxon's iPhone" or "Saxon" was reported as Axon with high confidence, and "Flockhart" as Flock. The same fix covers every name in the lists (Tile in "Textile", Nest in "Honest", Ring- in "Spring-" and so on).
- **Axon is judged by what it really sends**: its own address block, its service with data, its company number with an Axon serial number, or the `BWCDEVICE` text in either byte order. The bare company number is now only a hint. A Wistron Neweb address block that many other makers share was removed, and `E4:05:40`, which is not in the IEEE registry, went from medium to low. A published Axon imitator is shown as AXON-FAKE.
- **Flock cameras and ordinary laptops**: Flock uses radio modules that are also in laptops. Such a module looking for any network is now medium instead of high. It is high only with Flock's own address block or the published Flock probe signature, which is now checked.
- **Confidence no longer leaks between types.** A strong sign of one type used to lend its confidence to a weaker sign of another type on the same device. The strongest sign now decides both, and a device already in the list changes type when a stronger sign arrives.
- **Bluetooth Remote ID and tags sent as service data are now recognised.** The check only looked at the list of services, so a drone that sends Remote ID over Bluetooth the usual way, and some Tile and SmartTag trackers, were missed.
- A phone asking for a camera's or drone's network is no longer shown as that camera or drone with high confidence. A Bluetooth serial module (service `0xFFE0`) is no longer called a DJI drone.
- The access point scan that takes over when listening stalls now uses the same rules as normal listening, your own rules included.
- 129 doubled rows were removed from the address lists, plus three blocks that belong to others (Sony/Liteon, Wistron Neweb, NEC) and one that is not a real address. No camera maker was dropped.

### Fixed
- The drone card on the Track screen ran out of its box on narrow screens, and was partly hidden behind the buttons or the graph in landscape. (2026-12-26)
- Phone page (Share): Save on the Signatures page did nothing, and the Update page showed the form again after a firmware upload. The form pages answered every request type, so the Save (POST) was answered by the form itself. The form pages now answer only GET.
- Bluetooth failed to start ("bluetooth failed to start" on the boot screen, no Bluetooth tags): the sketch asked for a memory-release header under a name that the current board package (3.3.5 to 3.3.8) no longer uses, so the Bluetooth library was not marked as in use and the board package gave its Bluetooth memory back at start-up. Both header names are now tried. Images built on 2026-11-28 had this fault; rebuild or use the 2026-11-29 images. Found from a serial log on the board.
- Bluetooth reports each device once per scan cycle and the scan restarts every 2 s (0.5 s while tracking), which follows the fix found by Alfa ([@AlfaBeta2000](https://github.com/AlfaBeta2000), [#4](https://github.com/SKIrf26/HUNTR-SEEKR/issues/4)) for spontaneous restarts.
- Radios (Wi-Fi / Bluetooth) not coming back after using the phone page (Share): the page handlers were added again on every Share, Bluetooth could be switched off for good if it was started while the hotspot held memory, and a failed restart of the radios was never retried. Handlers are now added once, Bluetooth is retried after a low-memory skip, a failed Wi-Fi start is retried automatically, and the serial log prints free memory when Share starts, stops and when the radios are back.
- SETUP > Self-test > Radios row: says "paused while sharing" (green) during Share, "starting again..." or "Wi-Fi driver would not start" (red) when something is really wrong, and "(BLE off)" when only Wi-Fi is scanning.

## [Port Test 5]

### Changed
- Boot logo / boot sound upload: if the SD card refuses a file the card is mounted again and the write retried; the phone page now says which storage was used and whether the card passed a write test. Uploads no longer ask a big SD card for its free space (slow).
- SETUP > Self-test > SD card row shows the card type, size and whether it can be written (red if not).
- Track screens: the gauge or scope, the digits and the text now grow to the size of the 320 x 480 / 480 x 320 panel, and a signal history graph fills the space that used to be empty (portrait and landscape).
- SETUP > Self-test: the Motion row says "no sensor on this board" (green).

## [Port Test 2]

### Changed
- Faster screen: strips of the picture that did not change are no longer sent to the display; the page-slide animation is off on this board (the new page appears at once).
- More free memory: the second strip buffer is only made when the screen is turned; custom rules are kept in PSRAM.
- SETUP > Self-test has a new **SD card** row (card found or not, type, size, whether logs go there). The Memory row shows the lowest free memory seen and the PSRAM left; the Speed row shows the share of strips skipped.

## [Port Test 1]

First build for the **Waveshare ESP32-Touch-LCD-3.5**. Not yet tried on the real board.

### Included
- The current HUNTR/SEEKR scanner: Wi-Fi (2.4 GHz), Bluetooth LE and Drone Remote ID detection, eight groups, rogue Wi-Fi alerts, Bluetooth spam detection, gunshot-sensor, body-camera and Flipper Zero detection, custom rules, session report, logs, phone page.
- Board support: ST7796S display with PWM backlight, FT6336 touch (polled), TCA9554 I/O expander (display and touch resets, speaker amplifier), AXP2101 power chip, PCF85063 clock, ES8311 audio codec, TF card (used first for logs when present).
- Bluetooth scanning through a queue: the Bluetooth task only copies each advert and the main loop decodes it. Each device is reported once per scan cycle and the scan restarts every 2 s (every 0.5 s while tracking a Bluetooth device) so signal strength stays live.
- The Report and Hidden-list screens scroll with a finger, with a scroll bar.
- Large tables are kept in the board's PSRAM when it is enabled.

### Not on this board
- Zigbee/Thread (the chip has no 802.15.4 radio) and 5 GHz Wi-Fi.
- AIM direction finding (no motion sensor).
