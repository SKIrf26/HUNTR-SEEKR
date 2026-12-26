// htype.h  -  the kinds of device BT HOUSE sorts Bluetooth addresses into. Shared by house_bt.h and names_core.h.
#pragma once
#include <stdint.h>

enum HType : uint8_t {
  HT_PHONE, HT_TABLET, HT_COMPUTER, HT_HEADPHONES, HT_SPEAKER, HT_TV, HT_WATCH, HT_FITNESS, HT_LIGHT, HT_CAR,
  HT_OBD, HT_SCOOTER, HT_VR, HT_DASHCAM, HT_GAMING, HT_INPUT, HT_PRINTER, HT_HOME, HT_SENSOR, HT_MEDICAL,
  HT_TRACKER, HT_BEACON, HT_APPLE, HT_NAMED, HT_UNKNOWN, HT_N
};
