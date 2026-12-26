# HUNTR/SEEKR for the ESP32-2432S028 (CYD 2.8) - Public Beta 1

First public release for the **ESP32-2432S028 (CYD 2.8)**.

**HUNTR/SEEKR** turns the board into a pocket scanner. It listens for the Wi-Fi, Bluetooth and Drone Remote ID signals that cameras, trackers, smart glasses, drones and similar devices give off, matches them against built-in lists, and lets you follow a signal toward its source.

## Highlights
- Passive scanning of Wi-Fi, Bluetooth LE, and Drone Remote ID
- Wi-Fi and Bluetooth groups can be switched on and off in any order and keep working together
- Grouped results (ALPR, AXON, CAMS, GLASS, DRONE, BT, TAGS, WIFI) with signal strength
- Track screen with a live dBm display and audible feedback
- Rogue Wi-Fi alerts (de-authentication floods, open twins, name-hungry transmitters) and Bluetooth spam detection
- Wide maker lists including many camera, doorbell and tracker makers, gunshot sensors (Flock Raven, ShotSpotter), police body cameras beyond Axon and Flipper Zero detection, and your own rules (up to 64), plus a signature update file
- Tracker "following" alert, possible card-skimmer tags, session report, logs (a GPS module adds your position to the log), ignore list
- Phone page over the board's own Wi-Fi (live view, clock sync)
- **SETUP > Screen colors** corrects a board whose display shows swapped or inverted colours (Normal, Swap R/B, Invert, Swap + invert)
- Illustrated user guide included (PDF, normal and booklet), plain-text help and the full source code

## Detection check and device database (26 Dec 2026)
Compiled for every board and checked on a computer against 91 sample signals. **Not yet run on a real board.** The earlier build of 26 Dec was run on this board; the check of the lists came after it.

- **False Axon and Flock reports.** A brand name now has to stand as a whole word. Before, "Jaxon's iPhone" or "Saxon" was reported as Axon with high confidence, and "Flockhart" as Flock. The same fix covers every name in the lists (Tile in "Textile", Nest in "Honest", Ring- in "Spring-" and so on).
- **Axon is judged by what it really sends**: its own address block, its service with data, its company number with an Axon serial number, or the `BWCDEVICE` text in either byte order. The bare company number is now only a hint. A Wistron Neweb address block that many other makers share was removed, and `E4:05:40`, which is not in the IEEE registry, went from medium to low. A published Axon imitator is shown as AXON-FAKE.
- **Flock cameras and ordinary laptops**: Flock uses radio modules that are also in laptops. Such a module looking for any network is now medium instead of high. It is high only with Flock's own address block or the published Flock probe signature, which is now checked.
- **Confidence no longer leaks between types.** A strong sign of one type used to lend its confidence to a weaker sign of another type on the same device. The strongest sign now decides both, and a device already in the list changes type when a stronger sign arrives.
- **Bluetooth Remote ID and tags sent as service data are now recognised.** The check only looked at the list of services, so a drone that sends Remote ID over Bluetooth the usual way, and some Tile and SmartTag trackers, were missed.
- A phone asking for a camera's or drone's network is no longer shown as that camera or drone with high confidence. A Bluetooth serial module (service `0xFFE0`) is no longer called a DJI drone.
- The access point scan that takes over when listening stalls now uses the same rules as normal listening, your own rules included.
- 129 doubled rows were removed from the address lists, plus three blocks that belong to others (Sony/Liteon, Wistron Neweb, NEC) and one that is not a real address. No camera maker was dropped.
- This board did not recognise Chipolo tags by their second service number. It does now.

Every signature, number and rule is listed in the [device database](https://github.com/SKIrf26/HUNTR-SEEKR/blob/main/docs/device-database/README.md).

## Feature update (26 Dec 2026)
Run on this board by the project on 26 Dec 2026: it flashes, starts, finds devices and runs without trouble. Not every new screen has been tried one by one. How to use the new screens: `help/5_TOOLS.txt`.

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

Not on this board: AIM (no motion sensor); a drone's operator ID, and room for more than 64 custom rules (this chip has the least memory).

The PDF user guide was made before this update and does not describe the new screens.

## List sync (18 Dec 2026)
All eight boards now carry identical detection tables, and the Bluetooth company list has the 54 newest Bluetooth SIG numbers (4,076 names in all). No detection results change. See `CHANGELOG.md` and the one-page `HUNTR-SEEKR_List_Sync_2026-12-18.pdf` in `docs/`. Compiled and linked; not yet run on a real board with these lists.

## Detection list update (15 Dec 2026)
The lists in this build were refreshed again: 64 more camera, drone, fleet-router and radar address blocks (GoPro, Insta360, Verkada, Cambium, Mimosa, Inseego, Imilab, Lantronix, Selex, Bosch, Genetec, FLIR, Autel and others), Adaptive Recognition plate readers, Snap glasses, Shield AI drones, the PLAUD recorder pendant, camera Bluetooth service IDs (Verkada, GoPro, Insta360) and the WardriveESP tool names. Teal Drones and Redflex are now medium confidence. See `CHANGELOG.md` and the one-page `HUNTR-SEEKR_Detection_Update_2026-12-15.pdf` in `docs/`. Compiled and linked; not yet run on a real board with these lists.

## Detection list update (28 Nov 2026)
The lists in this build were refreshed: dashcam and fleet-camera makers (BlackVue, 70mai, Thinkware, Lytx, Samsara) and their set-up network names, common hidden Wi-Fi camera set-up names, Rokid glasses, the PLAUD NotePin AI recorder pendant, more plate-reader and speed-camera makers, and tool names such as Pwnagotchi and Pineapple. Entries found to belong to someone else (Apple, Hewlett Packard Enterprise, Espressif, Samsung, Intel) were removed. See `CHANGELOG.md` and the one-page `HUNTR-SEEKR_Detection_Update_2026-11-28.pdf` in `docs/`. Compiled and linked; not yet run on a real board with these lists.

## Install
Download `HUNTR-SEEKR_CYD_2432S028_Public_Beta_1.bin` below and write it at `0x0`:

```
esptool --chip esp32 --port YOUR_PORT --baud 460800 write-flash 0x0 HUNTR-SEEKR_CYD_2432S028_Public_Beta_1.bin
```

This resets saved settings (you will calibrate the touch screen again); logs on the microSD card stay.
Updates are done the same way, over USB.

## Files
| File | Purpose |
|---|---|
| `HUNTR-SEEKR_CYD_2432S028_Public_Beta_1.bin` | Complete image, write at `0x0` |
| `SHA256SUMS.txt` | Checksums |
| `HUNTR-SEEKR_CYD_2432S028_Public_Beta_1_User_Guide.pdf` (+ two booklet versions) | User guide |

## Please know
This is a **beta**. Signal strength is only a rough guide to distance, and the board cannot tell which direction a signal comes from. This release has been run on the real board by the project and works, including Wi-Fi scanning and Bluetooth. A Bluetooth start-up fault found on an earlier build is fixed. Not every feature has been tried one by one on the board yet, so some may have had less testing on hardware. Please report what you see, good or bad, with the Bug report form. Detection lists are not exhaustive and **results are hints, not proof**.

Use it responsibly and within your local laws. See the README.

Please report problems with the **Bug report** form on the Issues tab, with the Serial Monitor output if you can.

## Thanks
Thanks to Alfa ([@AlfaBeta2000](https://github.com/AlfaBeta2000)), who reported the Watch's slowdowns and spontaneous reboots ([#4](https://github.com/SKIrf26/HUNTR-SEEKR/issues/4)), traced them in the serial monitor to Bluetooth duplicate reports and found the fix that is now in every board's firmware. See [CONTRIBUTORS.md](CONTRIBUTORS.md).
