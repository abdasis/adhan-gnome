#include "window.h"
#include "config.h"
#include "preferences.h"
#include "core/prayer_times.h"
#include "core/location.h"

#include <stdio.h>
#include <time.h>

struct _AdhanWindow {
  AdwApplicationWindow parent_instance;

  /* Banner widgets */
  GtkLabel *banner_prayer_name;
  GtkLabel *banner_prayer_time;
  GtkLabel *banner_countdown;
  GtkLabel *banner_date;
  GtkLabel *banner_location;
  GtkPicture *banner_picture;

  /* Prayer time labels */
  GtkLabel *label_fajr_time;
  GtkLabel *label_sunrise_time;
  GtkLabel *label_dhuhr_time;
  GtkLabel *label_asr_time;
  GtkLabel *label_maghrib_time;
  GtkLabel *label_isha_time;

  /* Prayer name labels (for active highlighting) */
  GtkLabel *label_fajr_name;
  GtkLabel *label_sunrise_name;
  GtkLabel *label_dhuhr_name;
  GtkLabel *label_asr_name;
  GtkLabel *label_maghrib_name;
  GtkLabel *label_isha_name;

  /* Prayer list rows (for active styling) */
  GtkListBoxRow *row_fajr;
  GtkListBoxRow *row_sunrise;
  GtkListBoxRow *row_dhuhr;
  GtkListBoxRow *row_asr;
  GtkListBoxRow *row_maghrib;
  GtkListBoxRow *row_isha;

  /* Preferences button */
  GtkButton *btn_preferences;

  /* State */
  GSettings *settings;
  AdhanSchedule schedule;
  guint countdown_timer_id;
};

G_DEFINE_TYPE(AdhanWindow, adhan_window, ADW_TYPE_APPLICATION_WINDOW)

static const char *
get_banner_image_for_prayer(const char *prayer_name)
{
    if (g_strcmp0(prayer_name, "Subuh") == 0)
        return "resource:///com/github/abdasis/Adhan/images/subuh-bg.png";
    if (g_strcmp0(prayer_name, "Dzuhur") == 0)
        return "resource:///com/github/abdasis/Adhan/images/dzuhur-bg.png";
    if (g_strcmp0(prayer_name, "Ashar") == 0)
        return "resource:///com/github/abdasis/Adhan/images/ashar-bg.png";
    if (g_strcmp0(prayer_name, "Magrib") == 0)
        return "resource:///com/github/abdasis/Adhan/images/magrib-bg.png";
    if (g_strcmp0(prayer_name, "Isya") == 0)
        return "resource:///com/github/abdasis/Adhan/images/isya-bg.png";

    /* Terbit / default → subuh bg */
    return "resource:///com/github/abdasis/Adhan/images/subuh-bg.png";
}

static void
clear_active_styles(AdhanWindow *self)
{
    /* Remove active styles from all prayer name/time labels */
    GtkLabel *names[] = {
        self->label_fajr_name, self->label_sunrise_name,
        self->label_dhuhr_name, self->label_asr_name,
        self->label_maghrib_name, self->label_isha_name,
    };
    GtkLabel *times[] = {
        self->label_fajr_time, self->label_sunrise_time,
        self->label_dhuhr_time, self->label_asr_time,
        self->label_maghrib_time, self->label_isha_time,
    };

    for (int i = 0; i < 6; i++) {
        gtk_widget_remove_css_class(GTK_WIDGET(names[i]), "prayer-name-active");
        gtk_widget_remove_css_class(GTK_WIDGET(times[i]), "prayer-time-active");
    }
}

static void
highlight_next_prayer(AdhanWindow *self, const char *prayer_name)
{
    clear_active_styles(self);

    GtkLabel *name_label = NULL;
    GtkLabel *time_label = NULL;

    if (g_strcmp0(prayer_name, "Subuh") == 0) {
        name_label = self->label_fajr_name;
        time_label = self->label_fajr_time;
    } else if (g_strcmp0(prayer_name, "Terbit") == 0) {
        name_label = self->label_sunrise_name;
        time_label = self->label_sunrise_time;
    } else if (g_strcmp0(prayer_name, "Dzuhur") == 0) {
        name_label = self->label_dhuhr_name;
        time_label = self->label_dhuhr_time;
    } else if (g_strcmp0(prayer_name, "Ashar") == 0) {
        name_label = self->label_asr_name;
        time_label = self->label_asr_time;
    } else if (g_strcmp0(prayer_name, "Magrib") == 0) {
        name_label = self->label_maghrib_name;
        time_label = self->label_maghrib_time;
    } else if (g_strcmp0(prayer_name, "Isya") == 0) {
        name_label = self->label_isha_name;
        time_label = self->label_isha_time;
    }

    if (name_label)
        gtk_widget_add_css_class(GTK_WIDGET(name_label), "prayer-name-active");
    if (time_label)
        gtk_widget_add_css_class(GTK_WIDGET(time_label), "prayer-time-active");
}

static gboolean
update_countdown(gpointer user_data)
{
    AdhanWindow *self = ADHAN_WINDOW(user_data);

    time_t next_t = adhan_next_prayer_time(&self->schedule);
    const char *next_name = adhan_next_prayer_name(&self->schedule);

    if (next_t == 0) {
        gtk_label_set_text(self->banner_countdown, "Semua shalat telah lewat");
        gtk_label_set_text(self->banner_prayer_name, "Subuh");
        gtk_label_set_text(self->banner_prayer_time, self->schedule.fajr);
        return G_SOURCE_CONTINUE;
    }

    time_t now = time(NULL);
    long diff = (long)(next_t - now);
    if (diff < 0) diff = 0;

    int hours   = (int)(diff / 3600);
    int minutes = (int)((diff % 3600) / 60);
    int seconds = (int)(diff % 60);

    char countdown_text[64];
    snprintf(countdown_text, sizeof(countdown_text),
             "Waktu tersisa %02d:%02d:%02d", hours, minutes, seconds);

    gtk_label_set_text(self->banner_countdown, countdown_text);
    gtk_label_set_text(self->banner_prayer_name, next_name);

    /* Update banner prayer time to next prayer's time */
    time_t pt = next_t;
    struct tm *tm = localtime(&pt);
    char time_str[6];
    snprintf(time_str, sizeof(time_str), "%02d:%02d", tm->tm_hour, tm->tm_min);
    gtk_label_set_text(self->banner_prayer_time, time_str);

    /* Update banner image and highlight */
    GFile *img = g_file_new_for_uri(get_banner_image_for_prayer(next_name));
    gtk_picture_set_file(self->banner_picture, img);
    g_object_unref(img);

    highlight_next_prayer(self, next_name);

    return G_SOURCE_CONTINUE;
}

static void
populate_schedule(AdhanWindow *self)
{
    double lat = g_settings_get_double(self->settings, "latitude");
    double lon = g_settings_get_double(self->settings, "longitude");
    int method_int = g_settings_get_int(self->settings, "calculation-method");
    AdhanMethod method = (AdhanMethod)method_int;
    g_autofree char *city_name = g_settings_get_string(self->settings, "city-name");
    g_autofree char *country_name = g_settings_get_string(self->settings, "country-name");

    self->schedule = adhan_calculate_today(lat, lon, method);

    /* Populate prayer time labels */
    gtk_label_set_text(self->label_fajr_time,    self->schedule.fajr);
    gtk_label_set_text(self->label_sunrise_time,  self->schedule.sunrise);
    gtk_label_set_text(self->label_dhuhr_time,    self->schedule.dhuhr);
    gtk_label_set_text(self->label_asr_time,      self->schedule.asr);
    gtk_label_set_text(self->label_maghrib_time,  self->schedule.maghrib);
    gtk_label_set_text(self->label_isha_time,     self->schedule.isha);

    /* Populate banner date */
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    const char *days[] = {"Minggu", "Senin", "Selasa", "Rabu", "Kamis", "Jumat", "Sabtu"};
    const char *months[] = {"Januari", "Februari", "Maret", "April", "Mei", "Juni",
                            "Juli", "Agustus", "September", "Oktober", "November", "Desember"};

    char date_str[64];
    snprintf(date_str, sizeof(date_str), "%s, %d %s %d",
             days[tm->tm_wday], tm->tm_mday, months[tm->tm_mon], 1900 + tm->tm_year);
    gtk_label_set_text(self->banner_date, date_str);

    /* Populate banner location */
    char location_str[256];
    snprintf(location_str, sizeof(location_str), "%s, %s", city_name, country_name);
    gtk_label_set_text(self->banner_location, location_str);

    /* Start countdown timer (update every second) */
    update_countdown(self);
    self->countdown_timer_id = g_timeout_add(1000, update_countdown, self);
}

static void
on_settings_changed(GSettings          *settings   G_GNUC_UNUSED,
                    const gchar        *key        G_GNUC_UNUSED,
                    gpointer            user_data)
{
    AdhanWindow *self = ADHAN_WINDOW(user_data);

    /* Stop existing countdown */
    if (self->countdown_timer_id > 0) {
        g_source_remove(self->countdown_timer_id);
        self->countdown_timer_id = 0;
    }

    /* Recalculate and refresh */
    populate_schedule(self);
}

static void
on_preferences_clicked(GtkButton *button G_GNUC_UNUSED, gpointer user_data)
{
    AdhanWindow *self = ADHAN_WINDOW(user_data);
    AdhanPreferences *prefs = adhan_preferences_new();
    adw_dialog_present(ADW_DIALOG(prefs), GTK_WIDGET(self));
}

static void
adhan_window_dispose(GObject *object)
{
    AdhanWindow *self = ADHAN_WINDOW(object);

    if (self->countdown_timer_id > 0) {
        g_source_remove(self->countdown_timer_id);
        self->countdown_timer_id = 0;
    }

    g_clear_object(&self->settings);
    adhan_location_close();

    G_OBJECT_CLASS(adhan_window_parent_class)->dispose(object);
}

static void
adhan_window_class_init(AdhanWindowClass *klass)
{
    GtkWidgetClass *widget_class = GTK_WIDGET_CLASS(klass);
    GObjectClass *object_class = G_OBJECT_CLASS(klass);

    object_class->dispose = adhan_window_dispose;

    gtk_widget_class_set_template_from_resource(widget_class,
        "/com/github/abdasis/Adhan/window.ui");

    /* Bind template children */
    gtk_widget_class_bind_template_child(widget_class, AdhanWindow, banner_prayer_name);
    gtk_widget_class_bind_template_child(widget_class, AdhanWindow, banner_prayer_time);
    gtk_widget_class_bind_template_child(widget_class, AdhanWindow, banner_countdown);
    gtk_widget_class_bind_template_child(widget_class, AdhanWindow, banner_date);
    gtk_widget_class_bind_template_child(widget_class, AdhanWindow, banner_location);
    gtk_widget_class_bind_template_child(widget_class, AdhanWindow, banner_picture);

    gtk_widget_class_bind_template_child(widget_class, AdhanWindow, label_fajr_time);
    gtk_widget_class_bind_template_child(widget_class, AdhanWindow, label_sunrise_time);
    gtk_widget_class_bind_template_child(widget_class, AdhanWindow, label_dhuhr_time);
    gtk_widget_class_bind_template_child(widget_class, AdhanWindow, label_asr_time);
    gtk_widget_class_bind_template_child(widget_class, AdhanWindow, label_maghrib_time);
    gtk_widget_class_bind_template_child(widget_class, AdhanWindow, label_isha_time);

    gtk_widget_class_bind_template_child(widget_class, AdhanWindow, label_fajr_name);
    gtk_widget_class_bind_template_child(widget_class, AdhanWindow, label_sunrise_name);
    gtk_widget_class_bind_template_child(widget_class, AdhanWindow, label_dhuhr_name);
    gtk_widget_class_bind_template_child(widget_class, AdhanWindow, label_asr_name);
    gtk_widget_class_bind_template_child(widget_class, AdhanWindow, label_maghrib_name);
    gtk_widget_class_bind_template_child(widget_class, AdhanWindow, label_isha_name);

    gtk_widget_class_bind_template_child(widget_class, AdhanWindow, btn_preferences);

    gtk_widget_class_bind_template_child(widget_class, AdhanWindow, row_fajr);
    gtk_widget_class_bind_template_child(widget_class, AdhanWindow, row_sunrise);
    gtk_widget_class_bind_template_child(widget_class, AdhanWindow, row_dhuhr);
    gtk_widget_class_bind_template_child(widget_class, AdhanWindow, row_asr);
    gtk_widget_class_bind_template_child(widget_class, AdhanWindow, row_maghrib);
    gtk_widget_class_bind_template_child(widget_class, AdhanWindow, row_isha);
}

static void
adhan_window_init(AdhanWindow *self)
{
    self->countdown_timer_id = 0;

    gtk_widget_init_template(GTK_WIDGET(self));

    /* Init GSettings */
    self->settings = g_settings_new("com.github.abdasis.Adhan");

    /* Init location database */
    adhan_location_init(CITIES_DB_PATH);

    /* Connect preferences button */
    g_signal_connect(self->btn_preferences, "clicked",
                     G_CALLBACK(on_preferences_clicked), self);

    /* Connect GSettings changed signals */
    g_signal_connect(self->settings, "changed::city-id",
                     G_CALLBACK(on_settings_changed), self);
    g_signal_connect(self->settings, "changed::calculation-method",
                     G_CALLBACK(on_settings_changed), self);

    populate_schedule(self);
}
