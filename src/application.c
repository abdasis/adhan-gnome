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
adhan_application_startup(GApplication *app)
{
  G_APPLICATION_CLASS(adhan_application_parent_class)->startup(app);

  GtkCssProvider *css_provider = gtk_css_provider_new();
  gtk_css_provider_load_from_resource(css_provider,
    "/com/github/abdasis/Adhan/style.css");
  gtk_style_context_add_provider_for_display(
    gdk_display_get_default(),
    GTK_STYLE_PROVIDER(css_provider),
    GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
}

static void
adhan_application_class_init(AdhanApplicationClass *klass)
{
  GApplicationClass *app_class = G_APPLICATION_CLASS(klass);

  app_class->activate = adhan_application_activate;
  app_class->startup = adhan_application_startup;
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
