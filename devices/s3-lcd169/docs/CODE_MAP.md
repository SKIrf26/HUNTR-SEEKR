# Code map

`src/HUNTR-SEEKR_S3_LCD169/HUNTR-SEEKR_S3_LCD169.ino` is the Arduino sketch, about 19,110 lines. The Arduino IDE builds every `.ino` in a folder as one unit and generates function prototypes for it, so the types come first and the sketch stays in one file.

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
| 70 | Terminal theme: palette, fonts, helpers |
| 85 | Pins (Waveshare HARDWARE_REFERENCE: ESP32-S3-Touch-LCD-1.69) |
| 125 | the options of the watch-style interface (switch off by setting to 0) |
| 143 | What the shared interface code needs to know about this board |
| 188 | Types (must precede every function: Arduino IDE auto-prototypes) |
| 333 | Forward declarations |
| 334 | The "Tools" features (Extras_*.h, the same files on every board): what this board gets |
| 403 | Panel (ST7789V2 240x280) |
| 406 | Strip renderer state |
| 508 | Palette |
| 564 | HUD: a second look, blue, with a motion-tracker style Track screen. It shares everything else with terminal (terminal fonts, square panels, scan lines). |
| 567 | TACTICAL: olive drab, coyote tan and signal orange, optic brackets, a map grid. CYBERDECK: neon on violet black, two corners cut deep. |
| 633 | Primitives (integer only) |
| 672 | logical-coordinate API used by all the UI code |
| 741 | terminal / HUD: snipped corners (a 45 degree cut, like scissors on paper). Used by every button and panel of the two looks. |
| 827 | Terminal theme: panel shape and the CRT pass |
| 1163 | Text (anti-aliased) |
| 2032 | Signatures from the LE signature files: longer prefixes, anchored patterns, Bluetooth service UUIDs |
| 2282 | Helpers |
| 2632 | Log queue (filled from radio callbacks, drained in loop) |
| 2645 | Bluetooth skimmer watch (gas pumps and ATMs): a Bluetooth module still wearing its factory name |
| 2842 | Backlight (PWM, gamma 2) + display sleep |
| 2863 | GPS + log writer (loop context only) |
| 2991 | Detection callbacks |
| 7631 | Rogue Wi-Fi checks (only the sniffer touches these tables) |
| 7882 | More Wi-Fi and Bluetooth checks |
| 8538 | 802.15.4 (Zigbee + Thread) receive path |
| 8765 | Radio control |
| 9198 | Share portal state |
| 9203 | Share portal (WPA2) |
| 9366 | Storage / sessions |
| 9443 | Preferences |
| 9552 | I2C helpers |
| 9578 | Touch controller (CST816T: 6 bytes from register 0x01) |
| 9680 | Battery (GPIO0 through a 200k/100k divider: VBAT = VADC x 3). No power-management chip on this board. |
| 9715 | Sound (optional buzzer on PIN_BUZZER; silent when PIN_BUZZER < 0) |
| 9841 | Ignore list (survives reboots: /ignore2.bin; the old MAC-only /ignore.bin is migrated) |
| 9959 | Session statistics + 60-minute timeline |
| 10033 | Real-time clock (PCF85063 @0x51) |
| 10153 | Custom signatures (/sigs.txt: one rule per line) |
| 10337 | Drone Remote ID decoding (ASTM F3411 / OpenDroneID) |
| 10415 | What the alert is about (captured under the mux by upsert) |
| 10426 | A different tune for each group (3 notes: tone, tone/gap, tone) |
| 10457 | Tracker "following you": seen continuously for followMin minutes |
| 10485 | Scenes (one tap arms a useful set of groups) |
| 10502 | Label shown in lists: a type tag (WEARABLE, LIGHT, IBEACON...) for generic BT / Wi-Fi finds, else the family |
| 10509 | 4-bar signal strength icon (logical px), rssi in dBm; -127 = nothing heard |
| 10684 | firmware update over the hotspot (needs a partition layout with two app slots) |
| 11123 | the phone page |
| 11463 | the phone page |
| 11692 | geometry: portrait is the native orientation (172x320); landscape (320x172) gets a compact layout |
| 11715 | rounded-corner safety: how far in from the side must something sit, this close to the top/bottom edge? |
| 11785 | Pill (status; tap = pause / resume) + battery |
| 11895 | Bottom bars |
| 12027 | Tiles (ARM page) |
| 12133 | Find list (FINDS page + pushed filtered list) |
| 12397 | Pushed, filtered list (long-press a tile) |
| 12406 | Hunt |
| 12409 | Terminal theme: the motion-tracker view of Track |
| 12641 | HUD theme: the blue HUD tracker of the Track screen |
| 12960 | Shared bits for text pages |
| 13021 | LOG page |
| 13022 | Groups panel: each group, live status, and what it searches for |
| 13273 | SETUP page |
| 13496 | Help |
| 13555 | Storage (internal flash) |
| 13687 | Share portal |
| 13711 | Boot: radar ping + wordmark |
| 13713 | Terminal theme: boot screen (a terminal start-up with the scope) |
| 13831 | Find / tracker banner (slides in under the header, tap = track it) |
| 13870 | Alerts (find + tracker + battery) |
| 13941 | Scenes (one tap arms a useful set of groups) |
| 13960 | Discreet mode + power saver (display timers, brightness, BLE duty) |
| 14024 | Motion sensor (QMI8658 @0x6B): raise-to-wake and shake-to-pause |
| 14027 | Motion sensor: start-up retries, a plain-words reason when it is missing, and a retry later |
| 14115 | Sensor mounting: which sensor axes are 'up the screen', 'right' and 'out of the screen' |
| 14128 | calibration wizard: pose 1 = upright (learns 'up'), pose 2 = flat, screen up (learns 'out of the screen'); 'right' follows |
| 15211 | drawing |
| 15302 | the ring is the expensive part of this screen: everything that is the same for all strips of a frame is worked out ONCE |
| 15511 | the instruction text (the same for both looks): dirL1 = the headline (what to do now), dirL2 / dirL3 = detail lines, dirPc = its colour |
| 15724 | terminal look, once calibrated: the Track scope with the blip at the real bearing (the fan is straight ahead, up = the way you face now) |
| 16147 | One call from the main loop |
| 16186 | Session report: totals, per-group bars, last-60-minutes chart |
| 16288 | Self-test: every subsystem at a glance, live |
| 16423 | Auto-rotate calibration wizard |
| 16473 | Touch calibration (4 corner points: 3 define the map, the 4th checks it) |
| 16774 | Render driver (strip by strip) |
| 16822 | Sweep screen, baseline files, walkthrough rooms, hunt upgrades |
| 17413 | BOOT button (GPIO0) |
| 18068 | Actions |
| 18545 | Touch state machine |
