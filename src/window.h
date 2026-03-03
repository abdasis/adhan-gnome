#pragma once

#include <adwaita.h>

G_BEGIN_DECLS

#define ADHAN_TYPE_WINDOW (adhan_window_get_type())

G_DECLARE_FINAL_TYPE(AdhanWindow, adhan_window, ADHAN, WINDOW, AdwApplicationWindow)

G_END_DECLS
