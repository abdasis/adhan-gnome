#pragma once

#include <adwaita.h>

G_BEGIN_DECLS

#define ADHAN_TYPE_APPLICATION (adhan_application_get_type())

G_DECLARE_FINAL_TYPE(AdhanApplication, adhan_application, ADHAN, APPLICATION, AdwApplication)

AdhanApplication *adhan_application_new(void);

G_END_DECLS
