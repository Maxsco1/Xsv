cmake_minimum_required(VERSION 3.30)
project(Xsv
    VERSION 0.0.1
    DESCRIPTION "A project to read *-separated values-files"
    LANGUAGES CXX
)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

option(XSV_BUILD_TESTS "Build the tests (requires Catch2)" OFF)

add_library(Xsv
  src/trim.cpp
  src/xsv_field.cpp
  src/xsv_field_validator.cpp
  src/xsv_file.cpp
  src/xsv_parser.cpp
)

add_library(Xsv::Xsv ALIAS Xsv)

target_sources(Xsv PUBLIC
  FILE_SET HEADERS
  BASE_DIRS include
  FILES
    include/xsv_error.hpp
    include/xsv_field.hpp
    include/xsv_field_validator.hpp
    include/xsv_file.hpp
    include/xsv_file_error_type.hpp
    include/xsv_parser.hpp
    include/xsv_parser_error_type.hpp
    include/xsv_record.hpp
    include/xsv_validation_error_type.hpp
)

target_compile_features(Xsv PUBLIC cxx_std_23)

if(NOT MSVC)
  target_compile_options(Xsv PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(XSV_BUILD_TESTS)
  enable_testing()
  add_subdirectory(test)
endif()

set(XSV_CMAKE_DIR ${CMAKE_INSTALL_LIBDIR}/cmake/Xsv)

install(TARGETS Xsv
  EXPORT XsvTargets
  FILE_SET HEADERS DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/xsv
)

install(EXPORT XsvTargets
  FILE XsvConfig.cmake
  NAMESPACE Xsv::
  DESTINATION ${XSV_CMAKE_DIR}
)

write_basic_package_version_file(XsvConfigVersion.cmake
  COMPATIBILITY SameMinorVersion
)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/XsvConfigVersion.cmake
  DESTINATION ${XSV_CMAKE_DIR}
)

install(FILES LICENSE.txt DESTINATION ${CMAKE_INSTALL_DOCDIR})
