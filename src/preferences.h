#pragma once

#include <adwaita.h>

G_BEGIN_DECLS

#define ADHAN_TYPE_PREFERENCES (adhan_preferences_get_type())

G_DECLARE_FINAL_TYPE(AdhanPreferences, adhan_preferences, ADHAN, PREFERENCES, AdwPreferencesDialog)

AdhanPreferences *adhan_preferences_new(void);

G_END_DECLS
