#pragma once

struct SolarTimes {
  int sunriseMin;  // Minutes from local midnight (0..1439)
  int sunsetMin;   // Minutes from local midnight (0..1439)
};

// Returns UTC offset in minutes for the given local calendar date using the active POSIX TZ.
int getUtcOffsetMinutesForDate(int year, int month, int day);

// Calculates local sunrise and sunset times using the NOAA solar approximation.
SolarTimes calculateSolarTimes(int year, int month, int day,
                               double latDeg, double lonDeg, int utcOffsetMin);
