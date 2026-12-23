# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

check_plat(HAS_GNU_OVERFLOW HAS_MSVC_OVERFLOW)

if(BEMAN_BOUNDS_TEST_USE_MODULES)
    set(_plat_scope PUBLIC)
else()
    set(_plat_scope INTERFACE)
endif()

if(HAS_GNU_OVERFLOW)
    set(_plat_dir gnu)
    # elseif(HAS_MSVC_OVERFLOW)
    #     set(_plat_dir msvc)
else()
    set(_plat_dir generic)
endif()

target_include_directories(
    beman.bounds_test
    ${_plat_scope}
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/${_plat_dir}>
)

include(GNUInstallDirs)

if(BEMAN_BOUNDS_TEST_INSTALL_CONFIG_FILE_PACKAGE)
    install(
        DIRECTORY generic gnu msvc
        DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/beman/bounds_test/plat
        COMPONENT bounds_test_Development
    )
endif()
