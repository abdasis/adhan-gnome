#include "application.h"

int
main(int argc, char *argv[])
{
  g_autoptr(AdhanApplication) app = NULL;

  app = adhan_application_new();

  return g_application_run(G_APPLICATION(app), argc, argv);
}
