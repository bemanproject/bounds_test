# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

if(BEMAN_BOUNDS_TEST_USE_MODULES)
    target_sources(
        beman.bounds_test
        PUBLIC
            FILE_SET CXX_MODULES FILES bounds_test.cppm
            FILE_SET HEADERS
                FILES
                    config.hpp
                    bounds_test.hpp
                    checks.hpp
                    plat/common.hpp
                    "${PROJECT_BINARY_DIR}/include/beman/bounds_test/config_generated.hpp"
    )
else()
    target_sources(
        beman.bounds_test
        PUBLIC
            FILE_SET HEADERS
                FILES
                    config.hpp
                    bounds_test.hpp
                    checks.hpp
                    plat/common.hpp
                    "${PROJECT_BINARY_DIR}/include/beman/bounds_test/config_generated.hpp"
    )
endif()

include(${PROJECT_SOURCE_DIR}/cmake/check_plat.cmake)
add_subdirectory(plat)
