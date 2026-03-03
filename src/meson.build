blueprints = custom_target('blueprints',
  input: files('window.blp'),
  output: '.',
  command: [
    find_program('blueprint-compiler'),
    'batch-compile',
    '@OUTPUT@',
    '@CURRENT_SOURCE_DIR@',
    '@INPUT@',
  ],
)

adhan_resources = gnome.compile_resources('adhan-resources',
  '../resources/adhan.gresource.xml',
  dependencies: blueprints,
  c_name: 'adhan',
)

adhan_sources = files(
  'main.c',
  'application.c',
  'window.c',
)

executable('adhan',
  adhan_sources,
  adhan_resources,
  dependencies: [gtk_dep, adw_dep],
  install: true,
)
