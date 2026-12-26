// BT HOUSE: every Bluetooth LE address heard is sorted into a kind of device (phone, speaker, smart light ...), counted,
// and shown on the HOUSE screen. It reads only what a device announces: its name, its maker number, its service numbers,
// its appearance code and, for Apple, the kind of message. Nothing is stored beyond counts and short example names.
//
// A phone or earbuds change their Bluetooth address every few minutes, so the counts are counts of addresses.
#pragma once

#include "htype.h"
#include "names_core.h"  // "what is it" names: Theengs, Home Assistant, Continuity, Fast Pair, appearance ...

static const char* const HT_NAME[HT_N] = {
    "Phone", "Tablet", "Computer", "Headphones", "Speaker", "TV", "Smartwatch", "Fitness tracker", "Smart light", "Car",
    "OBD dongle", "E-scooter", "VR headset", "Dashcam", "Game controller", "Keyboard, mouse", "Printer", "Smart home",
    "Sensor", "Medical", "Tracker", "Beacon", "Apple, other", "Named, not placed", "No name or data"};

struct HRule {
  const char* n;  // lower case
  uint8_t t;
  const char* lab;
  uint8_t pre;  // 1 = the name starts with it, 0 = it appears anywhere
};
#define HM_PRE 1
#define HM_ANY 0
// first match wins: specific names before general ones
static const HRule HRULES[] = {
    // sensors before lights (Govee makes both)
    {"gvh5", HT_SENSOR, "Govee", HM_PRE}, {"govee_h5", HT_SENSOR, "Govee", HM_PRE}, {"lywsd", HT_SENSOR, "Xiaomi", HM_ANY},
    {"atc_", HT_SENSOR, "ATC", HM_PRE}, {"mj_ht", HT_SENSOR, "Xiaomi", HM_PRE}, {"inkbird", HT_SENSOR, "Inkbird", HM_ANY},
    {"sensorpush", HT_SENSOR, "SensorPush", HM_ANY}, {"ruuvi", HT_SENSOR, "Ruuvi", HM_ANY}, {"qingping", HT_SENSOR, "Qingping", HM_ANY},
    {"thermometer", HT_SENSOR, "Thermometer", HM_ANY},
    // smart lights
    {"govee", HT_LIGHT, "Govee", HM_PRE}, {"ihoment", HT_LIGHT, "Govee", HM_PRE}, {"elk-", HT_LIGHT, "ELK-BLEDOM", HM_PRE},
    {"bledom", HT_LIGHT, "BLEDOM", HM_ANY}, {"melk", HT_LIGHT, "MELK", HM_PRE}, {"triones", HT_LIGHT, "Triones", HM_PRE},
    {"lednet", HT_LIGHT, "LEDnet", HM_PRE}, {"ledble", HT_LIGHT, "LEDBLE", HM_PRE}, {"ledenet", HT_LIGHT, "LEDENET", HM_PRE},
    {"happylighting", HT_LIGHT, "HappyLighting", HM_ANY}, {"hue ", HT_LIGHT, "Philips Hue", HM_PRE}, {"lifx", HT_LIGHT, "LIFX", HM_PRE},
    {"nanoleaf", HT_LIGHT, "Nanoleaf", HM_PRE}, {"sp110e", HT_LIGHT, "SP110E", HM_PRE}, {"qhm-", HT_LIGHT, "QHM", HM_PRE},
    {"magichome", HT_LIGHT, "Magic Home", HM_ANY}, {"zengge", HT_LIGHT, "Zengge", HM_ANY}, {"yeelight", HT_LIGHT, "Yeelight", HM_ANY},
    {"cololight", HT_LIGHT, "Cololight", HM_ANY}, {"led strip", HT_LIGHT, "LED strip", HM_ANY}, {"smart bulb", HT_LIGHT, "Bulb", HM_ANY},
    // headphones before speakers (JBL and Bose make both)
    {"airpods", HT_HEADPHONES, "AirPods", HM_ANY}, {"beats", HT_HEADPHONES, "Beats", HM_ANY}, {"powerbeats", HT_HEADPHONES, "Beats", HM_ANY},
    {"jbl tune", HT_HEADPHONES, "JBL", HM_PRE}, {"jbl live", HT_HEADPHONES, "JBL", HM_PRE}, {"jbl reflect", HT_HEADPHONES, "JBL", HM_PRE},
    {"jbl endurance", HT_HEADPHONES, "JBL", HM_PRE}, {"jbl wave", HT_HEADPHONES, "JBL", HM_PRE}, {"jbl vibe", HT_HEADPHONES, "JBL", HM_PRE},
    {"jbl club", HT_HEADPHONES, "JBL", HM_PRE}, {"jbl quantum", HT_HEADPHONES, "JBL", HM_PRE},
    {"wh-", HT_HEADPHONES, "Sony WH", HM_PRE}, {"wf-", HT_HEADPHONES, "Sony WF", HM_PRE}, {"wi-", HT_HEADPHONES, "Sony WI", HM_PRE}, {"linkbuds", HT_HEADPHONES, "Sony LinkBuds", HM_ANY}, {"mdr-", HT_HEADPHONES, "Sony MDR", HM_PRE}, {"galaxy buds", HT_HEADPHONES, "Galaxy Buds", HM_ANY},
    {"pixel buds", HT_HEADPHONES, "Pixel Buds", HM_ANY}, {"jabra", HT_HEADPHONES, "Jabra", HM_ANY}, {"sennheiser", HT_HEADPHONES, "Sennheiser", HM_ANY},
    {"momentum", HT_HEADPHONES, "Sennheiser", HM_ANY}, {"airdots", HT_HEADPHONES, "AirDots", HM_ANY}, {"redmi buds", HT_HEADPHONES, "Redmi Buds", HM_ANY},
    {"freebuds", HT_HEADPHONES, "FreeBuds", HM_ANY}, {"earbud", HT_HEADPHONES, "Earbuds", HM_ANY}, {"earphone", HT_HEADPHONES, "Earphones", HM_ANY},
    {"headphone", HT_HEADPHONES, "Headphones", HM_ANY}, {"headset", HT_HEADPHONES, "Headset", HM_ANY}, {"qcy", HT_HEADPHONES, "QCY", HM_PRE},
    {"skullcandy", HT_HEADPHONES, "Skullcandy", HM_ANY}, {"jlab", HT_HEADPHONES, "JLab", HM_ANY}, {"nothing ear", HT_HEADPHONES, "Nothing Ear", HM_ANY},
    {"tozo", HT_HEADPHONES, "TOZO", HM_PRE}, {"openrun", HT_HEADPHONES, "Shokz", HM_ANY}, {"shokz", HT_HEADPHONES, "Shokz", HM_ANY},
    {"soundcore life", HT_HEADPHONES, "Soundcore", HM_PRE}, {"soundcore liberty", HT_HEADPHONES, "Soundcore", HM_PRE},
    {"soundcore space", HT_HEADPHONES, "Soundcore", HM_PRE}, {"bose ", HT_HEADPHONES, "Bose", HM_PRE}, {"buds", HT_HEADPHONES, "Buds", HM_ANY},
    // speakers
    {"jbl", HT_SPEAKER, "JBL", HM_PRE}, {"sonos", HT_SPEAKER, "Sonos", HM_ANY}, {"soundlink", HT_SPEAKER, "Bose", HM_ANY},
    {"ue boom", HT_SPEAKER, "UE", HM_PRE}, {"wonderboom", HT_SPEAKER, "UE", HM_ANY}, {"megaboom", HT_SPEAKER, "UE", HM_ANY},
    {"soundcore motion", HT_SPEAKER, "Soundcore", HM_PRE}, {"soundcore boom", HT_SPEAKER, "Soundcore", HM_PRE},
    {"echo", HT_SPEAKER, "Echo", HM_PRE}, {"homepod", HT_SPEAKER, "HomePod", HM_ANY}, {"google home", HT_SPEAKER, "Google Home", HM_PRE},
    {"nest mini", HT_SPEAKER, "Nest", HM_PRE}, {"nest audio", HT_SPEAKER, "Nest", HM_PRE}, {"marshall", HT_SPEAKER, "Marshall", HM_PRE},
    {"harman", HT_SPEAKER, "Harman", HM_ANY}, {"klipsch", HT_SPEAKER, "Klipsch", HM_ANY}, {"srs-", HT_SPEAKER, "Sony SRS", HM_PRE},
    {"soundbar", HT_SPEAKER, "Soundbar", HM_ANY}, {"[av]", HT_SPEAKER, "Samsung soundbar", HM_PRE}, {"bluetooth speaker", HT_SPEAKER, "Speaker", HM_ANY},
    {"beosound", HT_SPEAKER, "B&O", HM_ANY}, {"speaker", HT_SPEAKER, "Speaker", HM_ANY}, {"boombox", HT_SPEAKER, "Boombox", HM_ANY},
    // TVs and streamers
    {"[tv]", HT_TV, "Samsung TV", HM_PRE}, {"samsung tv", HT_TV, "Samsung TV", HM_ANY}, {"bravia", HT_TV, "Sony Bravia", HM_ANY},
    {"[lg]", HT_TV, "LG TV", HM_PRE}, {"webos", HT_TV, "LG webOS", HM_ANY}, {"roku", HT_TV, "Roku", HM_ANY}, {"fire tv", HT_TV, "Fire TV", HM_ANY},
    {"chromecast", HT_TV, "Chromecast", HM_ANY}, {"android tv", HT_TV, "Android TV", HM_ANY}, {"google tv", HT_TV, "Google TV", HM_ANY},
    {"apple tv", HT_TV, "Apple TV", HM_ANY}, {"vizio", HT_TV, "Vizio", HM_ANY}, {"hisense", HT_TV, "Hisense", HM_ANY}, {"tcl ", HT_TV, "TCL", HM_PRE},
    {"smart tv", HT_TV, "TV", HM_ANY}, {"tv-", HT_TV, "TV", HM_PRE}, {" tv", HT_TV, "TV", HM_ANY},
    // watches and fitness (Fitbit and WHOOP are trackers; Samsung, Apple, Pixel, Garmin watches are smartwatches)
    {"galaxy watch", HT_WATCH, "Galaxy Watch", HM_ANY}, {"apple watch", HT_WATCH, "Apple Watch", HM_ANY}, {"pixel watch", HT_WATCH, "Pixel Watch", HM_ANY},
    {"amazfit", HT_WATCH, "Amazfit", HM_ANY}, {"huawei watch", HT_WATCH, "Huawei Watch", HM_ANY}, {"ticwatch", HT_WATCH, "TicWatch", HM_ANY},
    {"fossil", HT_WATCH, "Fossil", HM_PRE}, {"forerunner", HT_WATCH, "Garmin", HM_ANY}, {"fenix", HT_WATCH, "Garmin", HM_ANY},
    {"venu", HT_WATCH, "Garmin", HM_ANY}, {"vivoactive", HT_WATCH, "Garmin", HM_ANY}, {"instinct", HT_WATCH, "Garmin", HM_ANY},
    {"suunto", HT_WATCH, "Suunto", HM_ANY}, {"coros", HT_WATCH, "COROS", HM_ANY}, {"gear s", HT_WATCH, "Samsung Gear", HM_PRE},
    {"fitbit", HT_FITNESS, "Fitbit", HM_ANY}, {"charge ", HT_FITNESS, "Fitbit", HM_PRE}, {"inspire ", HT_FITNESS, "Fitbit", HM_PRE},
    {"versa ", HT_FITNESS, "Fitbit", HM_PRE}, {"sense ", HT_FITNESS, "Fitbit", HM_PRE}, {"luxe", HT_FITNESS, "Fitbit", HM_PRE},
    {"whoop", HT_FITNESS, "WHOOP", HM_ANY}, {"mi band", HT_FITNESS, "Mi Band", HM_ANY}, {"mi smart band", HT_FITNESS, "Mi Band", HM_ANY},
    {"smart band", HT_FITNESS, "Band", HM_ANY}, {"huawei band", HT_FITNESS, "Huawei Band", HM_ANY}, {"honor band", HT_FITNESS, "Honor Band", HM_ANY},
    {"galaxy fit", HT_FITNESS, "Galaxy Fit", HM_ANY}, {"oura", HT_FITNESS, "Oura", HM_PRE}, {"polar ", HT_FITNESS, "Polar", HM_PRE},
    {"hrm", HT_FITNESS, "HR monitor", HM_PRE}, {"tickr", HT_FITNESS, "Wahoo", HM_ANY}, {"wahoo", HT_FITNESS, "Wahoo", HM_ANY},
    {"kickr", HT_FITNESS, "Wahoo", HM_ANY}, {"zwift", HT_FITNESS, "Zwift", HM_ANY}, {"peloton", HT_FITNESS, "Peloton", HM_ANY},
    {"garmin", HT_FITNESS, "Garmin", HM_ANY}, {"watch", HT_WATCH, "Watch", HM_ANY},
    // tablets, computers, phones
    {"ipad", HT_TABLET, "iPad", HM_ANY}, {"galaxy tab", HT_TABLET, "Galaxy Tab", HM_ANY}, {"sm-t", HT_TABLET, "Galaxy Tab", HM_PRE},
    {"kindle", HT_TABLET, "Kindle", HM_ANY}, {"macbook", HT_COMPUTER, "MacBook", HM_ANY}, {"imac", HT_COMPUTER, "iMac", HM_ANY},
    {"mac mini", HT_COMPUTER, "Mac mini", HM_ANY}, {"desktop-", HT_COMPUTER, "Windows PC", HM_PRE}, {"laptop-", HT_COMPUTER, "Windows PC", HM_PRE},
    {"thinkpad", HT_COMPUTER, "ThinkPad", HM_ANY}, {"chromebook", HT_COMPUTER, "Chromebook", HM_ANY}, {"surface", HT_COMPUTER, "Surface", HM_ANY},
    {"raspberry", HT_COMPUTER, "Raspberry Pi", HM_ANY},
    {"iphone", HT_PHONE, "iPhone", HM_ANY}, {"pixel ", HT_PHONE, "Pixel", HM_PRE}, {"galaxy s", HT_PHONE, "Galaxy S", HM_ANY},
    {"galaxy a", HT_PHONE, "Galaxy A", HM_ANY}, {"galaxy z", HT_PHONE, "Galaxy Z", HM_ANY}, {"galaxy note", HT_PHONE, "Galaxy Note", HM_ANY},
    {"sm-g", HT_PHONE, "Galaxy", HM_PRE}, {"sm-s", HT_PHONE, "Galaxy", HM_PRE}, {"sm-a", HT_PHONE, "Galaxy", HM_PRE}, {"sm-n", HT_PHONE, "Galaxy", HM_PRE},
    {"sm-f", HT_PHONE, "Galaxy", HM_PRE}, {"redmi", HT_PHONE, "Redmi", HM_PRE}, {"poco", HT_PHONE, "POCO", HM_PRE}, {"oneplus", HT_PHONE, "OnePlus", HM_ANY},
    {"huawei", HT_PHONE, "Huawei", HM_PRE}, {"moto ", HT_PHONE, "Motorola", HM_PRE}, {"motorola", HT_PHONE, "Motorola", HM_PRE}, {"nokia", HT_PHONE, "Nokia", HM_PRE},
    {"oppo", HT_PHONE, "OPPO", HM_PRE}, {"realme", HT_PHONE, "realme", HM_PRE}, {"android", HT_PHONE, "Android", HM_ANY},
    // cars, dongles, scooters
    {"tesla", HT_CAR, "Tesla", HM_ANY}, {"bmw", HT_CAR, "BMW", HM_ANY}, {"mercedes", HT_CAR, "Mercedes", HM_ANY}, {"audi ", HT_CAR, "Audi", HM_PRE}, {"audi_", HT_CAR, "Audi", HM_PRE},
    {"sync", HT_CAR, "Ford SYNC", HM_PRE}, {"ford", HT_CAR, "Ford", HM_PRE}, {"toyota", HT_CAR, "Toyota", HM_PRE}, {"lexus", HT_CAR, "Lexus", HM_PRE},
    {"honda", HT_CAR, "Honda", HM_PRE}, {"acura", HT_CAR, "Acura", HM_PRE}, {"hyundai", HT_CAR, "Hyundai", HM_PRE}, {"kia", HT_CAR, "Kia", HM_PRE},
    {"genesis", HT_CAR, "Genesis", HM_PRE}, {"subaru", HT_CAR, "Subaru", HM_PRE}, {"mazda", HT_CAR, "Mazda", HM_PRE}, {"nissan", HT_CAR, "Nissan", HM_PRE},
    {"volvo", HT_CAR, "Volvo", HM_PRE}, {"volkswagen", HT_CAR, "VW", HM_PRE}, {"vw ", HT_CAR, "VW", HM_PRE}, {"porsche", HT_CAR, "Porsche", HM_PRE},
    {"jeep", HT_CAR, "Jeep", HM_PRE}, {"chrysler", HT_CAR, "Chrysler", HM_PRE}, {"dodge", HT_CAR, "Dodge", HM_PRE}, {"uconnect", HT_CAR, "Uconnect", HM_ANY},
    {"mylink", HT_CAR, "MyLink", HM_ANY}, {"chevrolet", HT_CAR, "Chevrolet", HM_PRE}, {"chevy", HT_CAR, "Chevrolet", HM_PRE}, {"gmc", HT_CAR, "GMC", HM_PRE},
    {"buick", HT_CAR, "Buick", HM_PRE}, {"cadillac", HT_CAR, "Cadillac", HM_PRE}, {"rivian", HT_CAR, "Rivian", HM_ANY}, {"lucid", HT_CAR, "Lucid", HM_PRE},
    {"polestar", HT_CAR, "Polestar", HM_PRE}, {"car kit", HT_CAR, "Car kit", HM_ANY}, {"car audio", HT_CAR, "Car audio", HM_ANY}, {"carplay", HT_CAR, "CarPlay", HM_ANY},
    {"obd", HT_OBD, "OBD", HM_ANY}, {"elm327", HT_OBD, "ELM327", HM_ANY}, {"fixd", HT_OBD, "FIXD", HM_ANY}, {"vgate", HT_OBD, "Vgate", HM_ANY},
    {"vlinker", HT_OBD, "vLinker", HM_ANY}, {"veepeak", HT_OBD, "Veepeak", HM_ANY}, {"carista", HT_OBD, "Carista", HM_ANY}, {"bluedriver", HT_OBD, "BlueDriver", HM_ANY},
    {"konnwei", HT_OBD, "Konnwei", HM_ANY}, {"icar", HT_OBD, "iCar", HM_PRE}, {"viecar", HT_OBD, "Viecar", HM_ANY}, {"bafx", HT_OBD, "BAFX", HM_ANY},
    {"ninebot", HT_SCOOTER, "Ninebot", HM_ANY}, {"segway", HT_SCOOTER, "Segway", HM_ANY}, {"nbscooter", HT_SCOOTER, "Ninebot", HM_ANY},
    {"miscooter", HT_SCOOTER, "Xiaomi", HM_ANY}, {"gotrax", HT_SCOOTER, "Gotrax", HM_ANY}, {"hiboy", HT_SCOOTER, "Hiboy", HM_ANY}, {"niu", HT_SCOOTER, "NIU", HM_PRE},
    {"kugoo", HT_SCOOTER, "Kugoo", HM_ANY}, {"kukirin", HT_SCOOTER, "Kukirin", HM_ANY}, {"navee", HT_SCOOTER, "Navee", HM_ANY}, {"onewheel", HT_SCOOTER, "Onewheel", HM_ANY},
    {"scooter", HT_SCOOTER, "Scooter", HM_ANY}, {"ebike", HT_SCOOTER, "E-bike", HM_ANY}, {"e-bike", HT_SCOOTER, "E-bike", HM_ANY},
    // VR, dashcams, games, input, printers, home, medical
    {"quest", HT_VR, "Quest", HM_ANY}, {"oculus", HT_VR, "Oculus", HM_ANY}, {"vive", HT_VR, "VIVE", HM_ANY}, {"psvr", HT_VR, "PS VR", HM_ANY},
    {"pico ", HT_VR, "Pico", HM_PRE}, {"valve index", HT_VR, "Valve Index", HM_ANY}, {"touch controller", HT_VR, "VR controller", HM_ANY},
    {"70mai", HT_DASHCAM, "70mai", HM_ANY}, {"blackvue", HT_DASHCAM, "BlackVue", HM_ANY}, {"viofo", HT_DASHCAM, "Viofo", HM_ANY},
    {"nextbase", HT_DASHCAM, "Nextbase", HM_ANY}, {"thinkware", HT_DASHCAM, "Thinkware", HM_ANY}, {"vantrue", HT_DASHCAM, "Vantrue", HM_ANY},
    {"rexing", HT_DASHCAM, "Rexing", HM_ANY}, {"ddpai", HT_DASHCAM, "DDPAI", HM_ANY}, {"azdome", HT_DASHCAM, "AZDOME", HM_ANY},
    {"dash cam", HT_DASHCAM, "Dashcam", HM_ANY}, {"dashcam", HT_DASHCAM, "Dashcam", HM_ANY}, {"yi dash", HT_DASHCAM, "YI", HM_ANY},
    {"xbox", HT_GAMING, "Xbox", HM_ANY}, {"wireless controller", HT_GAMING, "PlayStation", HM_PRE}, {"dualsense", HT_GAMING, "PlayStation", HM_ANY},
    {"dualshock", HT_GAMING, "PlayStation", HM_ANY}, {"pro controller", HT_GAMING, "Switch", HM_ANY}, {"joy-con", HT_GAMING, "Switch", HM_ANY},
    {"nintendo", HT_GAMING, "Nintendo", HM_ANY}, {"8bitdo", HT_GAMING, "8BitDo", HM_ANY}, {"stadia", HT_GAMING, "Stadia", HM_ANY},
    {"steam controller", HT_GAMING, "Steam", HM_ANY}, {"gamesir", HT_GAMING, "GameSir", HM_ANY}, {"gamepad", HT_GAMING, "Gamepad", HM_ANY},
    {"controller", HT_GAMING, "Controller", HM_ANY},
    {"keyboard", HT_INPUT, "Keyboard", HM_ANY}, {"mouse", HT_INPUT, "Mouse", HM_ANY}, {"trackpad", HT_INPUT, "Trackpad", HM_ANY},
    {"mx master", HT_INPUT, "Logitech", HM_ANY}, {"mx keys", HT_INPUT, "Logitech", HM_ANY}, {"logitech", HT_INPUT, "Logitech", HM_ANY},
    {"k380", HT_INPUT, "Logitech", HM_ANY}, {"presenter", HT_INPUT, "Presenter", HM_ANY}, {"remote", HT_INPUT, "Remote", HM_ANY}, {"keychron", HT_INPUT, "Keychron", HM_ANY},
    {"deskjet", HT_PRINTER, "HP", HM_ANY}, {"laserjet", HT_PRINTER, "HP", HM_ANY}, {"officejet", HT_PRINTER, "HP", HM_ANY}, {"envy ", HT_PRINTER, "HP", HM_PRE},
    {"pixma", HT_PRINTER, "Canon", HM_ANY}, {"epson", HT_PRINTER, "Epson", HM_PRE}, {"brother", HT_PRINTER, "Brother", HM_PRE},
    {"printer", HT_PRINTER, "Printer", HM_ANY}, {"dymo", HT_PRINTER, "Dymo", HM_ANY}, {"zebra", HT_PRINTER, "Zebra", HM_PRE}, {"phomemo", HT_PRINTER, "Phomemo", HM_ANY},
    {"peripage", HT_PRINTER, "Peripage", HM_ANY}, {"niimbot", HT_PRINTER, "Niimbot", HM_ANY},
    {"yale", HT_HOME, "Yale", HM_PRE}, {"august", HT_HOME, "August", HM_PRE}, {"schlage", HT_HOME, "Schlage", HM_ANY}, {"kwikset", HT_HOME, "Kwikset", HM_ANY},
    {"nuki", HT_HOME, "Nuki", HM_PRE}, {"eufy", HT_HOME, "Eufy", HM_ANY}, {"roomba", HT_HOME, "Roomba", HM_ANY}, {"irobot", HT_HOME, "iRobot", HM_ANY},
    {"dyson", HT_HOME, "Dyson", HM_ANY}, {"switchbot", HT_HOME, "SwitchBot", HM_ANY}, {"aqara", HT_HOME, "Aqara", HM_ANY}, {"tuya", HT_HOME, "Tuya", HM_ANY},
    {"smartlife", HT_HOME, "Smart Life", HM_ANY}, {"ecobee", HT_HOME, "ecobee", HM_ANY}, {"thermostat", HT_HOME, "Thermostat", HM_ANY}, {"smart plug", HT_HOME, "Smart plug", HM_ANY},
    {"omron", HT_MEDICAL, "Omron", HM_ANY}, {"dexcom", HT_MEDICAL, "Dexcom", HM_ANY}, {"freestyle", HT_MEDICAL, "FreeStyle", HM_ANY}, {"libre", HT_MEDICAL, "Libre", HM_ANY},
    {"onetouch", HT_MEDICAL, "OneTouch", HM_ANY}, {"contour", HT_MEDICAL, "Contour", HM_PRE}, {"ihealth", HT_MEDICAL, "iHealth", HM_ANY}, {"glucose", HT_MEDICAL, "Glucose", HM_ANY},
    {"oximeter", HT_MEDICAL, "Oximeter", HM_ANY}, {"resmed", HT_MEDICAL, "ResMed", HM_ANY}, {"cpap", HT_MEDICAL, "CPAP", HM_ANY},
    // added from names seen in the field ("Named, not placed")
    {"earfun", HT_HEADPHONES, "EarFun", HM_ANY},
    {"acton", HT_SPEAKER, "Marshall Acton", HM_PRE}, {"stanmore", HT_SPEAKER, "Marshall Stanmore", HM_PRE},
    {"woburn", HT_SPEAKER, "Marshall Woburn", HM_PRE}, {"emberton", HT_SPEAKER, "Marshall Emberton", HM_PRE},
    {"willen", HT_SPEAKER, "Marshall Willen", HM_PRE}, {"kilburn", HT_SPEAKER, "Marshall Kilburn", HM_PRE},
    {"tufton", HT_SPEAKER, "Marshall Tufton", HM_PRE}, {"middleton", HT_SPEAKER, "Marshall Middleton", HM_PRE},
    {"dreo", HT_HOME, "Dreo fan, heater", HM_PRE},  // Dreo appliances advertise "DREO" + a short code, e.g. DREOpf08s8E
    {"linksys", HT_HOME, "Linksys router", HM_PRE}, {"velop", HT_HOME, "Linksys Velop", HM_PRE},
    {"washer", HT_HOME, "Washer", HM_PRE}, {"dryer", HT_HOME, "Dryer", HM_PRE}, {"dishwasher", HT_HOME, "Dishwasher", HM_PRE},
    {"refrigerator", HT_HOME, "Refrigerator", HM_PRE}, {"fridge", HT_HOME, "Refrigerator", HM_PRE},
};
static const int HRULES_N = sizeof(HRULES) / sizeof(HRULES[0]);

// address blocks that belong to one kind of product. Only blocks whose first byte cannot start a random Bluetooth address are
// listed (a random address has its top two bits 11 or 01), so a phone's changing address cannot hit one by accident.
struct HOui {
  uint8_t o[3];
  uint8_t t;
  const char* lab;
};
static const HOui HOUIS[] = {
    {{0x34, 0x13, 0x43}, HT_LIGHT, "GE Cync bulb"},  // GE Lighting: Cync / C by GE smart bulbs advertise a long hex name
};
static const int HOUIS_N = sizeof(HOUIS) / sizeof(HOUIS[0]);

// ---- state -------------------------------------------------------------------
// HOUSE_N (a power of two) is set in Extras_Decl.h
struct HouseEnt {
  uint32_t key;
  uint8_t type, rank, tries;
  int8_t rssi;       // last heard
  uint8_t mac[6];
  uint16_t cid;  // Bluetooth SIG company number from its manufacturer data, if it sent one (0 = none)
  uint32_t first, last;  // seconds since start (+1): first and last time heard
  const char* lab;       // the rule that placed it (a fixed text), or null
  char name[16];         // its Bluetooth name, if it has sent one
};
static HouseEnt* houseTab = nullptr;  // allocated in xSetup()
static uint32_t houseCnt[HT_N];
static const char* houseExL[HT_N][4];
static uint16_t houseExN[HT_N][4];
#define HOUSE_NM_N 6
static char houseNm[HOUSE_NM_N][20];  // recent names no rule placed
static uint8_t houseNmW = 0;
static uint32_t houseSince = 0;       // millis() of the first count

static void houseClear() {
  if (houseTab) memset(houseTab, 0, sizeof(HouseEnt) * HOUSE_N);
  memset(houseCnt, 0, sizeof(houseCnt));
  memset(houseExL, 0, sizeof(houseExL));
  memset(houseExN, 0, sizeof(houseExN));
  memset(houseNm, 0, sizeof(houseNm));
  houseNmW = 0;
  houseSince = 0;
}
static void houseExAdd(uint8_t t, const char* lab) {
  if (!lab)
    return;
  int m = 0;
  for (int i = 0; i < 4; i++) {
    if (houseExL[t][i] == lab || (houseExL[t][i] && !strcmp(houseExL[t][i], lab))) {
      if (houseExN[t][i] < 65535)
        houseExN[t][i]++;
      return;
    }
    if (houseExN[t][i] < houseExN[t][m])
      m = i;
  }
  houseExL[t][m] = lab;
  houseExN[t][m] = 1;
}
static uint32_t houseTotal() {  // everything placed in a kind (not the two unplaced groups)
  uint32_t n = 0;
  for (int i = 0; i < HT_NAMED; i++)
    n += houseCnt[i];
  return n;
}

// Apple: what its manufacturer message says
static uint8_t houseApple(const uint8_t* md, int ml, const char** lab) {
  *lab = "Apple";
  if (ml >= 4 && md[2] == 0x02 && md[3] == 0x15) {
    *lab = "iBeacon";
    return HT_BEACON;
  }
  uint8_t best = HT_APPLE;
  int i = 2;
  while (i + 1 < ml) {
    uint8_t ty = md[i], l = md[i + 1];
    switch (ty) {
      case 0x07: {
        const char* pm = nmApPairModel(md, ml, i, nullptr);
        *lab = pm ? pm : "AirPods, Beats";
        return HT_HEADPHONES;
      }
      case 0x09:
        *lab = "AirPlay target";
        best = HT_TV;
        break;
      case 0x0B:
        if (best == HT_APPLE) {
          *lab = "Apple Watch";
          best = HT_WATCH;
        }
        break;
      case 0x06:
        if (best == HT_APPLE) {
          *lab = "HomeKit";
          best = HT_HOME;
        }
        break;
      case 0x03:
        if (best == HT_APPLE) {
          *lab = "AirPrint";
          best = HT_PRINTER;
        }
        break;
      case 0x0E:
        if (best == HT_APPLE) {
          *lab = "iPhone hotspot";
          best = HT_PHONE;
        }
        break;
      case 0x12:
        if (best == HT_APPLE) {
          *lab = "Find My";
          best = HT_TRACKER;
        }
        break;
      default:
        break;
    }
    i += 2 + l;
  }
  return best;
}
static uint8_t houseByUuid(uint16_t u, const char** lab) {
  switch (u) {
    case 0x180D: *lab = "Heart rate"; return HT_FITNESS;
    case 0x1816: *lab = "Bike sensor"; return HT_FITNESS;
    case 0x1814: *lab = "Run sensor"; return HT_FITNESS;
    case 0x1818: *lab = "Power meter"; return HT_FITNESS;
    case 0x1826: *lab = "Fitness machine"; return HT_FITNESS;
    case 0x1810: *lab = "Blood pressure"; return HT_MEDICAL;
    case 0x1808: *lab = "Glucose"; return HT_MEDICAL;
    case 0x1809: *lab = "Thermometer"; return HT_MEDICAL;
    case 0x181D: *lab = "Scale"; return HT_MEDICAL;
    case 0x181A: *lab = "Environment"; return HT_SENSOR;
    case 0x1812: *lab = "HID device"; return HT_INPUT;
    case 0xFEAA: *lab = "Eddystone"; return HT_BEACON;
    case 0xFEED: *lab = "Tile"; return HT_TRACKER;
    case 0xFD5A: *lab = "SmartTag"; return HT_TRACKER;
    case 0xFE2C: *lab = "Fast Pair"; return HT_HEADPHONES;
    case 0xFD6F: *lab = "Exposure notice"; return HT_PHONE;
    default: return 255;
  }
}
static uint8_t houseByAppearance(uint16_t ap, const char** lab) {
  return nmAppearance(ap, lab);  // the full Bluetooth appearance list, by exact value and then by category
}

// returns the kind, rank (0 nothing, 1 named only, 2 Apple only, 3 placed) and an example label
static void houseClassify(const BleAdv& a, uint8_t* type, uint8_t* rank, const char* lab[1], char* unplaced) {
  *type = HT_UNKNOWN;
  *rank = 0;
  lab[0] = nullptr;
  unplaced[0] = 0;
  char nm[34];
  nm[0] = 0;
  int nl = 0;
  const uint8_t* d = a.field(0x09, &nl);
  if (!d)
    d = a.field(0x08, &nl);
  if (d && nl > 0) {
    if (nl > 32)
      nl = 32;
    for (int i = 0; i < nl; i++) {
      char c = (char)d[i];
      nm[i] = (c >= 'A' && c <= 'Z') ? (char)(c + 32) : ((c >= 32 && c < 127) ? c : '_');
    }
    nm[nl] = 0;
    // Sony (and some others) advertise the BLE side of a device as "LE_<name>": WH-1000XM5 shows as LE_WH-1000XM5
    if (nl > 3 && nm[0] == 'l' && nm[1] == 'e' && (nm[2] == '_' || nm[2] == '-')) {
      memmove(nm, nm + 3, (size_t)(nl - 3) + 1);
      nl -= 3;
    }
  }
  // Tesla: "S" + 16 hex digits + "C"
  if (nl == 18 && nm[0] == 's' && nm[17] == 'c') {
    bool hex = true;
    for (int i = 1; i < 17 && hex; i++)
      hex = (nm[i] >= '0' && nm[i] <= '9') || (nm[i] >= 'a' && nm[i] <= 'f');
    if (hex) {
      *type = HT_CAR;
      *rank = 3;
      lab[0] = "Tesla";
      return;
    }
  }
  if (nl) {
    for (int i = 0; i < HRULES_N; i++) {
      const HRule& r = HRULES[i];
      bool m = r.pre ? (strncmp(nm, r.n, strlen(r.n)) == 0) : (strstr(nm, r.n) != nullptr);
      if (m) {
        *type = r.t;
        *rank = 3;
        lab[0] = r.lab;
        return;
      }
    }
  }
  int ml = 0;
  const uint8_t* md = a.field(0xFF, &ml);
  uint16_t cid = (md && ml >= 2) ? (uint16_t)(md[0] | (md[1] << 8)) : 0;
  const char* l2 = nullptr;
  if (md && ml >= 2) {
    uint8_t t = 255;
    switch (cid) {
      case 0x004C:
        t = houseApple(md, ml, &l2);
        *type = t;
        *rank = (t == HT_APPLE) ? 2 : 3;
        lab[0] = l2;
        if (*rank == 3)
          return;
        break;
      case 0x0006: {  // Microsoft: the nearby sharing beacon says what kind of device it is; Swift Pair marks a pairing peripheral
        uint8_t mk = HT_COMPUTER;
        const char* ms = nmMsDevice(md, ml, &mk);
        if (ms) {
          *type = mk;
          *rank = 3;
          lab[0] = ms;
          return;
        }
        if (ml >= 3 && md[2] == 0x03) {
          *type = HT_INPUT;
          *rank = 3;
          lab[0] = "Swift Pair";
          return;
        }
        break;
      }
      case 0x05A7: *type = HT_SPEAKER; *rank = 3; lab[0] = "Sonos"; return;
      case 0x009E: *type = HT_HEADPHONES; *rank = 3; lab[0] = "Bose"; return;
      case 0x0067: *type = HT_HEADPHONES; *rank = 3; lab[0] = "Jabra"; return;
      case 0x0087: *type = HT_FITNESS; *rank = 3; lab[0] = "Garmin"; return;
      case 0x0553: *type = HT_GAMING; *rank = 3; lab[0] = "Nintendo"; return;
      case 0x01DA: *type = HT_INPUT; *rank = 3; lab[0] = "Logitech"; return;
      case 0x0057: *type = HT_SPEAKER; *rank = 3; lab[0] = "JBL, Harman"; return;
      default:
        break;
    }
  }
  // the name tables: Theengs, Home Assistant, Fast Pair, Samsung, Matter, appearance. Display only.
  {
    NmHit nh = nmPlace(a.pay, a.plen, a.mac);
    if (nh.src != NMS_NONE) {
      *type = nh.kind;
      *rank = 3;
      lab[0] = nh.lab;
      return;
    }
  }
  int al = 0;
  const uint8_t* ap = a.field(0x19, &al);
  if (ap && al >= 2) {
    const char* l3 = nullptr;
    uint8_t t = houseByAppearance((uint16_t)(ap[0] | (ap[1] << 8)), &l3);
    if (t != 255) {
      *type = t;
      *rank = 3;
      lab[0] = l3;
      return;
    }
  }
  // service numbers: the lists, then the first service-data entry
  for (int ty = 0x02; ty <= 0x03; ty++) {
    int sl = 0;
    const uint8_t* s = a.field((uint8_t)ty, &sl);
    for (int i = 0; s && i + 1 < sl; i += 2) {
      const char* l3 = nullptr;
      uint8_t t = houseByUuid((uint16_t)(s[i] | (s[i + 1] << 8)), &l3);
      if (t != 255) {
        *type = t;
        *rank = 3;
        lab[0] = l3;
        return;
      }
    }
  }
  int sdl = 0;
  const uint8_t* sd = a.field(0x16, &sdl);
  if (sd && sdl >= 2) {
    const char* l3 = nullptr;
    uint8_t t = houseByUuid((uint16_t)(sd[0] | (sd[1] << 8)), &l3);
    if (t != 255) {
      *type = t;
      *rank = 3;
      lab[0] = l3;
      return;
    }
  }
  if (*rank == 2)  // Apple, nothing more specific
    return;
  for (int i = 0; i < HOUIS_N; i++)
    if (a.mac[0] == HOUIS[i].o[0] && a.mac[1] == HOUIS[i].o[1] && a.mac[2] == HOUIS[i].o[2] && (a.mac[0] & 0xC0) != 0xC0 &&
        (a.mac[0] & 0xC0) != 0x40) {
      *type = HOUIS[i].t;
      *rank = 3;
      lab[0] = HOUIS[i].lab;
      return;
    }
  if (nl) {
    *type = HT_NAMED;
    *rank = 1;
    for (int i = 0; i < 19 && i < nl; i++)
      unplaced[i] = (char)d[i] >= 32 && (char)d[i] < 127 ? (char)d[i] : '_';
    unplaced[nl < 19 ? nl : 19] = 0;
    return;
  }
  if (cid) {
    *type = HT_NAMED;
    *rank = 1;
    return;
  }
}

// one advert from the queue
static void houseName(const BleAdv& a, char* out) {
  int nl = 0;
  const uint8_t* d = a.field(0x09, &nl);
  if (!d)
    d = a.field(0x08, &nl);
  if (!d || nl <= 0)
    return;
  int n = nl < 15 ? nl : 15;
  for (int i = 0; i < n; i++)
    out[i] = (d[i] >= 32 && d[i] < 127) ? (char)d[i] : '_';
  out[n] = 0;
}
// the Bluetooth SIG company number in the manufacturer data, 0 if there is none
static uint16_t houseCid(const BleAdv& a) {
  int ml = 0;
  const uint8_t* md = a.field(0xFF, &ml);
  return (md && ml >= 2) ? (uint16_t)(md[0] | (md[1] << 8)) : 0;
}
static void houseNote(const BleAdv& a) {
  if (!houseTab)
    return;
  uint32_t k = 2166136261u;
  for (int i = 0; i < 6; i++) {
    k ^= a.mac[i];
    k *= 16777619u;
  }
  k ^= a.atype;
  k *= 16777619u;
  if (!k)
    k = 1;
  HouseEnt& e = houseTab[(k ^ (k >> 13)) & (HOUSE_N - 1)];
  bool known = e.key == k;
  uint32_t ns = millis() / 1000 + 1;
  if (known) {
    e.rssi = a.rssi;
    e.last = ns;
    if (!e.name[0])
      houseName(a, e.name);
    if (!e.cid)
      e.cid = houseCid(a);
    if (e.rank >= 3 || e.tries >= 4)
      return;
  }
  uint8_t t, rk;
  const char* lab[1];
  lab[0] = nullptr;
  char un[20];
  houseClassify(a, &t, &rk, lab, un);
  if (known) {
    if (e.tries < 255)
      e.tries++;
    if (rk <= e.rank)
      return;
    if (houseCnt[e.type])
      houseCnt[e.type]--;
  } else {
    if (e.key && houseCnt[e.type])  // another device held this slot: it is no longer counted
      houseCnt[e.type]--;
    memset(&e, 0, sizeof(e));
    e.cid = houseCid(a);
    e.key = k;
    memcpy(e.mac, a.mac, 6);
    e.first = e.last = ns;
    e.rssi = a.rssi;
    houseName(a, e.name);
  }
  e.type = t;
  e.rank = rk;
  e.lab = lab[0];
  if (!houseSince)
    houseSince = millis() ? millis() : 1;
  houseCnt[t]++;
  houseExAdd(t, lab[0]);
  if (un[0]) {
    bool dup = false;
    for (int i = 0; i < HOUSE_NM_N; i++)
      if (!strcmp(houseNm[i], un))
        dup = true;
    if (!dup) {
      strncpy(houseNm[houseNmW], un, 19);
      houseNm[houseNmW][19] = 0;
      houseNmW = (uint8_t)((houseNmW + 1) % HOUSE_NM_N);
    }
  }
}
