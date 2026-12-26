# Code map

`src/HUNTR-SEEKR_S3_LCD147/HUNTR-SEEKR_S3_LCD147.ino` is the Arduino sketch, about 19,660 lines. The Arduino IDE builds every `.ino` in a folder as one unit and generates function prototypes for it, so the types come first and the sketch stays in one file.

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
| 73 | Terminal theme: palette, fonts, helpers |
| 88 | Pins (Waveshare ESP32-S3-Touch-LCD-1.47: schematic netlist + official Arduino demo) |
| 151 | What the shared interface code needs to know about this board |
| 196 | Types (must precede every function: Arduino IDE auto-prototypes) |
| 342 | Forward declarations |
| 343 | The "Tools" features (Extras_*.h, the same files on every board): what this board gets |
| 413 | Panel (JD9853 through the ST7789 class) |
| 416 | Strip renderer state |
| 518 | Palette |
| 574 | HUD: a second look, blue, with a motion-tracker style Track screen. It shares everything else with terminal (terminal fonts, square panels, scan lines). |
| 577 | TACTICAL: olive drab, coyote tan and signal orange, optic brackets, a map grid. CYBERDECK: neon on violet black, two corners cut deep. |
| 643 | Primitives (integer only) |
| 682 | logical-coordinate API used by all the UI code |
| 751 | terminal / HUD: snipped corners (a 45 degree cut, like scissors on paper). Used by every button and panel of the two looks. |
| 837 | Terminal theme: panel shape and the CRT pass |
| 1173 | Text (anti-aliased) |
| 2042 | Signatures from the LE signature files: longer prefixes, anchored patterns, Bluetooth service UUIDs |
| 2292 | Helpers |
| 2642 | Log queue (filled from radio callbacks, drained in loop) |
| 2655 | Bluetooth skimmer watch (gas pumps and ATMs): a Bluetooth module still wearing its factory name |
| 2852 | Backlight (PWM, gamma 2) + display sleep |
| 2873 | GPS + log writer (loop context only) |
| 3001 | Detection callbacks |
| 7641 | Rogue Wi-Fi checks (only the sniffer touches these tables) |
| 7892 | More Wi-Fi and Bluetooth checks |
| 8548 | 802.15.4 (Zigbee + Thread) receive path |
| 8775 | Radio control |
| 9208 | Share portal state |
| 9213 | Share portal (WPA2) |
| 9376 | Storage / sessions |
| 9453 | Preferences |
| 9562 | I2C helpers |
| 9588 | Touch controller (AXS5106L: reg 0x01, 14 bytes; same as Waveshare's driver) |
| 9768 | Sleep and restart (the board has no power switch) |
| 9893 | Battery (IO12 through a 200k/100k divider: VBAT = VADC x 3). No power-management chip on this board. |
| 9945 | Panel init (JD9853 register set from Waveshare) |
| 10167 | Sound (optional buzzer on PIN_BUZZER; silent when PIN_BUZZER < 0) |
| 10293 | Ignore list (survives reboots: /ignore2.bin; the old MAC-only /ignore.bin is migrated) |
| 10411 | Session statistics + 60-minute timeline |
| 10485 | Real-time clock (PCF85063 @0x51) |
| 10605 | Custom signatures (/sigs.txt: one rule per line) |
| 10789 | Drone Remote ID decoding (ASTM F3411 / OpenDroneID) |
| 10867 | What the alert is about (captured under the mux by upsert) |
| 10878 | A different tune for each group (3 notes: tone, tone/gap, tone) |
| 10909 | Tracker "following you": seen continuously for followMin minutes |
| 10937 | Scenes (one tap arms a useful set of groups) |
| 10954 | Label shown in lists: a type tag (WEARABLE, LIGHT, IBEACON...) for generic BT / Wi-Fi finds, else the family |
| 10961 | 4-bar signal strength icon (logical px), rssi in dBm; -127 = nothing heard |
| 11136 | firmware update over the hotspot (needs a partition layout with two app slots) |
| 11575 | the phone page |
| 11915 | the phone page |
| 12144 | geometry: portrait is the native orientation (172x320); landscape (320x172) gets a compact layout |
| 12167 | rounded-corner safety: how far in from the side must something sit, this close to the top/bottom edge? |
| 12240 | Pill (status; tap = pause / resume) + battery |
| 12352 | Bottom bars |
| 12484 | Tiles (ARM page) |
| 12590 | Find list (FINDS page + pushed filtered list) |
| 12854 | Pushed, filtered list (long-press a tile) |
| 12863 | Hunt |
| 12866 | Terminal theme: the motion-tracker view of Track |
| 13068 | HUD theme: the blue HUD tracker of the Track screen |
| 13388 | Shared bits for text pages |
| 13449 | LOG page |
| 13450 | Groups panel: each group, live status, and what it searches for |
| 13701 | SETUP page |
| 13944 | Power screen: two large buttons, so sleeping or restarting is easy on a small screen |
| 13978 | Help |
| 14037 | Storage (internal flash) |
| 14169 | Share portal |
| 14193 | Boot: radar ping + wordmark |
| 14195 | Terminal theme: boot screen (a terminal start-up with the scope) |
| 14313 | Find / tracker banner (slides in under the header, tap = track it) |
| 14352 | Alerts (find + tracker + battery) |
| 14423 | Scenes (one tap arms a useful set of groups) |
| 14442 | Discreet mode + power saver (display timers, brightness, BLE duty) |
| 14506 | Motion sensor (QMI8658 @0x6B): raise-to-wake and shake-to-pause |
| 14513 | Motion sensor: start-up retries, a plain-words reason when it is missing, and a retry later |
| 14601 | Sensor mounting: which sensor axes are 'up the screen', 'right' and 'out of the screen' |
| 14614 | calibration wizard: pose 1 = upright (learns 'up'), pose 2 = flat, screen up (learns 'out of the screen'); 'right' follows |
| 15699 | drawing |
| 15790 | the ring is the expensive part of this screen: everything that is the same for all strips of a frame is worked out ONCE |
| 15999 | the instruction text (the same for both looks): dirL1 = the headline (what to do now), dirL2 / dirL3 = detail lines, dirPc = its colour |
| 16202 | terminal look, once calibrated: the Track scope with the blip at the real bearing (the fan is straight ahead, up = the way you face now) |
| 16621 | One call from the main loop |
| 16660 | Session report: totals, per-group bars, last-60-minutes chart |
| 16762 | Self-test: every subsystem at a glance, live |
| 16897 | Auto-rotate calibration wizard |
| 16947 | Touch calibration (4 corner points: 3 define the map, the 4th checks it) |
| 17248 | Render driver (strip by strip) |
| 17296 | Sweep screen, baseline files, walkthrough rooms, hunt upgrades |
| 17947 | BOOT button (GPIO0) |
| 18610 | Actions |
| 19101 | Touch state machine |
