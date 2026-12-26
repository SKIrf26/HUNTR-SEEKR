# HUNTR/SEEKR for the Waveshare ESP32-Touch-LCD-3.5 - Port Test 6

First build for the **Waveshare ESP32-Touch-LCD-3.5** (320 x 480 rounded-corner touch screen). It is the current HUNTR/SEEKR firmware adapted to this board.

> **Test release.** The port has been run on the real board for months and is still being tuned. The detection-list update of 28 Nov 2026 has been running on the board since it was built, with no problems so far.

## Highlights
- Passive scanning of Wi-Fi, Bluetooth LE, and Drone Remote ID
- Eight groups (ALPR, AXON, CAMS, GLASS, DRONE, BT, TAGS, WIFI) with signal strength
- Track screen with a live dBm display and audible feedback
- Rogue Wi-Fi alerts and Bluetooth spam detection
- Wide maker lists including camera, doorbell and tracker makers, gunshot sensors, police body cameras beyond Axon and Flipper Zero detection, and your own rules
- Tracker "following" alert, possible card-skimmer tags, session report, logs on a TF card, ignore list
- Phone page over the board's own Wi-Fi (live view, clock sync, boot sound)

## Feature update (26 Dec 2026)
Compiled for this board, and the screens were run in a computer simulation (every new screen, plus random taps and random radio data). **Not yet run on a real board.** How to use the new screens: `help/5_TOOLS.txt`.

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

Not on this board: GPS (no free pins for a module); AIM (no motion sensor).

The PDF user guide was made before this update and does not describe the new screens.

## List sync (18 Dec 2026)
All eight boards now carry identical detection tables, and the Bluetooth company list has the 54 newest Bluetooth SIG numbers (4,076 names in all). No detection results change. See `CHANGELOG.md` and the one-page `HUNTR-SEEKR_List_Sync_2026-12-18.pdf` in `docs/`. Compiled and linked; not yet run on a real board with these lists.

## Detection list update (15 Dec 2026)
The lists in this build were refreshed again: 64 more camera, drone, fleet-router and radar address blocks (GoPro, Insta360, Verkada, Cambium, Mimosa, Inseego, Imilab, Lantronix, Selex, Bosch, Genetec, FLIR, Autel and others), Adaptive Recognition plate readers, Snap glasses, Shield AI drones, the PLAUD recorder pendant, camera Bluetooth service IDs (Verkada, GoPro, Insta360) and the WardriveESP tool names. Teal Drones and Redflex are now medium confidence. See `CHANGELOG.md` and the one-page `HUNTR-SEEKR_Detection_Update_2026-12-15.pdf` in `docs/`. Compiled and linked; not yet run on a real board with these lists.

## Detection list update (28 Nov 2026)
The lists in this build were refreshed: dashcam and fleet-camera makers (BlackVue, 70mai, Thinkware, Lytx, Samsara) and their set-up network names, common hidden Wi-Fi camera set-up names, Rokid glasses, the PLAUD NotePin AI recorder pendant, more plate-reader and speed-camera makers, and tool names such as Pwnagotchi and Pineapple. Entries found to belong to someone else (Apple, Hewlett Packard Enterprise, Espressif, Samsung, Intel) were removed. See `CHANGELOG.md` and the one-page `HUNTR-SEEKR_Detection_Update_2026-11-28.pdf` in `docs/`. Running on the board since it was built, no problems so far (a short time, so the new entries are not yet proven).

## Install
Download a `.bin` below and write it at `0x0`:

```
esptool --chip esp32 --port YOUR_PORT --baud 460800 write-flash 0x0 HUNTR-SEEKR_ESP32_LCD35_Port_Test_6.bin
```

This resets saved settings; logs on a TF card stay.

## Files
| File | Purpose |
|---|---|
| `HUNTR-SEEKR_ESP32_LCD35_Port_Test_6.bin` | 4 MB layout image, write at `0x0` (works with the web flasher) |
| `HUNTR-SEEKR_ESP32_LCD35_Port_Test_6_16MB.bin` | 16 MB layout image, write at `0x0` (esptool / Arduino IDE; phone updates) |
| `SHA256SUMS.txt` | Checksums |

## New in Test 4
- The Track screens use the whole 320 x 480 / 480 x 320 panel: bigger gauge or scope, bigger digits and a signal history graph where there used to be empty space.

## Please know
This is a **test port**. Things to watch for: whether a tap lands where the finger is (touch direction), the screen corners, colours, sound, and the TF card. Signal strength is only a rough guide to distance. Detection lists are not exhaustive and **results are hints, not proof**.

Use it responsibly and within your local laws. See the README.

Please report problems with the **Bug report** form on the Issues tab, with the Serial Monitor output if you can.

## Thanks
Thanks to Alfa ([@AlfaBeta2000](https://github.com/AlfaBeta2000)), who reported the Watch's slowdowns and spontaneous reboots ([#4](https://github.com/SKIrf26/HUNTR-SEEKR/issues/4)), traced them in the serial monitor to Bluetooth duplicate reports and found the fix that is now in every board's firmware. See [CONTRIBUTORS.md](CONTRIBUTORS.md).
