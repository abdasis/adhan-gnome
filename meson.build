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
sqlite_dep = dependency('sqlite3')
math_dep = meson.get_compiler('c').find_library('m')

adhan_subproj = subproject('adhan-lib')
adhan_dep = adhan_subproj.get_variable('adhan_dep')

subdir('src')
subdir('data')
