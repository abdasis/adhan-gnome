subdir('ui')

adhan_resources = gnome.compile_resources('adhan-resources',
  '../resources/adhan.gresource.xml',
  dependencies: blueprints,
  source_dir: 'ui',
  c_name: 'adhan',
)

conf_data = configuration_data()
conf_data.set_quoted('SCHEMA_DIR', meson.project_build_root() / 'data')
conf_data.set_quoted('CITIES_DB_PATH', meson.project_source_root() / 'data' / 'cities.db')

configure_file(
  output: 'config.h',
  configuration: conf_data,
)

adhan_sources = files(
  'main.c',
  'application.c',
  'window.c',
  'preferences.c',
  'core/prayer_times.c',
  'core/location.c',
)

executable('adhan',
  adhan_sources,
  adhan_resources,
  dependencies: [gtk_dep, adw_dep, adhan_dep, sqlite_dep, math_dep],
  install: true,
)
