# Code map

`src/HUNTR-SEEKR_ESP32_LCD35/HUNTR-SEEKR_ESP32_LCD35.ino` is the Arduino sketch, about 21,230 lines. The Arduino IDE builds every `.ino` in a folder as one unit and generates function prototypes for it, so the types come first and the sketch stays in one file.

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

The sections below are the `// ----` headings in the sketch, in file order. Line numbers are for Port Test 6 and move as the code changes; search for the heading text instead.

This board's own parts are in the sections for the panel (ST7796S over SPI, shared with the TF card), the TCA9554 I/O expander, the FT6336 touch controller, the AXP2101 power chip and side buttons, the PCF85063 clock, and the ES8311 audio codec. The pin map is in [../config/README.md](../config/README.md).

| Line | Section |
|---:|---|
| 41 | wrong-board guard: pick the right target or the linker fails with hundreds of confusing lines |
| 172 | Terminal theme: palette, fonts, helpers |
| 187 | Pins (Waveshare pin map for the ESP32-Touch-LCD-3.5) |
| 242 | watch smoothness options: set one to 0 and upload again to switch that change off |
| 270 | What the shared interface code needs to know about this board |
| 334 | Types (must precede every function: Arduino IDE auto-prototypes) |
| 481 | Forward declarations |
| 482 | The "Tools" features (Extras_*.h, the same files on every board): what this board gets |
| 557 | Panel (ST7796S over SPI, shared with the TF card) |
| 567 | Strip renderer state |
| 677 | Palette |
| 733 | HUD: a second look, blue, with a motion-tracker style Track screen. It shares everything else with terminal (terminal fonts, square panels, scan lines). |
| 736 | TACTICAL: olive drab, coyote tan and signal orange, optic brackets, a map grid. CYBERDECK: neon on violet black, two corners cut deep. |
| 802 | Primitives (integer only) |
| 841 | logical-coordinate API used by all the UI code |
| 910 | terminal / HUD: snipped corners (a 45 degree cut, like scissors on paper). Used by every button and panel of the two looks. |
| 996 | Terminal theme: panel shape and the CRT pass |
| 1330 | Text (anti-aliased) |
| 2223 | Signatures from the LE signature files: longer prefixes, anchored patterns, Bluetooth service UUIDs |
| 2474 | Helpers |
| 2831 | Log queue (filled from radio callbacks, drained in loop) |
| 2844 | Bluetooth skimmer watch (gas pumps and ATMs): a Bluetooth module still wearing its factory name |
| 3041 | Brightness + sleep (backlight PWM on GPIO25, display on/off 0x29/0x28) |
| 3067 | GPS + log writer (loop context only) |
| 3195 | Detection callbacks |
| 7888 | Rogue Wi-Fi checks (only the sniffer touches these tables) |
| 8874 | 802.15.4 (Zigbee + Thread) receive path |
| 9101 | Radio control |
| 9882 | Share portal state |
| 9920 | Share portal (WPA2) |
| 10104 | Storage / sessions |
| 10161 | SD card (shared SPI bus with the display), internal flash as the fallback |
| 10256 | Preferences |
| 10365 | I2C helpers |
| 10408 | TCA9554 I/O expander: LCD reset (pin 0), touch reset (pin 1), speaker amplifier enable (pin 2) |
| 10448 | FT6336 capacitive touch (polled over I2C) |
| 10634 | AXP2101 power management and the two side buttons |
| 11022 | Audio: ES8311 codec + speaker amplifier (beeps) |
| 11158 | boot sound: a canonical 44-byte-header WAV, PCM, mono, 16 kHz, 16-bit, at most 6 s. Returns 0 if the header is fine, else an error code (see BS_ERR). |
| 11251 | the engine: two voices mixed into one stream.  voice A plays a tune's notes one after the other, voice B plays UI blips and pings on top, |
| 11423 | the same API the rest of the sketch already uses |
| 11534 | Ignore list (survives reboots: /ignore2.bin; the old MAC-only /ignore.bin is migrated) |
| 11652 | Session statistics + 60-minute timeline |
| 11726 | Real-time clock (PCF85063 @0x51) |
| 11848 | Custom signatures (/sigs.txt: one rule per line) |
| 12036 | Drone Remote ID decoding (ASTM F3411 / OpenDroneID) |
| 12114 | What the alert is about (captured under the mux by upsert) |
| 12125 | A different tune for each group (3 notes: tone, tone/gap, tone) |
| 12156 | Tracker "following you": seen continuously for followMin minutes |
| 12184 | Scenes (one tap arms a useful set of groups) |
| 12201 | Label shown in lists: a type tag (WEARABLE, LIGHT, IBEACON...) for generic BT / Wi-Fi finds, else the family |
| 12208 | 4-bar signal strength icon (logical px), rssi in dBm; -127 = nothing heard |
| 12383 | firmware update over the hotspot (needs a partition layout with two app slots) |
| 12816 | the phone page |
| 13156 | the phone page |
| 13385 | geometry: portrait is the native orientation (172x320); landscape (320x172) gets a compact layout |
| 13408 | rounded-corner safety: how far in from the side must something sit, this close to the top/bottom edge? |
| 13482 | Pill (status; tap = pause / resume) + battery |
| 13600 | Bottom bars |
| 13732 | Tiles (ARM page) |
| 13838 | Find list (FINDS page + pushed filtered list) |
| 14102 | Pushed, filtered list (long-press a tile) |
| 14111 | Hunt |
| 14114 | Big-panel layout (320x480 portrait / 480x320 landscape) |
| 14138 | Terminal theme: the motion-tracker view of Track |
| 14359 | HUD theme: the blue HUD tracker of the Track screen |
| 14689 | Shared bits for text pages |
| 14750 | LOG page |
| 14751 | Groups panel: each group, live status, and what it searches for |
| 15047 | SETUP page |
| 15290 | Help |
| 15349 | Storage (internal flash) |
| 15485 | Share portal |
| 15509 | Boot: radar ping + wordmark |
| 15511 | Terminal theme: boot screen (a terminal start-up with the scope) |
| 15629 | Find / tracker banner (slides in under the header, tap = track it) |
| 15668 | Alerts (find + tracker + battery) |
| 15739 | Scenes (one tap arms a useful set of groups) |
| 15759 | Discreet mode + power saver (display timers, brightness, BLE duty) |
| 15820 | Motion sensor (QMI8658 @0x6B): raise-to-wake and shake-to-pause |
| 15863 | Sensor mounting: which sensor axes are 'up the screen', 'right' and 'out of the screen' |
| 15876 | calibration wizard: pose 1 = upright (learns 'up'), pose 2 = flat, screen up (learns 'out of the screen'); 'right' follows |
| 16937 | drawing |
| 16996 | the ring is the expensive part of this screen on a chip without floating-point hardware: everything that is the same for all strips of a frame is worked out ONCE |
| 17205 | Terminal look of AIM: the scope with the real bearing (once calibrated) |
| 18013 | One call from the main loop |
| 18052 | Session report: totals, per-group bars, last-60-minutes chart |
| 18160 | Self-test: every subsystem at a glance, live |
| 18296 | Power screen: two large buttons, so shutting down is easy on a small screen |
| 18329 | Auto-rotate calibration wizard |
| 18379 | Render driver (strip by strip) |
| 18427 | Watch face (BOOT short press): an analog watch, the clock chip's time, the boot logo in the middle |
| 18588 | Terminal theme: the watch face (a wrist-unit clock: 7-segment time inside a scanner bezel) |
| 18830 | Sweep screen, baseline files, walkthrough rooms, hunt upgrades |
| 20071 | Actions |
| 20548 | Touch state machine |
