#include "window.h"

struct _AdhanWindow {
  AdwApplicationWindow parent_instance;
};

G_DEFINE_TYPE(AdhanWindow, adhan_window, ADW_TYPE_APPLICATION_WINDOW)

static void
adhan_window_class_init(AdhanWindowClass *klass)
{
  GtkWidgetClass *widget_class = GTK_WIDGET_CLASS(klass);

  gtk_widget_class_set_template_from_resource(widget_class,
    "/com/github/abdasis/Adhan/window.ui");
}

static void
adhan_window_init(AdhanWindow *self)
{
  gtk_widget_init_template(GTK_WIDGET(self));
}
