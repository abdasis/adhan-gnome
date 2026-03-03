#include "prayer_times.h"

#include <stdio.h>
#include <string.h>
#include <coordinates.h>
#include <calculation_parameters.h>
#include <data_components.h>
#include <prayer_times.h>  /* library's prayer_times.h from adhan-lib */
#include <prayer.h>

/* Map AdhanMethod → library calculation_method enum */
static calculation_method
method_to_lib(AdhanMethod method)
{
    switch (method) {
    case ADHAN_METHOD_MUSLIM_WORLD_LEAGUE:  return MUSLIM_WORLD_LEAGUE;
    case ADHAN_METHOD_EGYPTIAN:             return EGYPTIAN;
    case ADHAN_METHOD_KARACHI:              return KARACHI;
    case ADHAN_METHOD_UMM_AL_QURA:         return UMM_AL_QURA;
    case ADHAN_METHOD_GULF:                 return GULF;
    case ADHAN_METHOD_MOON_SIGHTING_COMMITTEE: return MOON_SIGHTING_COMMITTEE;
    case ADHAN_METHOD_NORTH_AMERICA:        return NORTH_AMERICA;
    case ADHAN_METHOD_KUWAIT:               return KUWAIT;
    case ADHAN_METHOD_QATAR:                return QATAR;
    case ADHAN_METHOD_KEMENAG:              return OTHER;
    default:                                return MUSLIM_WORLD_LEAGUE;
    }
}

static void
format_time(char buf[6], time_t t)
{
    struct tm *tm = localtime(&t);
    if (tm)
        snprintf(buf, 6, "%02d:%02d", tm->tm_hour, tm->tm_min);
    else
        snprintf(buf, 6, "--:--");
}

/* Get system timezone offset in hours */
static int
get_tz_offset_hours(void)
{
    time_t now = time(NULL);
    struct tm *local = localtime(&now);
    return (int)(local->tm_gmtoff / 3600);
}

AdhanSchedule
adhan_calculate_today(double lat, double lon, AdhanMethod method)
{
    AdhanSchedule s;
    memset(&s, 0, sizeof(s));

    coordinates_t coords;
    new_coordinates(&coords, lat, lon);

    time_t now = time(NULL);
    date_components_t date = from_time_t(now);

    calculation_parameters_t params;

    if (method == ADHAN_METHOD_KEMENAG) {
        /* Kemenag RI: Fajr 20°, Isha 18° */
        params = new_calculation_parameters3(20.0, 18.0, OTHER);
    } else {
        params = getParameters(method_to_lib(method));
    }

    params.madhab = SHAFI;

    int tz = get_tz_offset_hours();
    time_t resolved = resolve_time(&date);
    prayer_times_t pt = new_prayer_times_with_tz(&coords, resolved, &params, tz);

    s.fajr_t    = pt.fajr;
    s.sunrise_t = pt.sunrise;
    s.dhuhr_t   = pt.dhuhr;
    s.asr_t     = pt.asr;
    s.maghrib_t = pt.maghrib;
    s.isha_t    = pt.isha;

    format_time(s.fajr,    s.fajr_t);
    format_time(s.sunrise, s.sunrise_t);
    format_time(s.dhuhr,   s.dhuhr_t);
    format_time(s.asr,     s.asr_t);
    format_time(s.maghrib, s.maghrib_t);
    format_time(s.isha,    s.isha_t);

    return s;
}

const char *
adhan_next_prayer_name(const AdhanSchedule *s)
{
    time_t now = time(NULL);

    if (now < s->fajr_t)    return "Subuh";
    if (now < s->sunrise_t) return "Terbit";
    if (now < s->dhuhr_t)   return "Dzuhur";
    if (now < s->asr_t)     return "Ashar";
    if (now < s->maghrib_t) return "Magrib";
    if (now < s->isha_t)    return "Isya";

    return "Subuh";  /* After Isha → next day's Fajr */
}

time_t
adhan_next_prayer_time(const AdhanSchedule *s)
{
    time_t now = time(NULL);

    if (now < s->fajr_t)    return s->fajr_t;
    if (now < s->sunrise_t) return s->sunrise_t;
    if (now < s->dhuhr_t)   return s->dhuhr_t;
    if (now < s->asr_t)     return s->asr_t;
    if (now < s->maghrib_t) return s->maghrib_t;
    if (now < s->isha_t)    return s->isha_t;

    return 0;  /* All prayers passed today */
}

const char *
adhan_method_name(AdhanMethod method)
{
    switch (method) {
    case ADHAN_METHOD_MUSLIM_WORLD_LEAGUE:  return "Muslim World League";
    case ADHAN_METHOD_EGYPTIAN:             return "Egyptian";
    case ADHAN_METHOD_KARACHI:              return "Karachi";
    case ADHAN_METHOD_UMM_AL_QURA:         return "Umm Al-Qura";
    case ADHAN_METHOD_GULF:                 return "Gulf";
    case ADHAN_METHOD_MOON_SIGHTING_COMMITTEE: return "Moon Sighting Committee";
    case ADHAN_METHOD_NORTH_AMERICA:        return "ISNA (North America)";
    case ADHAN_METHOD_KUWAIT:               return "Kuwait";
    case ADHAN_METHOD_QATAR:                return "Qatar";
    case ADHAN_METHOD_KEMENAG:              return "Kemenag RI";
    default:                                return "Unknown";
    }
}
