# Runs the tests of the application and its components on an ESP32-S3 or in its emulator.
cmake_minimum_required(VERSION 3.22)

set(EXTRA_COMPONENT_DIRS "../components")
set(TEST_COMPONENTS "tag_graphics" "tag_localization" "tag_screens")
set(SDKCONFIG_DEFAULTS "../sdkconfig.defaults;sdkconfig.defaults")

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
idf_build_set_property(MINIMAL_BUILD ON)
project(desktag_test)
