cmake_minimum_required(VERSION 3.16)

project(yyes
  VERSION 1.0.0
  DESCRIPTION "A clean-room C++20 reimplementation of GNU yes, with moods"
  LANGUAGES CXX)

# Default to an optimized build for single-config generators.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

add_executable(yyes src/main.cpp)
target_compile_features(yyes PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(yyes PRIVATE /W4 /permissive- /utf-8)
else()
  target_compile_options(yyes PRIVATE -Wall -Wextra -Wpedantic)
  if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(yyes PRIVATE -Wno-misleading-indentation)
  endif()
endif()

include(GNUInstallDirs)
install(TARGETS yyes RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

include(CTest)
if(BUILD_TESTING)
  add_test(NAME yyes.cli
           COMMAND ${CMAKE_COMMAND} "-DYEXE=$<TARGET_FILE:yyes>"
                   -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/run.cmake")
endif()
