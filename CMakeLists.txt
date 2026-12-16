#   CMakeLists.txt
#
#   Author: Paul Hamilton (paul@visualops.com)
#   Date: 16-Dec-2026
#
#   A tool for issuing development commands in an AI Agent.
#
#   Licensed under [version 3 of the GNU General Public License] contained in LICENSE.
#   
#   https://github.com/visualopsholdings/zmqscript

cmake_minimum_required(VERSION 3.5)

if(NOT DEFINED CMAKE_TOOLCHAIN_FILE AND DEFINED ENV{VCPKG_ROOT})
  set(CMAKE_TOOLCHAIN_FILE "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake"
      CACHE STRING "vcpkg toolchain file")
endif()
if(NOT DEFINED VCPKG_INSTALLED_DIR AND DEFINED ENV{VCPKG_ROOT})
  set(VCPKG_INSTALLED_DIR "/vcpkg-shared-installed"
      CACHE STRING "vcpkg install dir")
endif()

cmake_policy(SET CMP0167 NEW) # Boost
cmake_policy(SET CMP0169 OLD) # FetchContent

set(USE_MONGO ON)

project (devtool)
  find_package(Boost 1.90.0 COMPONENTS program_options filesystem unit_test_framework chrono thread log_setup log REQUIRED)
  find_package(cppzmq REQUIRED)
  add_definitions(-DBOOST_ALL_DYN_LINK) 
  enable_testing()
  
set(CMAKE_BUILD_TYPE Release)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if (UNIX AND NOT APPLE)
  add_definitions(-funwind-tables) 
endif ()

# fetch from other repos.

include(FetchContent)

FetchContent_Declare(
  dict
  GIT_REPOSITORY https://github.com/visualopsholdings/dict.git
  GIT_TAG main
)
FetchContent_MakeAvailable(dict)

include_directories(${dict_SOURCE_DIR}/include)

FetchContent_Declare(
  dates
  GIT_REPOSITORY https://github.com/visualopsholdings/dates.git
  GIT_TAG main
)
FetchContent_MakeAvailable(dates)

include_directories(${dates_SOURCE_DIR}/include)

set(LIBS zmq)
set(ZMQ
  src/pgm.cpp
)
set(BOOSTLIBS ${Boost_LOG_LIBRARY})

include_directories(include)

add_executable(devtool src/devtool.cpp ${ZMQ})
    target_link_libraries(devtool DictLib DatesLib ${Boost_PROGRAM_OPTIONS_LIBRARY} ${LIBS})

# Tests
