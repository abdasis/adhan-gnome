project('adhan-lib', 'c',
  version: '1.0.0',
  default_options: ['c_std=gnu11'],
)

math_dep = meson.get_compiler('c').find_library('m')

adhan_lib_sources = files(
  'src/astronomical.c',
  'src/calculation_parameters.c',
  'src/calendrical_helper.c',
  'src/data_components.c',
  'src/prayer_times.c',
  'src/solar_coordinates.c',
  'src/solar_time.c',
)

adhan_lib_inc = include_directories('src/include')

adhan_lib = static_library('adhan',
  adhan_lib_sources,
  include_directories: adhan_lib_inc,
  dependencies: [math_dep],
)

adhan_dep = declare_dependency(
  link_with: adhan_lib,
  include_directories: adhan_lib_inc,
  dependencies: [math_dep],
)
