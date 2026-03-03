project('adhan', 'c',
  version: '0.1.0',
  meson_version: '>= 0.62',
  default_options: [
    'warning_level=2',
    'c_std=gnu11',
  ],
)

gnome = import('gnome')

gtk_dep = dependency('gtk4')
adw_dep = dependency('libadwaita-1', version: '>= 1.4')

subdir('src')
subdir('data')
