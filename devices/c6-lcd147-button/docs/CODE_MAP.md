# Code map

`src/HUNTR-SEEKR_C6_LCD147_BUTTON/HUNTR-SEEKR_C6_LCD147_BUTTON.ino` is a single Arduino sketch of about 18,830 lines. The Arduino IDE builds every `.ino` in a folder as one unit and generates function prototypes for it, so the types come first and the sketch stays in one file.

Beside it are `Fonts_Standard.h` and `Fonts_Terminal.h`: generated glyph data (see [../THIRD_PARTY_NOTICES.md](../THIRD_PARTY_NOTICES.md)), not meant to be edited by hand.

The sections below are the `// ----` headings in the sketch, in file order. The one-button interface (the button reader, the status LED, the hint strip and the Home, Scene, Groups and More screens) is the section **One-button interface (this board has no touch panel)**, just before *Setup / loop*.

| Line | Section |
|---:|---|
| 79 | Terminal theme: palette, fonts, helpers |
| 94 | Pins (Waveshare ESP32-C6-LCD-1.47: interface table on the product page + the pin-out picture) |
| 151 | What the shared interface code needs to know about this board |
| 218 | Types (must precede every function: Arduino IDE auto-prototypes) |
| 352 | Forward declarations |
| 410 | Panel (ST7789, 172x320, IPS) |
| 413 | Strip renderer state |
| 515 | Palette |
| 599 | Primitives (integer only) |
| 774 | Terminal theme: panel shape and the CRT pass |
| 992 | Text (anti-aliased) |
| 1575 | Signatures from the LE signature files: longer prefixes, anchored patterns, Bluetooth service UUIDs |
| 1755 | Helpers |
| 2103 | Log queue (filled from radio callbacks, drained in loop) |
| 2116 | Bluetooth skimmer watch (gas pumps and ATMs): a Bluetooth module still wearing its factory name |
| 2307 | Backlight (PWM, gamma 2) + display sleep |
| 2328 | GPS + log writer (loop context only) |
| 2451 | Detection callbacks |
| 2454 | Bluetooth / Wi-Fi device recognition |
| 7037 | Rogue Wi-Fi checks (only the sniffer touches these tables) |
| 7184 | Sweep tools (walkthrough marks, baseline-then-sweep) and hunt upgrades |
| 7232 | 802.15.4 (Zigbee + Thread) receive path |
| 8074 | Radio control |
| 8492 | Share portal state |
| 8497 | Share portal (WPA2) |
| 8660 | Storage / sessions |
| 8737 | Preferences |
| 8836 | I2C helpers |
| 8862 | Touch: this board has none. These stand-ins keep the shared code compiling; the button layer does the input. |
| 8883 | Battery: none (the board runs from USB or the 5V pad through a plain regulator) |
| 8898 | Sound (optional buzzer on PIN_BUZZER; silent when PIN_BUZZER < 0) |
| 8925 | Core logic (no screen state in here) |
| 9024 | Ignore list (survives reboots: /ignore2.bin; the old MAC-only /ignore.bin is migrated) |
| 9142 | Session statistics + 60-minute timeline |
| 9216 | Real-time clock (PCF85063 @0x51) |
| 9336 | Custom signatures (/sigs.txt: one rule per line) |
| 9500 | Drone Remote ID decoding (ASTM F3411 / OpenDroneID) |
| 9539 | What the alert is about (captured under the mux by upsert) |
| 9570 | A different tune for each group (3 notes: tone, tone/gap, tone) |
| 9601 | Tracker "following you": seen continuously for followMin minutes |
| 9629 | Scenes (one tap arms a useful set of groups) |
| 9646 | Label shown in lists: a type tag (WEARABLE, LIGHT, IBEACON...) for generic BT / Wi-Fi finds, else the family |
| 9653 | 4-bar signal strength icon (logical px), rssi in dBm; -127 = nothing heard |
| 9665 | Share-portal extras (open http://192.168.4.1 on the phone that joined the hotspot) |
| 9923 | Findings record (what was found this session, saved on demand) |
| 10179 | Boot sound (WATCH): your own short sound on the boot screen |
| 10414 | Boot logo (all boards): your own picture on the boot screen |
| 10760 | UI |
| 10912 | Pill (status; tap = pause / resume) + battery |
| 11025 | Bottom bars |
| 11157 | Tiles (ARM page) |
| 11263 | Find list (FINDS page + pushed filtered list) |
| 11529 | Pushed, filtered list (long-press a tile) |
| 11537 | Hunt |
| 11540 | Terminal theme: the motion-tracker view of Track |
| 11741 | HUD theme: the blue HUD tracker of the Track screen |
| 12131 | Shared bits for text pages |
| 12301 | LOG page |
| 12302 | Groups panel: each group, live status, and what it searches for |
| 12553 | SETUP page |
| 12765 | Help |
| 12824 | Storage (internal flash) |
| 12956 | Share portal |
| 12979 | Boot: radar ping + wordmark |
| 12981 | Terminal theme: boot screen (a terminal start-up with the scope) |
| 13091 | Features that need screen / UI state |
| 13099 | Find / tracker banner (slides in under the header, tap = track it) |
| 13138 | Alerts (find + tracker + battery) |
| 13209 | Scenes (one tap arms a useful set of groups) |
| 13228 | Discreet mode + power saver (display timers, brightness, BLE duty) |
| 13292 | Motion sensor (QMI8658 @0x6B): raise-to-wake and shake-to-pause |
| 13295 | Motion sensor: start-up retries, a plain-words reason when it is missing, and a retry later |
| 13383 | Sensor mounting: which sensor axes are 'up the screen', 'right' and 'out of the screen' |
| 13419 | DIRECTION SWEEP (experimental) |
| 15115 | One call from the main loop |
| 15130 | Banner, session report, self-test drawing |
| 15154 | Session report: totals, per-group bars, last-60-minutes chart |
| 15162 | Self-test: every subsystem at a glance, live |
| 15392 | Auto-rotate calibration wizard |
| 15442 | Touch calibration (4 corner points: 3 define the map, the 4th checks it) |
| 15743 | Render driver (strip by strip) |
| 15791 | Sweep screen, baseline files, walkthrough rooms, hunt upgrades |
| 15970 | BOOT button (GPIO0) |
| 17083 | Actions |
| 17535 | Touch state machine |
| 17888 | ONE-BUTTON INTERFACE (this board has no touch panel) |
| 18013 | RGB status LED (the on-board WS2812 on IO8) |
| 18093 | The hint strip along the bottom (also the live hold meter) |
| 18198 | Screens |
| 18368 | Actions |
| 18604 | Per-loop housekeeping: first selection, scroll follow, periodic redraw |
| 18681 | Setup / loop |
