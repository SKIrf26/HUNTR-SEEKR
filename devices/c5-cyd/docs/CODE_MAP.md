# Code map

`src/HUNTR-SEEKR_C5_CYD/HUNTR-SEEKR_C5_CYD.ino` is the Arduino sketch, about 17,570 lines. The Arduino IDE builds every `.ino` in a folder as one unit and generates function prototypes for it, so the types come first and the sketch stays in one file.

Beside it are `Fonts_Standard.h` and `Fonts_Terminal.h`: generated glyph data (see [../THIRD_PARTY_NOTICES.md](../THIRD_PARTY_NOTICES.md)), not meant to be edited by hand.

The Tools features are in headers of their own, the same files on every board. The `X_` settings near the top of the sketch say what a board gets.

| File | Contents |
|---|---|
| `Extras_Decl.h` | Settings, types and shared state of the Tools features |
| `Extras_Radio.h` | Listening side of Inspect, BT house and the capture |
| `Extras_Gps.h` | Satellites, waypoints and the walked track |
| `Extras_Export.h` | Session log columns, KML, GeoJSON, WiGLE, drone log, capture files |
| `Extras_Screens.h` | The Tools screens: GPS, Map, BT house, Channels, Inspect |
| `house_bt.h`, `htype.h` | Sorting Bluetooth addresses into kinds of device |
| `Detect_Tables.h` | Every built-in signature (the same file on every board) |
| `Detect_Rules.h` | How a signal is judged (the same file on every board) |
| `names_core.h`, `names_data.h` | Names for what a Bluetooth advert says |
| `Vendors.h` | Maker names by address block (generated and packed) |
| `export_core.h`, `map_core.h` | File formats and map arithmetic, free of hardware calls |

The sections below are the `// ----` headings in the sketch, in file order.

| Line | Section |
|---:|---|
| 39 | wrong-board guard: pick the right target or the linker fails with hundreds of confusing lines |
| 78 | Terminal theme: palette, fonts, helpers |
| 92 | TFT_eSPI is configured by a file INSIDE the library (not by this sketch). A wrong or missing setup shows up as a black screen, so check it here. |
| 111 | Pins (NM-CYD-C5) |
| 166 | What the shared interface code needs to know about this board |
| 207 | Types (must precede every function: Arduino IDE auto-prototypes) |
| 351 | Forward declarations |
| 352 | The "Tools" features (Extras_*.h, the same files on every board): what this board gets |
| 419 | Panel (TFT_eSPI) + touch (XPT2046), behind the same calls the other boards use |
| 471 | Strip renderer state |
| 570 | Palette |
| 626 | HUD: a second look, blue, with a motion-tracker style Track screen. It shares everything else with terminal (terminal fonts, square panels, scan lines). |
| 629 | TACTICAL: olive drab, coyote tan and signal orange, optic brackets, a map grid. CYBERDECK: neon on violet black, two corners cut deep. |
| 694 | Primitives (integer only) |
| 733 | logical-coordinate API used by all the UI code |
| 801 | terminal / HUD: snipped corners (a 45 degree cut, like scissors on paper). Used by every button and panel of the two looks. |
| 887 | Terminal theme: panel shape and the CRT pass |
| 1221 | Text (anti-aliased) |
| 2076 | Signatures from the LE signature files: longer prefixes, anchored patterns, Bluetooth service UUIDs |
| 2321 | Helpers |
| 2670 | Log queue (filled from radio callbacks, drained in loop) |
| 2682 | Bluetooth skimmer watch (gas pumps and ATMs): a Bluetooth module still wearing its factory name |
| 2883 | Backlight (PWM, gamma 2) + display sleep |
| 2900 | GPS + log writer (loop context only) |
| 7714 | Rogue Wi-Fi checks (only the sniffer touches these tables) |
| 7858 | SWEEP: walk-through marks and baseline-then-compare |
| 8560 | 802.15.4 (Zigbee + Thread) receive path |
| 8781 | Radio control |
| 9502 | Share portal state |
| 9537 | Share portal (WPA2) |
| 9710 | Storage / sessions |
| 9788 | Preferences |
| 9895 | I2C helpers |
| 9920 | SD card (shared SPI bus), internal flash as the fallback |
| 9949 | Touch controller (CST816T: 6 bytes from register 0x01) |
| 10032 | Power: no gauge and usually no battery on this board |
| 10044 | Sound (optional buzzer on PIN_BUZZER; silent when PIN_BUZZER < 0) |
| 10165 | Ignore list (survives reboots: /ignore2.bin; the old MAC-only /ignore.bin is migrated) |
| 10282 | Session statistics + 60-minute timeline |
| 10355 | Real-time clock (PCF85063 @0x51) |
| 10474 | Custom signatures (/sigs.txt: one rule per line) |
| 10662 | Drone Remote ID decoding (ASTM F3411 / OpenDroneID) |
| 10739 | What the alert is about (captured under the mux by upsert) |
| 10749 | A different tune for each group (3 notes: tone, tone/gap, tone) |
| 10779 | Tracker "following you": seen continuously for followMin minutes |
| 10806 | Scenes (one tap arms a useful set of groups) |
| 10822 | Label shown in lists: a type tag (WEARABLE, LIGHT, IBEACON...) for generic BT / Wi-Fi finds, else the family |
| 10828 | 4-bar signal strength icon (logical px), rssi in dBm; -127 = nothing heard |
| 11001 | firmware update over the hotspot (needs a partition layout with two app slots) |
| 11437 | the phone page |
| 11775 | the phone page |
| 12001 | geometry: portrait is the native orientation (172x320); landscape (320x172) gets a compact layout |
| 12023 | rounded-corner safety: how far in from the side must something sit, this close to the top/bottom edge? |
| 12087 | Pill (status; tap = pause / resume) + battery |
| 12214 | Bottom bars |
| 12310 | Tiles (ARM page) |
| 12414 | Find list (FINDS page + pushed filtered list) |
| 12676 | Pushed, filtered list (long-press a tile) |
| 12684 | Hunt |
| 12687 | Terminal theme: the motion-tracker view of Track |
| 12913 | HUD theme: the blue HUD tracker of the Track screen |
| 13385 | Shared bits for text pages |
| 13445 | LOG page |
| 13446 | Groups panel: each group, live status, and what it searches for |
| 13696 | SETUP page |
| 13918 | Help |
| 13976 | Storage (internal flash) |
| 14107 | Share portal |
| 14130 | Boot: radar ping + wordmark |
| 14132 | Terminal theme: boot screen (a terminal start-up with the scope) |
| 14247 | Find / tracker banner (slides in under the header, tap = track it) |
| 14285 | Alerts (find + tracker + battery) |
| 14355 | Scenes (one tap arms a useful set of groups) |
| 14373 | Discreet mode + power saver (display timers, brightness, BLE duty) |
| 14433 | Motion sensor (QMI8658 @0x6B): raise-to-wake and shake-to-pause |
| 14475 | Sensor mounting: which sensor axes are 'up the screen', 'right' and 'out of the screen' |
| 14488 | calibration wizard: pose 1 = upright (learns 'up'), pose 2 = flat, screen up (learns 'out of the screen'); 'right' follows |
| 14687 | One call from the main loop |
| 14724 | Session report: totals, per-group bars, last-60-minutes chart |
| 14825 | Self-test: every subsystem at a glance, live |
| 14978 | Auto-rotate calibration wizard |
| 15027 | Touch calibration (4 corner points: 3 define the map, the 4th checks it) |
| 15326 | Render driver (strip by strip) |
| 15374 | Sweep screen, baseline files, walkthrough rooms |
| 16518 | Actions |
| 17006 | Touch state machine |
