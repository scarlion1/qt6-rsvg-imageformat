cmake_minimum_required(VERSION 3.16)
project(qt6-rsvg-imageformat VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui)
find_package(PkgConfig REQUIRED)
pkg_check_modules(RSVG REQUIRED IMPORTED_TARGET librsvg-2.0)

qt_add_plugin(qrsvg
    CLASS_NAME RsvgPlugin
    PLUGIN_TYPE imageformats
    qtrsvgplugin.cpp
)

target_link_libraries(qrsvg PRIVATE Qt6::Core Qt6::Gui PkgConfig::RSVG)
target_compile_definitions(qrsvg PRIVATE QT_NO_KEYWORDS)

if(DEFINED QT6_INSTALL_PLUGINS)
    set(QT_IMAGEFORMATS_INSTALL_DIR "${QT6_INSTALL_PLUGINS}/imageformats")
else()
    execute_process(
        COMMAND qmake6 -query QT_INSTALL_PLUGINS
        OUTPUT_VARIABLE QT_PLUGINS_DIR
        OUTPUT_STRIP_TRAILING_WHITESPACE
    )
    set(QT_IMAGEFORMATS_INSTALL_DIR "${QT_PLUGINS_DIR}/imageformats")
endif()

install(TARGETS qrsvg LIBRARY DESTINATION "${QT_IMAGEFORMATS_INSTALL_DIR}")

set(CPACK_PACKAGE_NAME "qt6-rsvg-imageformat")
set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Qt 6 QImageIOPlugin backed by librsvg for full SVG 2 and CSS3 color support")
set(CPACK_PACKAGE_CONTACT "qt6-rsvg-imageformat maintainers")
set(CPACK_DEBIAN_PACKAGE_DEPENDS "libqt6gui6, librsvg2-2")
set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS ON)
include(CPack)
