# nsbsw packages are header-only; this builds the tests. Analyses don't use
# this file, they include "nsbsw/<pkg>/Foo.h" with external/ on the path.

cmake_minimum_required(VERSION 3.10)

execute_process(COMMAND hostname
    OUTPUT_VARIABLE NSBSW_HOSTNAME
    OUTPUT_STRIP_TRAILING_WHITESPACE
    ERROR_QUIET)
if(NSBSW_HOSTNAME MATCHES "lxplus" AND NOT DEFINED ENV{CMSSW_BASE})
    message(FATAL_ERROR
        "This looks like lxplus (${NSBSW_HOSTNAME}), but cmsenv is not active.")
endif()

include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/CMSSWCompat.cmake)

project(nsbsw)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

if(NOT DEFINED ENV{CMSSW_BASE})
    list(PREPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
endif()

find_package(ROOT REQUIRED COMPONENTS RIO Tree Hist Gpad Graf)
include(${ROOT_USE_FILE})
set(CMAKE_BUILD_RPATH "${ROOT_LIBRARY_DIR}")

# parent dir, so "nsbsw/<pkg>/..." resolves as it does from external/
get_filename_component(NSBSW_PARENT ${CMAKE_CURRENT_SOURCE_DIR} DIRECTORY)

enable_testing()
file(GLOB TESTS CONFIGURE_DEPENDS tests/*.cxx)
foreach(test ${TESTS})
    get_filename_component(name ${test} NAME_WE)
    add_executable(${name} ${test})
    target_include_directories(${name} PRIVATE ${NSBSW_PARENT})
    target_link_libraries(${name} ${ROOT_LIBRARIES})
    add_test(NAME ${name} COMMAND ${name})
    set_tests_properties(${name} PROPERTIES WORKING_DIRECTORY ${CMAKE_BINARY_DIR})
endforeach()

# interpreted: root -l -b -q on each tests/*.C, headers found from the parent
file(GLOB INTERP_TESTS CONFIGURE_DEPENDS tests/*.C)
foreach(test ${INTERP_TESTS})
    get_filename_component(name ${test} NAME_WE)
    add_test(NAME ${name}
        COMMAND ${ROOT_BINDIR}/root -l -b -q -e "gInterpreter->AddIncludePath(\"${NSBSW_PARENT}\")" ${test})
    set_tests_properties(${name} PROPERTIES WORKING_DIRECTORY ${CMAKE_BINARY_DIR})
endforeach()
