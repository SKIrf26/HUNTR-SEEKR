# Code map

`src/HUNTR-SEEKR_Watch_AMOLED206/HUNTR-SEEKR_Watch_AMOLED206.ino` is a single Arduino sketch of about 20,200 lines. The Arduino IDE builds every `.ino` in a folder as one unit and generates function prototypes for it, so the types come first and the sketch stays in one file.

Beside it are `Fonts_Standard.h` and `Fonts_Terminal.h`: generated glyph data (see [../THIRD_PARTY_NOTICES.md](../THIRD_PARTY_NOTICES.md)), not meant to be edited by hand.

The sections below are the `// ----` headings in the sketch, in file order.

| Line | Section |
|---:|---|
| 74 | Terminal theme: palette, fonts, helpers |
| 89 | Pins (Waveshare verified pin map for this board) |
| 161 | What the shared interface code needs to know about this board |
| 219 | Types (must precede every function: Arduino IDE auto-prototypes) |
| 356 | Forward declarations |
| 419 | Panel (CO5300 over QSPI) |
| 430 | Strip renderer state |
| 538 | Palette |
| 622 | Primitives (integer only) |
| 797 | Terminal theme: panel shape and the CRT pass |
| 1015 | Text (anti-aliased) |
| 1763 | Signatures from the LE signature files: longer prefixes, anchored patterns, Bluetooth service UUIDs |
| 1956 | Helpers |
| 2311 | Log queue (filled from radio callbacks, drained in loop) |
| 2324 | Bluetooth skimmer watch (gas pumps and ATMs): a Bluetooth module still wearing its factory name |
| 2515 | Brightness + sleep (AMOLED: panel register 0x51, display on/off 0x29/0x28) |
| 2520 | GPS + log writer (loop context only) |
| 2662 | Detection callbacks |
| 2665 | Bluetooth / Wi-Fi device recognition |
| 7355 | Rogue Wi-Fi checks (only the sniffer touches these tables) |
| 7456 | Sweep tools (walkthrough marks, baseline-then-sweep) and hunt upgrades |
| 8267 | 802.15.4 (Zigbee + Thread) receive path |
| 8494 | Radio control |
| 9199 | Share portal state |
| 9237 | Share portal (WPA2) |
| 9409 | Storage / sessions |
| 9486 | Preferences |
| 9585 | I2C helpers |
| 9620 | FT3168 capacitive touch -- follows Waveshare's working demo exactly |
| 9869 | AXP2101 power management and the two side buttons |
| 9922 | Audio: ES8311 codec + speaker amplifier (beeps) |
| 10769 | Core logic (no screen state in here) |
| 10772 | Ignore list (survives reboots: /ignore2.bin; the old MAC-only /ignore.bin is migrated) |
| 10890 | Session statistics + 60-minute timeline |
| 10964 | Real-time clock (PCF85063 @0x51) |
| 11084 | Custom signatures (/sigs.txt: one rule per line) |
| 11271 | Drone Remote ID decoding (ASTM F3411 / OpenDroneID) |
| 11330 | What the alert is about (captured under the mux by upsert) |
| 11341 | A different tune for each group (3 notes: tone, tone/gap, tone) |
| 11372 | Tracker "following you": seen continuously for followMin minutes |
| 11400 | Scenes (one tap arms a useful set of groups) |
| 11417 | Label shown in lists: a type tag (WEARABLE, LIGHT, IBEACON...) for generic BT / Wi-Fi finds, else the family |
| 11424 | 4-bar signal strength icon (logical px), rssi in dBm; -127 = nothing heard |
| 11436 | Share-portal extras (open http://192.168.4.1 on the phone that joined the hotspot) |
| 11695 | Findings record (what was found this session, saved on demand) |
| 12053 | Boot sound (WATCH): your own short sound on the boot screen |
| 12288 | Boot logo (all boards): your own picture on the boot screen |
| 12634 | UI |
| 12789 | Pill (status; tap = pause / resume) + battery |
| 12907 | Bottom bars |
| 13039 | Tiles (ARM page) |
| 13145 | Find list (FINDS page + pushed filtered list) |
| 13409 | Pushed, filtered list (long-press a tile) |
| 13418 | Hunt |
| 13421 | Terminal theme: the motion-tracker view of Track |
| 13629 | HUD theme: the blue HUD tracker of the Track screen |
| 13934 | Shared bits for text pages |
| 14011 | LOG page |
| 14012 | Groups panel: each group, live status, and what it searches for |
| 14307 | SETUP page |
| 14527 | Help |
| 14586 | Storage (internal flash) |
| 14718 | Share portal |
| 14724 | Boot: radar ping + wordmark |
| 14735 | Terminal theme: boot screen (a terminal start-up with the scope) |
| 14854 | Features that need screen / UI state |
| 14862 | Find / tracker banner (slides in under the header, tap = track it) |
| 14901 | Alerts (find + tracker + battery) |
| 14972 | Scenes (one tap arms a useful set of groups) |
| 14992 | Discreet mode + power saver (display timers, brightness, BLE duty) |
| 15053 | Motion sensor (QMI8658 @0x6B): raise-to-wake and shake-to-pause |
| 15086 | Sensor mounting: which sensor axes are 'up the screen', 'right' and 'out of the screen' |
| 15311 | DIRECTION SWEEP (beta) |
| 16438 | Terminal look of AIM: the scope with the real bearing (once calibrated) |
| 17237 | One call from the main loop |
| 17252 | Banner, session report, self-test drawing |
| 17276 | Session report: totals, per-group bars, last-60-minutes chart |
| 17380 | Self-test: every subsystem at a glance, live |
| 17495 | Power screen: two large buttons, so shutting down is easy on a small screen |
| 17528 | Auto-rotate calibration wizard |
| 17578 | Render driver (strip by strip) |
| 17626 | Watch face (BOOT short press): an analog watch, the clock chip's time, the boot logo in the middle |
| 17787 | Terminal theme: the watch face (a wrist-unit clock: 7-segment time inside a scanner bezel) |
| 18029 | Sweep screen, baseline files, walkthrough rooms, hunt upgrades |
| 19186 | Actions |
| 19637 | Touch state machine |
| 19995 | Setup / loop |
