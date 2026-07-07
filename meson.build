
project(
    'Template',
    'cpp',
    version: '0.1.0',
    default_options: ['cpp_std=c++20'],
)



src = [
    'src/main.cpp',
    'src/framework/Game.cpp',
    'src/framework/ECS.cpp',
]

incdir = include_directories('include')
libdir = meson.current_source_dir() / 'lib'

linkWith = []
nameSuffix = []
linkArgs = []
deps = []
incdirs = [incdir]

if host_machine.system() == 'emscripten'

raylib_dep = declare_dependency(
    include_directories: '../vendor/raylib/include_web',
    link_args: '../vendor/raylib/lib/libraylib.web.a',
)

box2d_dep = declare_dependency(
    include_directories: '../vendor/box2d/include',
    link_args: '../vendor/box2d/lib/libbox2d.web.a',
)

linkArgs += ['-s', 'USE_GLFW=3', '-s', 'ASYNCIFY', '--shell-file', '../src/shell.html', '-DPLATFORM_WEB', '--preload-file', '../resources']
nameSuffix = 'html'
incdirs += ['../vendor/emscripten/include_web']


else

raylib_dep = declare_dependency(
    include_directories: '../vendor/raylib/include_desktop',
    link_args: '../vendor/raylib/lib/libraylib.a',
)

box2d_dep = declare_dependency(
    include_directories: '../vendor/box2d/include',
    link_args: '../vendor/box2d/lib/libbox2d.a',
)

deps += [dependency('x11', required: true)]

endif

deps += [raylib_dep, box2d_dep]

executable(
    'game',
    src,
    include_directories: incdirs,
    dependencies: deps,
    link_args: linkArgs,
    name_suffix: nameSuffix
)
