project('matrix-qt-rust-client', 'cpp', 'rust',
  version : '0.1.0',
  default_options : ['warning_level=3', 'cpp_std=c++17'])

qt6 = dependency('qt6', modules : ['Core', 'Gui', 'Widgets'], required : true)

qt6_rcc = find_program('qt6_rcc', required : true)
qt_resources = custom_target('qt-resources',
  input : 'src/resources.qrc',
  output : 'qrc_resources.cpp',
  command : [qt6_rcc, '-o', '@OUTPUT@', '@INPUT@'])

# Build Rust library with Cargo
cargo_build = custom_target('cargo-build',
    input: 'src/rust_lib/Cargo.toml',
    output: ['librust_lib.a', 'rust_lib.h'],
    command: ['cargo', 'cbuild', '--destdir', '@OUTDIR@', '--prefix', ''],
    build_by_default: true,
    install: true,
    install_dir: get_option('libdir')
)
rust_lib_dep = declare_dependency(
    link_with: cargo_build[0],
    include_directories: meson.current_build_dir()
)


executable('matrix-client',
  'src/main.cpp',
  'src/mainwindow.cpp',
  'src/matrix/client.cpp',
  'src/ui/messagewidget.cpp',
  'src/ui/logindialog.cpp',
  qt_resources,
  dependencies : [qt6, rust_lib_dep],
  install : true)
