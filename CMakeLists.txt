# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

cmake_minimum_required(VERSION 3.30...4.4)

include(infra/cmake/enable-experimental-import-std.cmake)

project(
    beman.bounds_test
    DESCRIPTION "A library for checking integer operation boundary conditions"
    LANGUAGES CXX
    VERSION 0.1.0
)

# [CMAKE.SKIP_TESTS]
option(
    BEMAN_BOUNDS_TEST_BUILD_TESTS
    "Enable building tests and test infrastructure. Default: ${PROJECT_IS_TOP_LEVEL}. Values: { ON, OFF }."
    ${PROJECT_IS_TOP_LEVEL}
)

# [CMAKE.SKIP_EXAMPLES]
option(
    BEMAN_BOUNDS_TEST_BUILD_EXAMPLES
    "Enable building examples. Default: ${PROJECT_IS_TOP_LEVEL}. Values: { ON, OFF }."
    ${PROJECT_IS_TOP_LEVEL}
)

option(
    BEMAN_BOUNDS_TEST_INSTALL_CONFIG_FILE_PACKAGE
    "Enable creating and installing a CMake config-file package. Default: ${PROJECT_IS_TOP_LEVEL}. Values: { ON, OFF }."
    ${PROJECT_IS_TOP_LEVEL}
)

option(
    BEMAN_BOUNDS_TEST_USE_MODULES
    "Provide beman.bounds_test as a C++ module"
    OFF
)

if(BEMAN_BOUNDS_TEST_USE_MODULES)
    set(CMAKE_CXX_SCAN_FOR_MODULES ON)
endif()

configure_file(
    "${PROJECT_SOURCE_DIR}/include/beman/bounds_test/config_generated.hpp.in"
    "${PROJECT_BINARY_DIR}/include/beman/bounds_test/config_generated.hpp"
    @ONLY
)

# for find of beman_install_library and configure_build_telemetry
include(infra/cmake/beman-install-library.cmake)
include(infra/cmake/BuildTelemetryConfig.cmake)

if(BEMAN_BOUNDS_TEST_USE_MODULES)
    add_library(beman.bounds_test STATIC)
else()
    add_library(beman.bounds_test INTERFACE)
endif()
add_library(beman::bounds_test ALIAS beman.bounds_test)

if(BEMAN_BOUNDS_TEST_USE_MODULES)
    target_sources(
        beman.bounds_test
        PUBLIC
            FILE_SET CXX_MODULES
            FILE_SET HEADERS
                BASE_DIRS
                    "${CMAKE_CURRENT_SOURCE_DIR}/include"
                    "${CMAKE_CURRENT_BINARY_DIR}/include"
    )
    set_target_properties(beman.bounds_test PROPERTIES CXX_MODULE_STD ON)
    target_compile_features(beman.bounds_test PUBLIC cxx_std_23)
else()
    target_sources(
        beman.bounds_test
        PUBLIC
            FILE_SET HEADERS
                BASE_DIRS
                    "${CMAKE_CURRENT_SOURCE_DIR}/include"
                    "${CMAKE_CURRENT_BINARY_DIR}/include"
    )
    set_target_properties(
        beman.bounds_test
        PROPERTIES VERIFY_INTERFACE_HEADER_SETS ${PROJECT_IS_TOP_LEVEL}
    )
endif()

add_subdirectory(include/beman/bounds_test)

beman_install_library(beman.bounds_test TARGETS beman.bounds_test)

if(
    BEMAN_BOUNDS_TEST_INSTALL_CONFIG_FILE_PACKAGE
    AND NOT CMAKE_SKIP_INSTALL_RULES
)
    install(
        FILES cmake/beman.bounds_test-config.cmake cmake/check_plat.cmake
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/beman.bounds_test
        COMPONENT bounds_test_Development
    )
endif()
configure_build_telemetry()

if(BEMAN_BOUNDS_TEST_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests/beman/bounds_test)
endif()

if(BEMAN_BOUNDS_TEST_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()
