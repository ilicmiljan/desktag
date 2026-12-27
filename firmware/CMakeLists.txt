cmake_minimum_required(VERSION 3.22)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
# Builds only the components that DeskTag needs.
idf_build_set_property(MINIMAL_BUILD ON)
project(desktag-${DESKTAG_BOARD})
