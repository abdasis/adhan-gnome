#include "application.h"
#include "window.h"

struct _AdhanApplication {
  AdwApplication parent_instance;
};

G_DEFINE_TYPE(AdhanApplication, adhan_application, ADW_TYPE_APPLICATION)

static void
adhan_application_activate(GApplication *app)
{
  GtkWindow *window;

  window = gtk_application_get_active_window(GTK_APPLICATION(app));
  if (window == NULL)
    window = g_object_new(ADHAN_TYPE_WINDOW,
                          "application", app,
                          NULL);

  gtk_window_present(window);
}

static void
adhan_application_class_init(AdhanApplicationClass *klass)
{
  GApplicationClass *app_class = G_APPLICATION_CLASS(klass);

  app_class->activate = adhan_application_activate;
}

static void
adhan_application_init(AdhanApplication *self)
{
}

AdhanApplication *
adhan_application_new(void)
{
  return g_object_new(ADHAN_TYPE_APPLICATION,
                      "application-id", "com.github.abdasis.Adhan",
                      "flags", G_APPLICATION_DEFAULT_FLAGS,
                      NULL);
}
