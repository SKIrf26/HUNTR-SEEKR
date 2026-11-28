# Code map

`src/HUNTR-SEEKR_ESP32_LCD35/HUNTR-SEEKR_ESP32_LCD35.ino` is a single Arduino sketch of about 20,800 lines. The Arduino IDE builds every `.ino` in a folder as one unit and generates function prototypes for it, so the types come first and the sketch stays in one file.

Beside it are `Fonts_Standard.h` and `Fonts_Terminal.h`: generated glyph data (see [../THIRD_PARTY_NOTICES.md](../THIRD_PARTY_NOTICES.md)), not meant to be edited by hand.

The sections below are the `// ----` headings in the sketch, in file order. Line numbers are for Port Test 6 and move as the code changes; search for the heading text instead.

This board's own parts are in the sections for the panel (ST7796S over SPI, shared with the TF card), the TCA9554 I/O expander, the FT6336 touch controller, the AXP2101 power chip and side buttons, the PCF85063 clock, and the ES8311 audio codec. The pin map is in [../config/README.md](../config/README.md).

| Line | Section |
|---:|---|
| 169 | Terminal theme: palette, fonts, helpers |
| 184 | Pins (Waveshare pin map for the ESP32-Touch-LCD-3.5) |
| 267 | What the shared interface code needs to know about this board |
| 331 | Types (must precede every function: Arduino IDE auto-prototypes) |
| 468 | Forward declarations |
| 532 | Panel (ST7796S over SPI, shared with the TF card) |
| 542 | Strip renderer state |
| 652 | Palette |
| 708 | HUD: a second look, blue, with a motion-tracker style Track screen. It shares everything else with terminal (terminal fonts, square panel... |
| 736 | Primitives (integer only) |
| 911 | Terminal theme: panel shape and the CRT pass |
| 1129 | Text (anti-aliased) |
| 1921 | Signatures from the LE signature files: longer prefixes, anchored patterns, Bluetooth service UUIDs |
| 2145 | Helpers |
| 2500 | Log queue (filled from radio callbacks, drained in loop) |
| 2513 | Bluetooth skimmer watch (gas pumps and ATMs): a Bluetooth module still wearing its factory name |
| 2704 | Brightness + sleep (backlight PWM on GPIO25, display on/off 0x29/0x28) |
| 2730 | GPS + log writer (loop context only) |
| 2853 | Detection callbacks |
| 7487 | Rogue Wi-Fi checks (only the sniffer touches these tables) |
| 8697 | Radio control |
| 9476 | Share portal state |
| 9514 | Share portal (WPA2) |
| 9698 | Storage / sessions |
| 9755 | SD card (shared SPI bus with the display), internal flash as the fallback |
| 9850 | Preferences |
| 9949 | I2C helpers |
| 9992 | TCA9554 I/O expander: LCD reset (pin 0), touch reset (pin 1), speaker amplifier enable (pin 2) |
| 10032 | FT6336 capacitive touch (polled over I2C) |
| 10218 | AXP2101 power management and the two side buttons |
| 10606 | Audio: ES8311 codec + speaker amplifier (beeps) |
| 11118 | Ignore list (survives reboots: /ignore2.bin; the old MAC-only /ignore.bin is migrated) |
| 11236 | Session statistics + 60-minute timeline |
| 11310 | Real-time clock (PCF85063 @0x51) |
| 11432 | Custom signatures (/sigs.txt: one rule per line) |
| 11620 | Drone Remote ID decoding (ASTM F3411 / OpenDroneID) |
| 11679 | What the alert is about (captured under the mux by upsert) |
| 11690 | A different tune for each group (3 notes: tone, tone/gap, tone) |
| 11721 | Tracker "following you": seen continuously for followMin minutes |
| 11749 | Scenes (one tap arms a useful set of groups) |
| 11766 | Label shown in lists: a type tag (WEARABLE, LIGHT, IBEACON...) for generic BT / Wi-Fi finds, else the family |
| 13134 | Pill (status; tap = pause / resume) + battery |
| 13252 | Bottom bars |
| 13384 | Tiles (ARM page) |
| 13490 | Find list (FINDS page + pushed filtered list) |
| 13754 | Pushed, filtered list (long-press a tile) |
| 13763 | Hunt |
| 13766 | Big-panel layout (320x480 portrait / 480x320 landscape) |
| 13790 | Terminal theme: the motion-tracker view of Track |
| 14014 | HUD theme: the blue HUD tracker of the Track screen |
| 14346 | Shared bits for text pages |
| 14407 | LOG page |
| 14408 | Groups panel: each group, live status, and what it searches for |
| 14704 | SETUP page |
| 14924 | Help |
| 14983 | Storage (internal flash) |
| 15119 | Share portal |
| 15143 | Boot: radar ping + wordmark |
| 15145 | Terminal theme: boot screen (a terminal start-up with the scope) |
| 15263 | Find / tracker banner (slides in under the header, tap = track it) |
| 15302 | Alerts (find + tracker + battery) |
| 15373 | Scenes (one tap arms a useful set of groups) |
| 15393 | Discreet mode + power saver (display timers, brightness, BLE duty) |
| 15454 | Motion sensor (QMI8658 @0x6B): raise-to-wake and shake-to-pause |
| 15497 | Sensor mounting: which sensor axes are 'up the screen', 'right' and 'out of the screen' |
| 16839 | Terminal look of AIM: the scope with the real bearing (once calibrated) |
| 17650 | One call from the main loop |
| 17689 | Session report: totals, per-group bars, last-60-minutes chart |
| 17797 | Self-test: every subsystem at a glance, live |
| 17933 | Power screen: two large buttons, so shutting down is easy on a small screen |
| 17966 | Auto-rotate calibration wizard |
| 18016 | Render driver (strip by strip) |
| 18064 | Watch face (BOOT short press): an analog watch, the clock chip's time, the boot logo in the middle |
| 18225 | Terminal theme: the watch face (a wrist-unit clock: 7-segment time inside a scanner bezel) |
| 18467 | Sweep screen, baseline files, walkthrough rooms, hunt upgrades |
| 19689 | Actions |
| 20140 | Touch state machine |
