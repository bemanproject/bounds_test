// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#ifndef BEMAN_BOUNDS_TEST_BOUNDS_TEST_HPP
#define BEMAN_BOUNDS_TEST_BOUNDS_TEST_HPP

#include <beman/bounds_test/config.hpp>

#if BEMAN_BOUNDS_TEST_USE_MODULES() && !defined(BEMAN_BOUNDS_TEST_INCLUDED_FROM_INTERFACE_UNIT)

import beman.bounds_test;

#else

    #include <beman/bounds_test/checks.hpp>

#endif // BEMAN_BOUNDS_TEST_USE_MODULES() &&
       // !defined(BEMAN_BOUNDS_TEST_INCLUDED_FROM_INTERFACE_UNIT)

#endif // BEMAN_BOUNDS_TEST_BOUNDS_TEST_HPP
