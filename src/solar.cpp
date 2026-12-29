#include "solar.h"

#include <cmath>
#include <ctime>

namespace {

constexpr double kPi = 3.14159265358979323846;
constexpr double kDegToRad = kPi / 180.0;
constexpr double kRadToDeg = 180.0 / kPi;
constexpr double kSunriseZenithDeg = 90.833;

bool isLeapYear(int year) {
  return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int dayOfYear(int year, int month, int day) {
  static const int kDaysBeforeMonth[12] = {
      0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334};
  int m = (month < 1) ? 1 : (month > 12 ? 12 : month);
  int doy = kDaysBeforeMonth[m - 1] + day;
  if (m > 2 && isLeapYear(year)) {
    doy += 1;
  }
  return doy;
}

int clampMinute(int minute) {
  if (minute < 0) return 0;
  if (minute > 1439) return 1439;
  return minute;
}

}  // namespace

int getUtcOffsetMinutesForDate(int year, int month, int day) {
  struct tm localReq = {};
  localReq.tm_year = year - 1900;
  localReq.tm_mon = month - 1;
  localReq.tm_mday = day;
  localReq.tm_hour = 12;
  localReq.tm_min = 0;
  localReq.tm_sec = 0;
  localReq.tm_isdst = -1;

  time_t epoch = mktime(&localReq);
  if (epoch == static_cast<time_t>(-1)) {
    return 0;
  }

  struct tm localTm = {};
  struct tm utcTm = {};
  localtime_r(&epoch, &localTm);
  gmtime_r(&epoch, &utcTm);

  // Convert both broken-down times into minutes relative to UTC noon day.
  int localTotal = (localTm.tm_yday * 1440) + (localTm.tm_hour * 60) + localTm.tm_min;
  int utcTotal = (utcTm.tm_yday * 1440) + (utcTm.tm_hour * 60) + utcTm.tm_min;
  int diff = localTotal - utcTotal;

  // Handle Dec 31 <-> Jan 1 boundary wrap-around.
  if (diff > 720 * 2) {
    diff -= (isLeapYear(utcTm.tm_year + 1900) ? 366 : 365) * 1440;
  } else if (diff < -720 * 2) {
    diff += (isLeapYear(localTm.tm_year + 1900) ? 366 : 365) * 1440;
  }

  return diff;
}

SolarTimes calculateSolarTimes(int year, int month, int day,
                               double latDeg, double lonDeg, int utcOffsetMin) {
  const int n = dayOfYear(year, month, day);
  const int daysInYear = isLeapYear(year) ? 366 : 365;
  const double gamma = (2.0 * kPi / daysInYear) * (n - 1);

  // Equation of time in minutes
  const double eqTime = 229.18 * (0.000075 +
                                  0.001868 * std::cos(gamma) -
                                  0.032077 * std::sin(gamma) -
                                  0.014615 * std::cos(2.0 * gamma) -
                                  0.040849 * std::sin(2.0 * gamma));

  // Solar declination in radians
  const double decl = 0.006918 -
                      0.399912 * std::cos(gamma) +
                      0.070257 * std::sin(gamma) -
                      0.006758 * std::cos(2.0 * gamma) +
                      0.000907 * std::sin(2.0 * gamma) -
                      0.002697 * std::cos(3.0 * gamma) +
                      0.001480 * std::sin(3.0 * gamma);

  const double latRad = latDeg * kDegToRad;
  const double zenithRad = kSunriseZenithDeg * kDegToRad;

  double cosHa = (std::cos(zenithRad) / (std::cos(latRad) * std::cos(decl))) -
                 (std::tan(latRad) * std::tan(decl));
  if (cosHa > 1.0) cosHa = 1.0;
  if (cosHa < -1.0) cosHa = -1.0;

  const double haDeg = std::acos(cosHa) * kRadToDeg;

  const int sunrise = static_cast<int>(std::lround(720.0 - 4.0 * (lonDeg + haDeg) - eqTime + utcOffsetMin));
  const int sunset = static_cast<int>(std::lround(720.0 - 4.0 * (lonDeg - haDeg) - eqTime + utcOffsetMin));

  return SolarTimes{clampMinute(sunrise), clampMinute(sunset)};
}
