project('slay',
  'cpp', version:
  '0.2', default_options: [
  'cpp_std=c++20',
  'warning_level=3',
] )

add_project_arguments(
    '-Wno-missing-field-initializers',
    language: 'cpp'
)

sdl_dep = dependency('sdl3', required: true)
sdl_ttf_dep = dependency('sdl3_ttf', required: true)

clay_sp = subproject('clay')
clay_dep = clay_sp.get_variable('clay_dep')

slay_inc = include_directories('include')
slay_src_inc = include_directories('src')
slay_files = files(
  'src/app.cpp',
  'src/core/arena.cpp',
  'src/layout/layout_engine.cpp',
  'src/platform/platform.cpp',
  'src/render/sdl_render.cpp',
  'src/text/font_manager.cpp',
  'src/ui/elements.cpp',
)

slay_lib = static_library('slay', slay_files, include_directories: [slay_inc, slay_src_inc], dependencies: [sdl_dep, sdl_ttf_dep, clay_dep])

slay_dep = declare_dependency(
  link_with: slay_lib,
  include_directories: slay_inc,
  dependencies: [
    sdl_dep,
    sdl_ttf_dep,
    clay_dep,
  ],
)

subdir('examples/hello_slay')
subdir('tests')
