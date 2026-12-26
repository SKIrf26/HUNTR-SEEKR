// map_core.h  -  the arithmetic of the MAP screen (no Arduino, no drawing).
//
// World coordinates: a point is (wx, wy), two uint32 fractions of the whole Web-Mercator square (0 = west / north edge, 2^32 = the other edge).
// At zoom z the square is 2^(z+8) pixels wide, so a world pixel is  w >> (24 - z).  Pins, the track and the view centre use the same integer
// pixel, so nothing drifts against anything else.
#pragma once
#include <stdint.h>
#include <math.h>
#include <string.h>

#define MAP_ZMIN 5
#define MAP_ZMAX 20
#define MAP_TILE 256

static inline uint32_t mapWX(double lonDeg) {
  double f = (lonDeg + 180.0) / 360.0;
  f -= floor(f);  // wrap
  double v = f * 4294967296.0;
  return v >= 4294967295.0 ? 0xFFFFFFFFu : (uint32_t)v;
}
static inline uint32_t mapWY(double latDeg) {
  if (latDeg > 85.0511) latDeg = 85.0511;
  if (latDeg < -85.0511) latDeg = -85.0511;
  double r = latDeg * 3.14159265358979323846 / 180.0;
  double f = (1.0 - log(tan(r) + 1.0 / cos(r)) / 3.14159265358979323846) / 2.0;
  double v = f * 4294967296.0;
  if (v < 0) v = 0;
  return v >= 4294967295.0 ? 0xFFFFFFFFu : (uint32_t)v;
}
static inline double mapLat(uint32_t wy) {
  double n = 3.14159265358979323846 * (1.0 - 2.0 * (double)wy / 4294967296.0);
  return atan(sinh(n)) * 180.0 / 3.14159265358979323846;
}
static inline double mapLon(uint32_t wx) {
  return (double)wx / 4294967296.0 * 360.0 - 180.0;
}
// the integer world pixel of a coordinate at zoom z
static inline uint32_t mapPx(uint32_t w, int z) {
  return w >> (24 - z);
}
// metres per pixel at a latitude and zoom
static inline double mapMetresPerPx(double latDeg, int z) {
  return 156543.03392804097 * cos(latDeg * 3.14159265358979323846 / 180.0) / (double)(1u << z);
}
// great-circle-ish distance in metres between two points given as degrees (small distances: equirectangular is plenty)
static inline double mapDistM(double lat1, double lon1, double lat2, double lon2) {
  double k = 3.14159265358979323846 / 180.0;
  double x = (lon2 - lon1) * k * cos((lat1 + lat2) * 0.5 * k), y = (lat2 - lat1) * k;
  return 6371008.8 * sqrt(x * x + y * y);
}

// ---- the view -----------------------------------------------------------------------------------------------------------------
struct MapView {
  uint32_t wx, wy;  // the centre of the map area
  int z;
  int cx, cy;       // screen position (physical px) of the centre
};
// screen position (physical px, may be off screen) of a world point
static inline int mapScrX(const MapView& v, uint32_t wx) {
  return v.cx + (int)(mapPx(wx, v.z) - mapPx(v.wx, v.z));
}
static inline int mapScrY(const MapView& v, uint32_t wy) {
  return v.cy + (int)((int64_t)mapPx(wy, v.z) - (int64_t)mapPx(v.wy, v.z));
}
// move the view by a drag of (dx, dy) screen pixels (the map follows the finger)
static inline void mapPan(MapView& v, int dx, int dy) {
  int sh = 24 - v.z;
  v.wx = (uint32_t)((int64_t)v.wx - (int64_t)dx * (1LL << sh));  // wraps round the world
  int64_t ny = (int64_t)v.wy - (int64_t)dy * (1LL << sh);
  if (ny < 0) ny = 0;
  if (ny > 4294967295LL) ny = 4294967295LL;
  v.wy = (uint32_t)ny;
}
