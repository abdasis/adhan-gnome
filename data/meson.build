install_data(
  'com.github.abdasis.Adhan.desktop.in',
  rename: 'com.github.abdasis.Adhan.desktop',
  install_dir: get_option('datadir') / 'applications',
)

install_data(
  'com.github.abdasis.Adhan.metainfo.xml.in',
  rename: 'com.github.abdasis.Adhan.metainfo.xml',
  install_dir: get_option('datadir') / 'metainfo',
)

install_data(
  'cities.db',
  install_dir: get_option('datadir') / 'adhan',
)

install_data(
  'com.github.abdasis.Adhan.gschema.xml',
  install_dir: get_option('datadir') / 'glib-2.0' / 'schemas',
)

gnome.compile_schemas(depend_files: files('com.github.abdasis.Adhan.gschema.xml'))
