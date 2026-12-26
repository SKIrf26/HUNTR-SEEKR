# Device database

Everything HUNTR/SEEKR uses to recognise a device, taken from the firmware source. The same lists and rules are in every board's firmware.

| File | What is in it | Can raise an alert |
|---|---|---|
| [SIGNATURES.md](SIGNATURES.md) | 808 signatures by group, one line per maker: the page to read | yes |
| [signatures.csv](signatures.csv) | The same 808 signatures, one per row, with the maker each address block is registered to | yes |
| [device-names.csv](device-names.csv) | 2,248 names, models and numbers that say what a device is on the BT house and Inspect screens | no |
| [bluetooth-companies.csv](bluetooth-companies.csv) | 4,076 Bluetooth company numbers | no |
| [address-makers.csv](address-makers.csv) | 58,788 IEEE address blocks, names cut to 24 characters | no |

> **A match is a hint, not proof.** Names and addresses can be changed, address blocks say who made the radio and not who uses it, and many devices are not in the lists.

## What the confidence means

| Confidence | Meaning | Example |
|---|---|---|
| HIGH | The maker's own registered number, or a format nothing else is known to use | Axon's block `00:25:DF`, Remote ID from a drone |
| MED | A good sign that something else could also send | A Hikvision address block, a device named "Axon Body 3" |
| LOW | A hint | A block of a module maker that Flock buys from, and that laptop makers buy from too |

## How a signal is judged

1. **Every sign is looked up**: address block, network or device name, company number, services, and the contents of the message.
2. **The strongest sign decides both the type and the confidence.** A strong sign of one type never lends its confidence to another type.
3. **Two separate Bluetooth signs of the same type**, both at least MED, make it HIGH.
4. **Names match as whole words**, capitals ignored. "Axon Body 3" matches. "Jaxon's iPhone", "Saxon" and "Axon's iPhone" do not. Patterns (`^Flock-[0-9A-Fa-f]{6}$`) must fit exactly, capitals included.
5. **A device asking for a network is not that network.** A phone looking for a drone's or camera's network is LOW. Flock is the exception, because its cameras look for their own test network.
6. **A private (randomised) Wi-Fi address** is ignored for home cameras, and kept for Flock, gunshot sensors, Axon, body cameras, police equipment, glasses and drones.
7. **Your own rules** are used when no built-in signature matches.
8. **A device already in the list** changes its type only when a stronger sign arrives.

### Flock

| What is heard | Confidence |
|---|---|
| Flock's own block `B4:1E:52`, its Bluetooth accessory service, or an exact name such as `Flock-1A2B3C` or `Penguin-` with ten digits | HIGH |
| Address of a module Flock uses, looking for any network, with the Flock probe signature | HIGH |
| The same address looking for any network, without the signature | MED. A laptop with the same module does this too |
| The same address doing anything else | LOW |

### Axon

| What is heard | Confidence |
|---|---|
| Axon's own block `00:25:DF` | HIGH |
| Service `0xFE6B` carrying data, the text `BWCDEVICE`, or company number `0x034D` followed by an Axon serial number | HIGH |
| Service `0xFE6B`, `0xFE6C` or `0xFC81` only listed, or the word Axon or Taser in the name | MED |
| Company number `0x034D` with anything else in it | LOW |
| Blocks `D8:1F:65` (registered as private) and `E4:05:40` (not in the IEEE list), both reported by others from the field | LOW |
| The fixed serial number of a published Axon imitator | shown as AXON-FAKE under BT |

## What the check of 26 Dec 2026 found

- Names matched inside longer words, so "Jaxon's iPhone" was a high-confidence Axon. This is the likeliest cause of false Axon reports. Fixed.
- Axon's row `28:24:FF` belongs to Wistron Neweb, which makes modules for many brands. Removed.
- `F8:A2:D6` (a Liteon block also seen in a Sony player), `98:F1:99` (NEC, listed as Eufy) and `CC:CC:CC` (not a real block) were removed.
- Remote ID over Bluetooth was missed when a drone sent it only as service data, which is the usual way. Fixed.
- The Nordic block `F4:CE:36`, which other projects had listed as Axon, was never in these lists.

Known limits: 8 address rows are not in the IEEE list, because they are private, made up by the tool that uses them, or only reported from the field; `signatures.csv` marks them. The Bluetooth SIG's list of 16-bit service owners could not be downloaded for this check, so those numbers were compared with other projects only.

## Changing it

The signatures are in `Detect_Tables.h` and the rules in `Detect_Rules.h`, in each board's sketch folder. Then, from the top of the repository:

```
python3 tools/detection.py sync c5-cyd   # copy the files of the board you changed to the others
python3 tools/detection.py database      # write the files in this folder again
python3 tools/detection.py check         # same on every board? no doubles? sample signals judged right?
```

Sources and credits are in each board's `THIRD_PARTY_NOTICES.md`.
