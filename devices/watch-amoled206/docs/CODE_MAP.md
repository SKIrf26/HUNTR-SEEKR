# Code map

`src/HUNTR-SEEKR_Watch_AMOLED206/HUNTR-SEEKR_Watch_AMOLED206.ino` is the Arduino sketch, about 20,750 lines. The Arduino IDE builds every `.ino` in a folder as one unit and generates function prototypes for it, so the types come first and the sketch stays in one file.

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
| 40 | wrong-board guard: pick the right target or the linker fails with hundreds of confusing lines |
| 74 | Terminal theme: palette, fonts, helpers |
| 89 | Pins (Waveshare verified pin map for this board) |
| 135 | watch smoothness options: set one to 0 and upload again to switch that change off |
| 161 | What the shared interface code needs to know about this board |
| 219 | Types (must precede every function: Arduino IDE auto-prototypes) |
| 366 | Forward declarations |
| 367 | The "Tools" features (Extras_*.h, the same files on every board): what this board gets |
| 440 | Panel (CO5300 over QSPI) |
| 451 | Strip renderer state |
| 559 | Palette |
| 615 | HUD: a second look, blue, with a motion-tracker style Track screen. It shares everything else with terminal (terminal fonts, square panels, scan lines). |
| 618 | TACTICAL: olive drab, coyote tan and signal orange, optic brackets, a map grid. CYBERDECK: neon on violet black, two corners cut deep. |
| 684 | Primitives (integer only) |
| 723 | logical-coordinate API used by all the UI code |
| 792 | terminal / HUD: snipped corners (a 45 degree cut, like scissors on paper). Used by every button and panel of the two looks. |
| 878 | Terminal theme: panel shape and the CRT pass |
| 1212 | Text (anti-aliased) |
| 2105 | Signatures from the LE signature files: longer prefixes, anchored patterns, Bluetooth service UUIDs |
| 2356 | Helpers |
| 2713 | Log queue (filled from radio callbacks, drained in loop) |
| 2726 | Bluetooth skimmer watch (gas pumps and ATMs): a Bluetooth module still wearing its factory name |
| 2923 | Brightness + sleep (AMOLED: panel register 0x51, display on/off 0x29/0x28) |
| 2947 | GPS + log writer (loop context only) |
| 3075 | Detection callbacks |
| 7768 | Rogue Wi-Fi checks (only the sniffer touches these tables) |
| 8715 | 802.15.4 (Zigbee + Thread) receive path |
| 8942 | Radio control |
| 9672 | Share portal state |
| 9710 | Share portal (WPA2) |
| 9882 | Storage / sessions |
| 9959 | Preferences |
| 10068 | I2C helpers |
| 10103 | FT3168 capacitive touch -- follows Waveshare's working demo exactly |
| 10352 | AXP2101 power management and the two side buttons |
| 10742 | Audio: ES8311 codec + speaker amplifier (beeps) |
| 10878 | boot sound: a canonical 44-byte-header WAV, PCM, mono, 16 kHz, 16-bit, at most 6 s. Returns 0 if the header is fine, else an error code (see BS_ERR). |
| 10971 | the engine: two voices mixed into one stream.  voice A plays a tune's notes one after the other, voice B plays UI blips and pings on top, |
| 11144 | the same API the rest of the sketch already uses |
| 11255 | Ignore list (survives reboots: /ignore2.bin; the old MAC-only /ignore.bin is migrated) |
| 11373 | Session statistics + 60-minute timeline |
| 11447 | Real-time clock (PCF85063 @0x51) |
| 11567 | Custom signatures (/sigs.txt: one rule per line) |
| 11754 | Drone Remote ID decoding (ASTM F3411 / OpenDroneID) |
| 11832 | What the alert is about (captured under the mux by upsert) |
| 11843 | A different tune for each group (3 notes: tone, tone/gap, tone) |
| 11874 | Tracker "following you": seen continuously for followMin minutes |
| 11902 | Scenes (one tap arms a useful set of groups) |
| 11919 | Label shown in lists: a type tag (WEARABLE, LIGHT, IBEACON...) for generic BT / Wi-Fi finds, else the family |
| 11926 | 4-bar signal strength icon (logical px), rssi in dBm; -127 = nothing heard |
| 12101 | firmware update over the hotspot (needs a partition layout with two app slots) |
| 12541 | the phone page |
| 12881 | the phone page |
| 13110 | geometry: portrait is the native orientation (172x320); landscape (320x172) gets a compact layout |
| 13133 | rounded-corner safety: how far in from the side must something sit, this close to the top/bottom edge? |
| 13206 | Pill (status; tap = pause / resume) + battery |
| 13324 | Bottom bars |
| 13456 | Tiles (ARM page) |
| 13562 | Find list (FINDS page + pushed filtered list) |
| 13826 | Pushed, filtered list (long-press a tile) |
| 13835 | Hunt |
| 13838 | Terminal theme: the motion-tracker view of Track |
| 14043 | HUD theme: the blue HUD tracker of the Track screen |
| 14362 | Shared bits for text pages |
| 14423 | LOG page |
| 14424 | Groups panel: each group, live status, and what it searches for |
| 14719 | SETUP page |
| 14962 | Help |
| 15021 | Storage (internal flash) |
| 15157 | Share portal |
| 15181 | Boot: radar ping + wordmark |
| 15183 | Terminal theme: boot screen (a terminal start-up with the scope) |
| 15301 | Find / tracker banner (slides in under the header, tap = track it) |
| 15340 | Alerts (find + tracker + battery) |
| 15411 | Scenes (one tap arms a useful set of groups) |
| 15431 | Discreet mode + power saver (display timers, brightness, BLE duty) |
| 15492 | Motion sensor (QMI8658 @0x6B): raise-to-wake and shake-to-pause |
| 15535 | Sensor mounting: which sensor axes are 'up the screen', 'right' and 'out of the screen' |
| 15548 | calibration wizard: pose 1 = upright (learns 'up'), pose 2 = flat, screen up (learns 'out of the screen'); 'right' follows |
| 16609 | drawing |
| 16668 | the ring is the expensive part of this screen on a chip without floating-point hardware: everything that is the same for all strips of a frame is worked out ONCE |
| 16877 | Terminal look of AIM: the scope with the real bearing (once calibrated) |
| 17673 | One call from the main loop |
| 17712 | Session report: totals, per-group bars, last-60-minutes chart |
| 17820 | Self-test: every subsystem at a glance, live |
| 17935 | Power screen: two large buttons, so shutting down is easy on a small screen |
| 17968 | Auto-rotate calibration wizard |
| 18018 | Render driver (strip by strip) |
| 18066 | Watch face (BOOT short press): an analog watch, the clock chip's time, the boot logo in the middle |
| 18227 | Terminal theme: the watch face (a wrist-unit clock: 7-segment time inside a scanner bezel) |
| 18469 | Sweep screen, baseline files, walkthrough rooms, hunt upgrades |
| 19645 | Actions |
| 20122 | Touch state machine |
