# Code map

`src/HUNTR-SEEKR_C6_LCD147_BUTTON/HUNTR-SEEKR_C6_LCD147_BUTTON.ino` is the Arduino sketch, about 19,770 lines. The Arduino IDE builds every `.ino` in a folder as one unit and generates function prototypes for it, so the types come first and the sketch stays in one file.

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

The sections below are the `// ----` headings in the sketch, in file order. The one-button interface (the button reader, the status LED, the hint strip and the Home, Scene, Groups and More screens) is the section **One-button interface (this board has no touch panel)**, just before *Setup / loop*.

| Line | Section |
|---:|---|
| 45 | wrong-board guard: pick the right target or the linker fails with hundreds of confusing lines |
| 79 | Terminal theme: palette, fonts, helpers |
| 94 | Pins (Waveshare ESP32-C6-LCD-1.47: interface table on the product page + the pin-out picture) |
| 151 | What the shared interface code needs to know about this board |
| 218 | Types (must precede every function: Arduino IDE auto-prototypes) |
| 363 | Forward declarations |
| 364 | The "Tools" features (Extras_*.h, the same files on every board): what this board gets |
| 432 | Panel (ST7789, 172x320, IPS) |
| 435 | Strip renderer state |
| 537 | Palette |
| 593 | HUD: a second look, blue, with a motion-tracker style Track screen. It shares everything else with terminal (terminal fonts, square panels, scan lines). |
| 596 | TACTICAL: olive drab, coyote tan and signal orange, optic brackets, a map grid. CYBERDECK: neon on violet black, two corners cut deep. |
| 662 | Primitives (integer only) |
| 701 | logical-coordinate API used by all the UI code |
| 770 | terminal / HUD: snipped corners (a 45 degree cut, like scissors on paper). Used by every button and panel of the two looks. |
| 856 | Terminal theme: panel shape and the CRT pass |
| 1192 | Text (anti-aliased) |
| 2061 | Signatures from the LE signature files: longer prefixes, anchored patterns, Bluetooth service UUIDs |
| 2311 | Helpers |
| 2661 | Log queue (filled from radio callbacks, drained in loop) |
| 2674 | Bluetooth skimmer watch (gas pumps and ATMs): a Bluetooth module still wearing its factory name |
| 2871 | Backlight (PWM, gamma 2) + display sleep |
| 2892 | GPS + log writer (loop context only) |
| 3020 | Detection callbacks |
| 7660 | Rogue Wi-Fi checks (only the sniffer touches these tables) |
| 7911 | More Wi-Fi and Bluetooth checks |
| 8567 | 802.15.4 (Zigbee + Thread) receive path |
| 8794 | Radio control |
| 9227 | Share portal state |
| 9232 | Share portal (WPA2) |
| 9395 | Storage / sessions |
| 9472 | Preferences |
| 9581 | I2C helpers |
| 9607 | Touch: this board has none. These stand-ins keep the shared code compiling; the button layer does the input. |
| 9628 | Battery: none (the board runs from USB or the 5V pad through a plain regulator) |
| 9643 | Sound (optional buzzer on PIN_BUZZER; silent when PIN_BUZZER < 0) |
| 9769 | Ignore list (survives reboots: /ignore2.bin; the old MAC-only /ignore.bin is migrated) |
| 9887 | Session statistics + 60-minute timeline |
| 9961 | Real-time clock (PCF85063 @0x51) |
| 10081 | Custom signatures (/sigs.txt: one rule per line) |
| 10265 | Drone Remote ID decoding (ASTM F3411 / OpenDroneID) |
| 10343 | What the alert is about (captured under the mux by upsert) |
| 10354 | A different tune for each group (3 notes: tone, tone/gap, tone) |
| 10385 | Tracker "following you": seen continuously for followMin minutes |
| 10413 | Scenes (one tap arms a useful set of groups) |
| 10430 | Label shown in lists: a type tag (WEARABLE, LIGHT, IBEACON...) for generic BT / Wi-Fi finds, else the family |
| 10437 | 4-bar signal strength icon (logical px), rssi in dBm; -127 = nothing heard |
| 10612 | firmware update over the hotspot (needs a partition layout with two app slots) |
| 11051 | the phone page |
| 11391 | the phone page |
| 11620 | geometry: portrait is the native orientation (172x320); landscape (320x172) gets a compact layout |
| 11643 | rounded-corner safety: how far in from the side must something sit, this close to the top/bottom edge? |
| 11713 | Pill (status; tap = pause / resume) + battery |
| 11826 | Bottom bars |
| 11958 | Tiles (ARM page) |
| 12064 | Find list (FINDS page + pushed filtered list) |
| 12330 | Pushed, filtered list (long-press a tile) |
| 12338 | Hunt |
| 12341 | Terminal theme: the motion-tracker view of Track |
| 12542 | HUD theme: the blue HUD tracker of the Track screen |
| 13042 | Shared bits for text pages |
| 13103 | LOG page |
| 13104 | Groups panel: each group, live status, and what it searches for |
| 13355 | SETUP page |
| 13590 | Help |
| 13649 | Storage (internal flash) |
| 13781 | Share portal |
| 13804 | Boot: radar ping + wordmark |
| 13806 | Terminal theme: boot screen (a terminal start-up with the scope) |
| 13924 | Find / tracker banner (slides in under the header, tap = track it) |
| 13963 | Alerts (find + tracker + battery) |
| 14034 | Scenes (one tap arms a useful set of groups) |
| 14053 | Discreet mode + power saver (display timers, brightness, BLE duty) |
| 14117 | Motion sensor (QMI8658 @0x6B): raise-to-wake and shake-to-pause |
| 14120 | Motion sensor: start-up retries, a plain-words reason when it is missing, and a retry later |
| 14208 | Sensor mounting: which sensor axes are 'up the screen', 'right' and 'out of the screen' |
| 14221 | calibration wizard: pose 1 = upright (learns 'up'), pose 2 = flat, screen up (learns 'out of the screen'); 'right' follows |
| 15304 | drawing |
| 15395 | the ring is the expensive part of this screen: everything that is the same for all strips of a frame is worked out ONCE |
| 15604 | the instruction text (the same for both looks): dirL1 = the headline (what to do now), dirL2 / dirL3 = detail lines, dirPc = its colour |
| 15807 | terminal look, once calibrated: the Track scope with the blip at the real bearing (the fan is straight ahead, up = the way you face now) |
| 15940 | One call from the main loop |
| 15979 | Session report: totals, per-group bars, last-60-minutes chart |
| 16082 | Self-test: every subsystem at a glance, live |
| 16217 | Auto-rotate calibration wizard |
| 16267 | Touch calibration (4 corner points: 3 define the map, the 4th checks it) |
| 16568 | Render driver (strip by strip) |
| 16616 | Sweep screen, baseline files, walkthrough rooms, hunt upgrades |
| 17267 | BOOT button (GPIO0) |
| 17922 | Actions |
| 18399 | Touch state machine |
| 18882 | RGB status LED (the on-board WS2812 on IO8) |
| 19026 | The hint strip along the bottom (also the live hold meter) |
| 19067 | Screens |
| 19237 | Actions |
| 19483 | Per-loop housekeeping: first selection, scroll follow, periodic redraw |
