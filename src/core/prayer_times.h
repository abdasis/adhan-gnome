#pragma once

#include <time.h>

/* Calculation methods */
typedef enum {
    ADHAN_METHOD_MUSLIM_WORLD_LEAGUE,
    ADHAN_METHOD_EGYPTIAN,
    ADHAN_METHOD_KARACHI,
    ADHAN_METHOD_UMM_AL_QURA,
    ADHAN_METHOD_GULF,
    ADHAN_METHOD_MOON_SIGHTING_COMMITTEE,
    ADHAN_METHOD_NORTH_AMERICA,
    ADHAN_METHOD_KUWAIT,
    ADHAN_METHOD_QATAR,
    ADHAN_METHOD_KEMENAG,
    ADHAN_METHOD_COUNT
} AdhanMethod;

/* Prayer schedule for a single day */
typedef struct {
    char fajr[6];       /* "04:38" */
    char sunrise[6];
    char dhuhr[6];
    char asr[6];
    char maghrib[6];
    char isha[6];
    time_t fajr_t;
    time_t sunrise_t;
    time_t dhuhr_t;
    time_t asr_t;
    time_t maghrib_t;
    time_t isha_t;
} AdhanSchedule;

/* Calculate today's prayer schedule */
AdhanSchedule adhan_calculate_today(double lat, double lon, AdhanMethod method);

/* Get the next prayer name (Indonesian) */
const char *adhan_next_prayer_name(const AdhanSchedule *s);

/* Get the next prayer time_t */
time_t adhan_next_prayer_time(const AdhanSchedule *s);

/* Get display name for a calculation method */
const char *adhan_method_name(AdhanMethod method);
