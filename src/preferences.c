#include "preferences.h"
#include "core/prayer_times.h"
#include "core/location.h"

struct _AdhanPreferences {
    AdwPreferencesDialog parent_instance;

    /* Widgets */
    AdwComboRow *combo_method;
    AdwActionRow *row_current_city;
    GtkSearchEntry *search_entry;
    GtkListBox *city_listbox;

    /* State */
    GSettings *settings;
};

G_DEFINE_TYPE(AdhanPreferences, adhan_preferences, ADW_TYPE_PREFERENCES_DIALOG)

static void
update_current_city_label(AdhanPreferences *self)
{
    g_autofree char *city = g_settings_get_string(self->settings, "city-name");
    g_autofree char *country = g_settings_get_string(self->settings, "country-name");

    g_autofree char *subtitle = g_strdup_printf("%s, %s", city, country);
    adw_action_row_set_subtitle(self->row_current_city, subtitle);
}

static void
on_city_row_activated(GtkListBox    *listbox G_GNUC_UNUSED,
                      GtkListBoxRow *row,
                      gpointer       user_data)
{
    AdhanPreferences *self = ADHAN_PREFERENCES(user_data);

    int city_id = GPOINTER_TO_INT(g_object_get_data(G_OBJECT(row), "city-id"));
    const char *name = g_object_get_data(G_OBJECT(row), "city-name");
    const char *country = g_object_get_data(G_OBJECT(row), "city-country");
    double lat = *(double *)g_object_get_data(G_OBJECT(row), "city-lat");
    double lon = *(double *)g_object_get_data(G_OBJECT(row), "city-lon");

    g_settings_set_int(self->settings, "city-id", city_id);
    g_settings_set_string(self->settings, "city-name", name);
    g_settings_set_string(self->settings, "country-name", country);
    g_settings_set_double(self->settings, "latitude", lat);
    g_settings_set_double(self->settings, "longitude", lon);

    update_current_city_label(self);

    /* Clear search */
    gtk_editable_set_text(GTK_EDITABLE(self->search_entry), "");
}

static void
clear_city_listbox(GtkListBox *listbox)
{
    GtkWidget *child;
    while ((child = gtk_widget_get_first_child(GTK_WIDGET(listbox))) != NULL)
        gtk_list_box_remove(listbox, child);
}

static void
on_search_changed(GtkSearchEntry *entry, gpointer user_data)
{
    AdhanPreferences *self = ADHAN_PREFERENCES(user_data);
    const char *query = gtk_editable_get_text(GTK_EDITABLE(entry));

    clear_city_listbox(self->city_listbox);

    if (!query || strlen(query) < 2)
        return;

    AdhanCity results[10];
    int count = adhan_location_search(query, results, 10);

    for (int i = 0; i < count; i++) {
        AdhanCity *city = &results[i];

        GtkWidget *row = gtk_list_box_row_new();
        GtkWidget *box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 12);
        gtk_widget_set_margin_start(box, 12);
        gtk_widget_set_margin_end(box, 12);
        gtk_widget_set_margin_top(box, 10);
        gtk_widget_set_margin_bottom(box, 10);

        GtkWidget *icon = gtk_image_new_from_icon_name("mark-location-symbolic");
        gtk_image_set_pixel_size(GTK_IMAGE(icon), 16);
        gtk_widget_add_css_class(icon, "city-search-icon");

        GtkWidget *label_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 2);
        gtk_widget_set_hexpand(label_box, TRUE);

        char *title = g_strdup_printf("%s", city->name);
        GtkWidget *name_label = gtk_label_new(title);
        gtk_label_set_xalign(GTK_LABEL(name_label), 0);
        gtk_widget_add_css_class(name_label, "city-search-name");
        g_free(title);

        GtkWidget *country_label = gtk_label_new(city->country);
        gtk_label_set_xalign(GTK_LABEL(country_label), 0);
        gtk_widget_add_css_class(country_label, "city-search-country");

        gtk_box_append(GTK_BOX(label_box), name_label);
        gtk_box_append(GTK_BOX(label_box), country_label);

        GtkWidget *arrow = gtk_image_new_from_icon_name("go-next-symbolic");
        gtk_image_set_pixel_size(GTK_IMAGE(arrow), 16);
        gtk_widget_add_css_class(arrow, "city-search-arrow");

        gtk_box_append(GTK_BOX(box), icon);
        gtk_box_append(GTK_BOX(box), label_box);
        gtk_box_append(GTK_BOX(box), arrow);

        gtk_list_box_row_set_child(GTK_LIST_BOX_ROW(row), box);

        /* Store city data on the row */
        g_object_set_data(G_OBJECT(row), "city-id", GINT_TO_POINTER(city->id));
        g_object_set_data_full(G_OBJECT(row), "city-name", g_strdup(city->name), g_free);
        g_object_set_data_full(G_OBJECT(row), "city-country", g_strdup(city->country), g_free);

        double *lat = g_new(double, 1);
        double *lon = g_new(double, 1);
        *lat = city->latitude;
        *lon = city->longitude;
        g_object_set_data_full(G_OBJECT(row), "city-lat", lat, g_free);
        g_object_set_data_full(G_OBJECT(row), "city-lon", lon, g_free);

        gtk_list_box_append(self->city_listbox, row);
    }
}

static void
on_method_changed(AdwComboRow *combo, GParamSpec *pspec G_GNUC_UNUSED, gpointer user_data)
{
    AdhanPreferences *self = ADHAN_PREFERENCES(user_data);
    int selected = (int)adw_combo_row_get_selected(combo);
    g_settings_set_int(self->settings, "calculation-method", selected);
}

static void
adhan_preferences_dispose(GObject *object)
{
    AdhanPreferences *self = ADHAN_PREFERENCES(object);

    g_clear_object(&self->settings);

    G_OBJECT_CLASS(adhan_preferences_parent_class)->dispose(object);
}

static void
adhan_preferences_class_init(AdhanPreferencesClass *klass)
{
    GtkWidgetClass *widget_class = GTK_WIDGET_CLASS(klass);
    GObjectClass *object_class = G_OBJECT_CLASS(klass);

    object_class->dispose = adhan_preferences_dispose;

    gtk_widget_class_set_template_from_resource(widget_class,
        "/com/github/abdasis/Adhan/preferences.ui");

    gtk_widget_class_bind_template_child(widget_class, AdhanPreferences, combo_method);
    gtk_widget_class_bind_template_child(widget_class, AdhanPreferences, row_current_city);
    gtk_widget_class_bind_template_child(widget_class, AdhanPreferences, search_entry);
    gtk_widget_class_bind_template_child(widget_class, AdhanPreferences, city_listbox);
}

static void
adhan_preferences_init(AdhanPreferences *self)
{
    gtk_widget_init_template(GTK_WIDGET(self));

    self->settings = g_settings_new("com.github.abdasis.Adhan");

    /* Set combo to current method */
    int method = g_settings_get_int(self->settings, "calculation-method");
    adw_combo_row_set_selected(self->combo_method, (guint)method);

    /* Display current city */
    update_current_city_label(self);

    /* Connect signals */
    g_signal_connect(self->combo_method, "notify::selected",
                     G_CALLBACK(on_method_changed), self);
    g_signal_connect(self->search_entry, "search-changed",
                     G_CALLBACK(on_search_changed), self);
    g_signal_connect(self->city_listbox, "row-activated",
                     G_CALLBACK(on_city_row_activated), self);
}

AdhanPreferences *
adhan_preferences_new(void)
{
    return g_object_new(ADHAN_TYPE_PREFERENCES, NULL);
}
