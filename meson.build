
project(
    'Template',
    'cpp',
    version: '0.1.0',
    default_options: ['cpp_std=c++20'],
)



src = [
    'src/main.cpp',
]

incdir = include_directories('include')
libdir = meson.current_source_dir() / 'lib'

linkWith = []
nameSuffix = []
linkArgs = []
deps = []

if host_machine.system() == 'emscripten'

raylib_dep = declare_dependency(
    include_directories: '../vendor/raylib/include_web',
    link_args: '../vendor/raylib/lib/libraylib.web.a',
)

linkArgs += ['-s', 'USE_GLFW=3', '-s', 'ASYNCIFY', '--shell-file', '../src/shell.html', '-DPLATFORM_WEB', '--preload-file', '../resources']
nameSuffix = 'html'


else

raylib_dep = declare_dependency(
    include_directories: '../vendor/raylib/include_desktop',
    link_args: '../vendor/raylib/lib/libraylib.a',
)

deps += [dependency('x11', required: true)]

endif

deps += [raylib_dep]

executable(
    'game',
    src,
    include_directories: [incdir],
    dependencies: deps,
    link_args: linkArgs,
    name_suffix: nameSuffix
)
