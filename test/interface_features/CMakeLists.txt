# Copyright 2026 Boost contributors
# Distributed under the Boost Software License, Version 1.0.
# (See accompanying file LICENSE_1_0.txt or copy at http://boost.org/LICENSE_1_0.txt)

cmake_minimum_required(VERSION 3.12...3.31)

if(POLICY CMP0074)
  cmake_policy(SET CMP0074 NEW)
endif()

project(CmakeConfigInterfaceFeaturesTest LANGUAGES CXX)

include(${CMAKE_CURRENT_LIST_DIR}/../BoostVersion.cmake)

set(BOOST_HINTS)

if(USE_STAGED_BOOST)
  set(BOOST_HINTS HINTS ../../../../stage)
endif()

find_package(Boost ${BOOST_VERSION} EXACT REQUIRED COMPONENTS lockfree ${BOOST_HINTS})

# The package must export the C++17 requirement of Boost.Lockfree, so that
# consumers get it without setting CMAKE_CXX_STANDARD themselves.

get_target_property(lockfree_features Boost::lockfree INTERFACE_COMPILE_FEATURES)

if(NOT lockfree_features OR NOT "cxx_std_17" IN_LIST lockfree_features)
  message(FATAL_ERROR "Boost::lockfree does not export cxx_std_17 (INTERFACE_COMPILE_FEATURES: ${lockfree_features})")
endif()

# The consumer does not set a standard; the compile must pick up C++17 from
# Boost::lockfree (main.cpp needs C++17 inline variables).

add_executable(main main.cpp)
target_link_libraries(main Boost::lockfree)

enable_testing()
add_custom_target(check VERBATIM COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure --no-tests=error -C $<CONFIG>)

add_test(main main)
