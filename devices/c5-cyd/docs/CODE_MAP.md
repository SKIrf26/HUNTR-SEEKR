# Code map

`src/HUNTR-SEEKR_C5_CYD/HUNTR-SEEKR_C5_CYD.ino` is a single Arduino sketch of about 16,350 lines. The Arduino IDE builds every `.ino` in a folder as one unit and generates function prototypes for it, so the types come first and the sketch stays in one file.

Beside it are `Fonts_Standard.h` and `Fonts_Terminal.h`: generated glyph data (see [../THIRD_PARTY_NOTICES.md](../THIRD_PARTY_NOTICES.md)), not meant to be edited by hand.

The sections below are the `// ----` headings in the sketch, in file order.

| Line | Section |
|---:|---|
| 78 | Terminal theme: palette, fonts, helpers |
| 111 | Pins (NM-CYD-C5) |
| 166 | What the shared interface code needs to know about this board |
| 207 | Types (must precede every function: Arduino IDE auto-prototypes) |
| 341 | Forward declarations |
| 399 | Panel (TFT_eSPI) + touch (XPT2046), behind the same calls the other boards use |
| 451 | Strip renderer state |
| 550 | Palette |
| 633 | Primitives (integer only) |
| 807 | Terminal theme: panel shape and the CRT pass |
| 1023 | Text (anti-aliased) |
| 1733 | Signatures from the LE signature files: longer prefixes, anchored patterns, Bluetooth service UUIDs |
| 1920 | Helpers |
| 2266 | Log queue (filled from radio callbacks, drained in loop) |
| 2278 | Bluetooth skimmer watch (gas pumps and ATMs): a Bluetooth module still wearing its factory name |
| 2473 | Backlight (PWM, gamma 2) + display sleep |
| 2490 | GPS + log writer (loop context only) |
| 2613 | Bluetooth / Wi-Fi device recognition |
| 7299 | Rogue Wi-Fi checks (only the sniffer touches these tables) |
| 7965 | 802.15.4 (Zigbee + Thread) receive path |
| 8186 | Radio control |
| 8883 | Share portal state |
| 8918 | Share portal (WPA2) |
| 9091 | Storage / sessions |
| 9169 | Preferences |
| 9266 | I2C helpers |
| 9291 | SD card (shared SPI bus), internal flash as the fallback |
| 9320 | Touch controller (CST816T: 6 bytes from register 0x01) |
| 9403 | Power: no gauge and usually no battery on this board |
| 9415 | Sound (optional buzzer on PIN_BUZZER; silent when PIN_BUZZER < 0) |
| 9536 | Ignore list (survives reboots: /ignore2.bin; the old MAC-only /ignore.bin is migrated) |
| 9653 | Session statistics + 60-minute timeline |
| 9726 | Real-time clock (PCF85063 @0x51) |
| 9845 | Custom signatures (/sigs.txt: one rule per line) |
| 10033 | Drone Remote ID decoding (ASTM F3411 / OpenDroneID) |
| 10091 | What the alert is about (captured under the mux by upsert) |
| 10101 | A different tune for each group (3 notes: tone, tone/gap, tone) |
| 10131 | Tracker "following you": seen continuously for followMin minutes |
| 10158 | Scenes (one tap arms a useful set of groups) |
| 10174 | Label shown in lists: a type tag (WEARABLE, LIGHT, IBEACON...) for generic BT / Wi-Fi finds, else the family |
| 10180 | 4-bar signal strength icon (logical px), rssi in dBm; -127 = nothing heard |
| 10191 | Share-portal extras (open http://192.168.4.1 on the phone that joined the hotspot) |
| 10448 | Findings record (what was found this session, saved on demand) |
| 10804 | Boot sound (WATCH): your own short sound on the boot screen |
| 11037 | Boot logo (all boards): your own picture on the boot screen |
| 11381 | UI |
| 11523 | Pill (status; tap = pause / resume) + battery |
| 11650 | Bottom bars |
| 11740 | Tiles (ARM page) |
| 11844 | Find list (FINDS page + pushed filtered list) |
| 12106 | Pushed, filtered list (long-press a tile) |
| 12114 | Hunt |
| 12117 | Terminal theme: the motion-tracker view of Track |
| 12349 | HUD theme: the blue HUD tracker of the Track screen |
| 12832 | Shared bits for text pages |
| 12892 | LOG page |
| 12893 | Groups panel: each group, live status, and what it searches for |
| 13143 | SETUP page |
| 13342 | Help |
| 13400 | Storage (internal flash) |
| 13531 | Share portal |
| 13554 | Boot: radar ping + wordmark |
| 13556 | Terminal theme: boot screen (a terminal start-up with the scope) |
| 13606 | Features that need screen / UI state |
| 13671 | Find / tracker banner (slides in under the header, tap = track it) |
| 13709 | Alerts (find + tracker + battery) |
| 13779 | Scenes (one tap arms a useful set of groups) |
| 13797 | Discreet mode + power saver (display timers, brightness, BLE duty) |
| 13857 | Motion sensor (QMI8658 @0x6B): raise-to-wake and shake-to-pause |
| 13899 | Sensor mounting: which sensor axes are 'up the screen', 'right' and 'out of the screen' |
| 13901 | One call from the main loop |
| 13949 | Banner, session report, self-test drawing |
| 14147 | Session report: totals, per-group bars, last-60-minutes chart |
| 14210 | Self-test: every subsystem at a glance, live |
| 14401 | Auto-rotate calibration wizard |
| 14450 | Touch calibration (4 corner points: 3 define the map, the 4th checks it) |
| 14749 | Render driver (strip by strip) |
| 14764 | Actions |
| 15857 | Touch state machine |
| 16206 | Setup / loop |
