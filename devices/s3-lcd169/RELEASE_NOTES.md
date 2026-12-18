# HUNTR/SEEKR for the Waveshare ESP32-S3-Touch-LCD-1.69 - Public Beta 1

First public release for the **Waveshare ESP32-S3-Touch-LCD-1.69**.

**HUNTR/SEEKR** turns the board into a pocket scanner. It listens for the Wi-Fi, Bluetooth and Drone Remote ID signals that cameras, trackers, smart glasses, drones and similar devices give off, matches them against built-in lists, and lets you follow a signal toward its source.

## Highlights
- Passive scanning of Wi-Fi, Bluetooth LE, and Drone Remote ID
- Wi-Fi and Bluetooth groups can be switched on and off in any order and keep working together
- Grouped results (ALPR, AXON, CAMS, GLASS, DRONE, BT, TAGS, WIFI) with signal strength
- Track screen with a live dBm display and audible feedback
- **AIM** direction finder: gyro check, 5-point calibration, direction arrow with an uncertainty arc
- Rogue Wi-Fi alerts (de-authentication floods, open twins, name-hungry transmitters) and Bluetooth spam detection
- Wide maker lists including many camera, doorbell and tracker makers, gunshot sensors (Flock Raven, ShotSpotter), police body cameras beyond Axon and Flipper Zero detection, and your own rules (up to 128), plus a signature update file
- Tracker "following" alert, possible card-skimmer tags, session report, logs (a GPS module adds your position to the log), ignore list
- Phone page over the board's own Wi-Fi (live view, clock sync, firmware update)
- Illustrated user guide included (PDF, normal and booklet), plain-text help and the full source code

## List sync (18 Dec 2026)
All eight boards now carry identical detection tables, and the Bluetooth company list has the 54 newest Bluetooth SIG numbers (4,076 names in all). No detection results change. See `CHANGELOG.md` and the one-page `HUNTR-SEEKR_List_Sync_2026-12-18.pdf` in `docs/`. Compiled and linked; not yet run on a real board with these lists.

## Detection list update (15 Dec 2026)
The lists in this build were refreshed again: 64 more camera, drone, fleet-router and radar address blocks (GoPro, Insta360, Verkada, Cambium, Mimosa, Inseego, Imilab, Lantronix, Selex, Bosch, Genetec, FLIR, Autel and others), Adaptive Recognition plate readers, Snap glasses, Shield AI drones, the PLAUD recorder pendant, camera Bluetooth service IDs (Verkada, GoPro, Insta360) and the WardriveESP tool names. Teal Drones and Redflex are now medium confidence. See `CHANGELOG.md` and the one-page `HUNTR-SEEKR_Detection_Update_2026-12-15.pdf` in `docs/`. Compiled and linked; not yet run on a real board with these lists.

## Detection list update (28 Nov 2026)
The lists in this build were refreshed: dashcam and fleet-camera makers (BlackVue, 70mai, Thinkware, Lytx, Samsara) and their set-up network names, common hidden Wi-Fi camera set-up names, Rokid glasses, the PLAUD NotePin AI recorder pendant, more plate-reader and speed-camera makers, and tool names such as Pwnagotchi and Pineapple. Entries found to belong to someone else (Apple, Hewlett Packard Enterprise, Espressif, Samsung, Intel) were removed. See `CHANGELOG.md` and the one-page `HUNTR-SEEKR_Detection_Update_2026-11-28.pdf` in `docs/`. Compiled and linked; not yet run on a real board with these lists.

## Install
Download `HUNTR-SEEKR_S3_LCD169_Public_Beta_1.bin` below and write it at `0x0`:

```
esptool --chip esp32s3 --port YOUR_PORT --baud 460800 write-flash 0x0 HUNTR-SEEKR_S3_LCD169_Public_Beta_1.bin
```

This resets saved settings; saved logs stay.
Already running a beta? Use `HUNTR-SEEKR_S3_LCD169_Public_Beta_1_app-only.bin` on the board's phone update page.

## Files
| File | Purpose |
|---|---|
| `HUNTR-SEEKR_S3_LCD169_Public_Beta_1.bin` | Complete image, write at `0x0` |
| `HUNTR-SEEKR_S3_LCD169_Public_Beta_1_app-only.bin` | Application only, for phone/OTA update |
| `SHA256SUMS.txt` | Checksums |
| `HUNTR-SEEKR_S3_LCD169_Public_Beta_1_User_Guide.pdf` (+ two booklet versions) | User guide |

## Please know
This is a **beta**. AIM is the newest and least proven feature (an estimate, never better than +/-15 degrees). This release has been run on a real Waveshare ESP32-S3-Touch-LCD-1.69 by the project and works, including Wi-Fi scanning and Bluetooth. Not every feature has been tried one by one on the board yet, so some may have had less testing on hardware. Please report what you see, good or bad, with the Bug report form. Detection lists are not exhaustive and **results are hints, not proof**.

Use it responsibly and within your local laws. See the README.

Please report problems with the **Bug report** form on the Issues tab, with the Serial Monitor output if you can.

## Thanks
Thanks to Alfa ([@AlfaBeta2000](https://github.com/AlfaBeta2000)), who reported the Watch's slowdowns and spontaneous reboots ([#4](https://github.com/SKIrf26/HUNTR-SEEKR/issues/4)), traced them in the serial monitor to Bluetooth duplicate reports and found the fix that is now in every board's firmware. See [CONTRIBUTORS.md](CONTRIBUTORS.md).
