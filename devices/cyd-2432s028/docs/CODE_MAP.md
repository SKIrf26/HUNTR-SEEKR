# Code map

`src/HUNTR-SEEKR_CYD_2432S028/HUNTR-SEEKR_CYD_2432S028.ino` is a single Arduino sketch of about 15,480 lines. The Arduino IDE builds every `.ino` in a folder as one unit and generates function prototypes for it, so the types come first and the sketch stays in one file.

Beside it are `Fonts_Standard.h` and `Fonts_Terminal.h`: generated glyph data (see [../THIRD_PARTY_NOTICES.md](../THIRD_PARTY_NOTICES.md)), not meant to be edited by hand.

The sections below are the `// ----` headings in the sketch, in file order.

| Line | Section |
|---:|---|
| 81 | Terminal theme: palette, fonts, helpers |
| 176 | What the shared interface code needs to know about this board |
| 217 | Types (must precede every function: Arduino IDE auto-prototypes) |
| 364 | Forward declarations |
| 467 | Panel (TFT_eSPI) + touch (XPT2046), behind the same calls the other boards use |
| 621 | Strip renderer state |
| 720 | Palette |
| 803 | Primitives (integer only) |
| 818 | Terminal theme: panel shape and the CRT pass |
| 1193 | Text (anti-aliased) |
| 1747 | Signatures from the LE signature files: longer prefixes, anchored patterns, Bluetooth service UUIDs |
| 1909 | Helpers |
| 2250 | Log queue (filled from radio callbacks, drained in loop) |
| 2262 | Bluetooth skimmer watch (gas pumps and ATMs): a Bluetooth module still wearing its factory name |
| 2298 | Backlight (PWM, gamma 2) + display sleep |
| 2299 | GPS + log writer (loop context only) |
| 2299 | Bluetooth / Wi-Fi device recognition |
| 2299 | 802.15.4 (Zigbee + Thread) receive path |
| 8290 | Share portal state |
| 8295 | Share portal (WPA2) |
| 8457 | Storage / sessions |
| 8535 | Preferences |
| 8547 | I2C helpers |
| 8651 | SD card (shared SPI bus), internal flash as the fallback |
| 8680 | Touch controller (CST816T: 6 bytes from register 0x01) |
| 8762 | Power: no gauge and usually no battery on this board |
| 8774 | Sound (optional buzzer on PIN_BUZZER; silent when PIN_BUZZER < 0) |
| 8895 | Ignore list (survives reboots: /ignore2.bin; the old MAC-only /ignore.bin is migrated) |
| 9012 | Session statistics + 60-minute timeline |
| 9085 | Real-time clock (PCF85063 @0x51) |
| 9204 | Custom signatures (/sigs.txt: one rule per line) |
| 9354 | Drone Remote ID decoding (ASTM F3411 / OpenDroneID) |
| 9378 | What the alert is about (captured under the mux by upsert) |
| 9422 | A different tune for each group (3 notes: tone, tone/gap, tone) |
| 9452 | Tracker "following you": seen continuously for followMin minutes |
| 9479 | Scenes (one tap arms a useful set of groups) |
| 9495 | Label shown in lists: a type tag (WEARABLE, LIGHT, IBEACON...) for generic BT / Wi-Fi finds, else the family |
| 9501 | 4-bar signal strength icon (logical px), rssi in dBm; -127 = nothing heard |
| 9512 | Share-portal extras (open http://192.168.4.1 on the phone that joined the hotspot) |
| 9526 | Findings record (what was found this session, saved on demand) |
| 10014 | Boot sound (WATCH): your own short sound on the boot screen |
| 10052 | Boot logo (all boards): your own picture on the boot screen |
| 10579 | UI |
| 10716 | Pill (status; tap = pause / resume) + battery |
| 10845 | Bottom bars |
| 10935 | Tiles (ARM page) |
| 11039 | Find list (FINDS page + pushed filtered list) |
| 11301 | Pushed, filtered list (long-press a tile) |
| 11302 | Hunt |
| 11312 | Terminal theme: the motion-tracker view of Track |
| 11544 | HUD theme: the blue HUD tracker of the Track screen |
| 12027 | Shared bits for text pages |
| 12087 | LOG page |
| 12088 | Groups panel: each group, live status, and what it searches for |
| 12338 | SETUP page |
| 12534 | Help |
| 12592 | Storage (internal flash) |
| 12723 | Share portal |
| 12746 | Boot: radar ping + wordmark |
| 12748 | Terminal theme: boot screen (a terminal start-up with the scope) |
| 12753 | Features that need screen / UI state |
| 12863 | Find / tracker banner (slides in under the header, tap = track it) |
| 12901 | Alerts (find + tracker + battery) |
| 12971 | Scenes (one tap arms a useful set of groups) |
| 12989 | Discreet mode + power saver (display timers, brightness, BLE duty) |
| 13052 | Motion sensor (QMI8658 @0x6B): raise-to-wake and shake-to-pause |
| 13094 | Sensor mounting: which sensor axes are 'up the screen', 'right' and 'out of the screen' |
| 13131 | One call from the main loop |
| 13231 | Banner, session report, self-test drawing |
| 13342 | Session report: totals, per-group bars, last-60-minutes chart |
| 13443 | Self-test: every subsystem at a glance, live |
| 13566 | Auto-rotate calibration wizard |
| 13615 | Touch calibration (4 corner points: 3 define the map, the 4th checks it) |
| 13914 | Render driver (strip by strip) |
| 14535 | Actions |
| 14965 | Touch state machine |
| 15314 | Setup / loop |
