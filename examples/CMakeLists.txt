# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

set(ALL_EXAMPLES cartesian_plane)
message("Examples to be built: ${ALL_EXAMPLES}")

foreach(example ${ALL_EXAMPLES})
    add_executable(beman.bounds_test.examples.${example})
    target_sources(beman.bounds_test.examples.${example} PRIVATE ${example}.cpp)
    target_link_libraries(
        beman.bounds_test.examples.${example}
        PRIVATE beman::bounds_test
    )
    if(BEMAN_BOUNDS_TEST_USE_MODULES)
        set_target_properties(
            beman.bounds_test.examples.${example}
            PROPERTIES CXX_MODULE_STD ON
        )
    endif()
endforeach()
