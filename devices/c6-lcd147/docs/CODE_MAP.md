# Code map

`src/HUNTR-SEEKR_C6_LCD147/HUNTR-SEEKR_C6_LCD147.ino` is the Arduino sketch, about 19,420 lines. The Arduino IDE builds every `.ino` in a folder as one unit and generates function prototypes for it, so the types come first and the sketch stays in one file.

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
| 38 | wrong-board guard: pick the right target or the linker fails with hundreds of confusing lines |
| 72 | Terminal theme: palette, fonts, helpers |
| 87 | Pins (Waveshare docs: ESP32-C6-Touch-LCD-1.47) |
| 137 | What the shared interface code needs to know about this board |
| 182 | Types (must precede every function: Arduino IDE auto-prototypes) |
| 327 | Forward declarations |
| 328 | The "Tools" features (Extras_*.h, the same files on every board): what this board gets |
| 396 | Panel (JD9853 through the ST7789 class) |
| 399 | Strip renderer state |
| 501 | Palette |
| 557 | HUD: a second look, blue, with a motion-tracker style Track screen. It shares everything else with terminal (terminal fonts, square panels, scan lines). |
| 560 | TACTICAL: olive drab, coyote tan and signal orange, optic brackets, a map grid. CYBERDECK: neon on violet black, two corners cut deep. |
| 626 | Primitives (integer only) |
| 665 | logical-coordinate API used by all the UI code |
| 734 | terminal / HUD: snipped corners (a 45 degree cut, like scissors on paper). Used by every button and panel of the two looks. |
| 820 | Terminal theme: panel shape and the CRT pass |
| 1156 | Text (anti-aliased) |
| 2025 | Signatures from the LE signature files: longer prefixes, anchored patterns, Bluetooth service UUIDs |
| 2275 | Helpers |
| 2625 | Log queue (filled from radio callbacks, drained in loop) |
| 2638 | Bluetooth skimmer watch (gas pumps and ATMs): a Bluetooth module still wearing its factory name |
| 2835 | Backlight (PWM, gamma 2) + display sleep |
| 2856 | GPS + log writer (loop context only) |
| 2984 | Detection callbacks |
| 7624 | Rogue Wi-Fi checks (only the sniffer touches these tables) |
| 7875 | More Wi-Fi and Bluetooth checks |
| 8531 | 802.15.4 (Zigbee + Thread) receive path |
| 8758 | Radio control |
| 9191 | Share portal state |
| 9196 | Share portal (WPA2) |
| 9359 | Storage / sessions |
| 9436 | Preferences |
| 9545 | I2C helpers |
| 9571 | Touch controller (AXS5106L: reg 0x01, 14 bytes; same as Waveshare's driver) |
| 9751 | Battery (GPIO0 through a 200k/100k divider: VBAT = VADC x 3). No power-management chip on this board. |
| 9784 | Panel init (JD9853 register set from Waveshare) |
| 10006 | Sound (optional buzzer on PIN_BUZZER; silent when PIN_BUZZER < 0) |
| 10132 | Ignore list (survives reboots: /ignore2.bin; the old MAC-only /ignore.bin is migrated) |
| 10250 | Session statistics + 60-minute timeline |
| 10324 | Real-time clock (PCF85063 @0x51) |
| 10444 | Custom signatures (/sigs.txt: one rule per line) |
| 10628 | Drone Remote ID decoding (ASTM F3411 / OpenDroneID) |
| 10706 | What the alert is about (captured under the mux by upsert) |
| 10717 | A different tune for each group (3 notes: tone, tone/gap, tone) |
| 10748 | Tracker "following you": seen continuously for followMin minutes |
| 10776 | Scenes (one tap arms a useful set of groups) |
| 10793 | Label shown in lists: a type tag (WEARABLE, LIGHT, IBEACON...) for generic BT / Wi-Fi finds, else the family |
| 10800 | 4-bar signal strength icon (logical px), rssi in dBm; -127 = nothing heard |
| 10975 | firmware update over the hotspot (needs a partition layout with two app slots) |
| 11414 | the phone page |
| 11754 | the phone page |
| 11983 | geometry: portrait is the native orientation (172x320); landscape (320x172) gets a compact layout |
| 12006 | rounded-corner safety: how far in from the side must something sit, this close to the top/bottom edge? |
| 12076 | Pill (status; tap = pause / resume) + battery |
| 12188 | Bottom bars |
| 12320 | Tiles (ARM page) |
| 12426 | Find list (FINDS page + pushed filtered list) |
| 12690 | Pushed, filtered list (long-press a tile) |
| 12699 | Hunt |
| 12702 | Terminal theme: the motion-tracker view of Track |
| 12902 | HUD theme: the blue HUD tracker of the Track screen |
| 13220 | Shared bits for text pages |
| 13281 | LOG page |
| 13282 | Groups panel: each group, live status, and what it searches for |
| 13533 | SETUP page |
| 13768 | Help |
| 13827 | Storage (internal flash) |
| 13959 | Share portal |
| 13983 | Boot: radar ping + wordmark |
| 13985 | Terminal theme: boot screen (a terminal start-up with the scope) |
| 14103 | Find / tracker banner (slides in under the header, tap = track it) |
| 14142 | Alerts (find + tracker + battery) |
| 14213 | Scenes (one tap arms a useful set of groups) |
| 14232 | Discreet mode + power saver (display timers, brightness, BLE duty) |
| 14296 | Motion sensor (QMI8658 @0x6B): raise-to-wake and shake-to-pause |
| 14299 | Motion sensor: start-up retries, a plain-words reason when it is missing, and a retry later |
| 14387 | Sensor mounting: which sensor axes are 'up the screen', 'right' and 'out of the screen' |
| 14400 | calibration wizard: pose 1 = upright (learns 'up'), pose 2 = flat, screen up (learns 'out of the screen'); 'right' follows |
| 15483 | drawing |
| 15574 | the ring is the expensive part of this screen: everything that is the same for all strips of a frame is worked out ONCE |
| 15783 | the instruction text (the same for both looks): dirL1 = the headline (what to do now), dirL2 / dirL3 = detail lines, dirPc = its colour |
| 15986 | terminal look, once calibrated: the Track scope with the blip at the real bearing (the fan is straight ahead, up = the way you face now) |
| 16404 | One call from the main loop |
| 16443 | Session report: totals, per-group bars, last-60-minutes chart |
| 16545 | Self-test: every subsystem at a glance, live |
| 16680 | Auto-rotate calibration wizard |
| 16730 | Touch calibration (4 corner points: 3 define the map, the 4th checks it) |
| 17031 | Render driver (strip by strip) |
| 17079 | Sweep screen, baseline files, walkthrough rooms, hunt upgrades |
| 17730 | BOOT button (GPIO0) |
| 18385 | Actions |
| 18862 | Touch state machine |
