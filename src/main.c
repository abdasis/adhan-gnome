#include "application.h"
#include "config.h"

int
main(int argc, char *argv[])
{
  /* Set schema directory for uninstalled (development) runs */
  if (g_getenv("GSETTINGS_SCHEMA_DIR") == NULL)
    g_setenv("GSETTINGS_SCHEMA_DIR", SCHEMA_DIR, FALSE);

  g_autoptr(AdhanApplication) app = NULL;

  app = adhan_application_new();

  return g_application_run(G_APPLICATION(app), argc, argv);
}
