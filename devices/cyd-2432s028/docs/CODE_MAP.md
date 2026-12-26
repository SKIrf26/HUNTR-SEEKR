# Code map

`src/HUNTR-SEEKR_CYD_2432S028/HUNTR-SEEKR_CYD_2432S028.ino` is the Arduino sketch, about 17,280 lines. The Arduino IDE builds every `.ino` in a folder as one unit and generates function prototypes for it, so the types come first and the sketch stays in one file.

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
| 84 | Terminal theme: palette, fonts, helpers |
| 98 | TFT_eSPI is configured by a file INSIDE the library (not by this sketch). A wrong or missing setup shows up as a black screen, so check it here. |
| 179 | What the shared interface code needs to know about this board |
| 220 | Types (must precede every function: Arduino IDE auto-prototypes) |
| 451 | Forward declarations |
| 452 | The "Tools" features (Extras_*.h, the same files on every board): what this board gets |
| 520 | Panel (TFT_eSPI) + touch (XPT2046), behind the same calls the other boards use |
| 663 | Strip renderer state |
| 762 | Palette |
| 818 | HUD: a second look, blue, with a motion-tracker style Track screen. It shares everything else with terminal (terminal fonts, square panels, scan lines). |
| 821 | TACTICAL: olive drab, coyote tan and signal orange, optic brackets, a map grid. CYBERDECK: neon on violet black, two corners cut deep. |
| 886 | Primitives (integer only) |
| 925 | logical-coordinate API used by all the UI code |
| 993 | terminal / HUD: snipped corners (a 45 degree cut, like scissors on paper). Used by every button and panel of the two looks. |
| 1079 | Terminal theme: panel shape and the CRT pass |
| 1413 | Text (anti-aliased) |
| 2255 | Signatures from the LE signature files: longer prefixes, anchored patterns, Bluetooth service UUIDs |
| 2498 | Helpers |
| 2847 | Log queue (filled from radio callbacks, drained in loop) |
| 2859 | Bluetooth skimmer watch (gas pumps and ATMs): a Bluetooth module still wearing its factory name |
| 3051 | Backlight (PWM, gamma 2) + display sleep |
| 3068 | GPS + log writer (loop context only) |
| 7830 | Rogue Wi-Fi checks (only the sniffer touches these tables) |
| 7929 | SWEEP: walk-through marks and baseline-then-compare |
| 8079 | More Wi-Fi and Bluetooth checks |
| 8752 | 802.15.4 (Zigbee + Thread) receive path |
| 9361 | Share portal state |
| 9366 | Share portal (WPA2) |
| 9528 | Storage / sessions |
| 9606 | Preferences |
| 9709 | I2C helpers |
| 9734 | SD card (shared SPI bus), internal flash as the fallback |
| 9763 | Touch controller (CST816T: 6 bytes from register 0x01) |
| 9845 | Power: no gauge and usually no battery on this board |
| 9857 | Sound (optional buzzer on PIN_BUZZER; silent when PIN_BUZZER < 0) |
| 9978 | Ignore list (survives reboots: /ignore2.bin; the old MAC-only /ignore.bin is migrated) |
| 10095 | Session statistics + 60-minute timeline |
| 10168 | Real-time clock (PCF85063 @0x51) |
| 10287 | Custom signatures (/sigs.txt: one rule per line) |
| 10475 | Drone Remote ID decoding (ASTM F3411 / OpenDroneID) |
| 10538 | What the alert is about (captured under the mux by upsert) |
| 10548 | A different tune for each group (3 notes: tone, tone/gap, tone) |
| 10578 | Tracker "following you": seen continuously for followMin minutes |
| 10605 | Scenes (one tap arms a useful set of groups) |
| 10621 | Label shown in lists: a type tag (WEARABLE, LIGHT, IBEACON...) for generic BT / Wi-Fi finds, else the family |
| 10627 | 4-bar signal strength icon (logical px), rssi in dBm; -127 = nothing heard |
| 10800 | firmware update over the hotspot (needs a partition layout with two app slots) |
| 11227 | the phone page |
| 11565 | the phone page |
| 11791 | geometry: portrait is the native orientation (172x320); landscape (320x172) gets a compact layout |
| 11813 | rounded-corner safety: how far in from the side must something sit, this close to the top/bottom edge? |
| 11878 | Pill (status; tap = pause / resume) + battery |
| 11987 | Bottom bars |
| 12083 | Tiles (ARM page) |
| 12187 | Find list (FINDS page + pushed filtered list) |
| 12449 | Pushed, filtered list (long-press a tile) |
| 12457 | Hunt |
| 12460 | Terminal theme: the motion-tracker view of Track |
| 12686 | HUD theme: the blue HUD tracker of the Track screen |
| 13158 | Shared bits for text pages |
| 13218 | LOG page |
| 13219 | Groups panel: each group, live status, and what it searches for |
| 13469 | SETUP page |
| 13689 | Help |
| 13747 | Storage (internal flash) |
| 13878 | Share portal |
| 13901 | Boot: radar ping + wordmark |
| 13903 | Terminal theme: boot screen (a terminal start-up with the scope) |
| 14018 | Find / tracker banner (slides in under the header, tap = track it) |
| 14056 | Alerts (find + tracker + battery) |
| 14126 | Scenes (one tap arms a useful set of groups) |
| 14144 | Discreet mode + power saver (display timers, brightness, BLE duty) |
| 14207 | Motion sensor (QMI8658 @0x6B): raise-to-wake and shake-to-pause |
| 14249 | Sensor mounting: which sensor axes are 'up the screen', 'right' and 'out of the screen' |
| 14262 | calibration wizard: pose 1 = upright (learns 'up'), pose 2 = flat, screen up (learns 'out of the screen'); 'right' follows |
| 14461 | One call from the main loop |
| 14498 | Session report: totals, per-group bars, last-60-minutes chart |
| 14599 | Self-test: every subsystem at a glance, live |
| 14722 | Auto-rotate calibration wizard |
| 14771 | Touch calibration (4 corner points: 3 define the map, the 4th checks it) |
| 15070 | Render driver (strip by strip) |
| 15118 | Sweep screen, baseline files, walkthrough rooms |
| 16240 | Actions |
| 16703 | Touch state machine |
