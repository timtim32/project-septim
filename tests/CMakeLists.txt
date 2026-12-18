# Unit tests (openspec: unit-tests): no game data, no GPU. Part of the game's build (ctest in the build folder), or
# built on their own without the game's dependencies, as CI does:
#   cmake -S tests -B build/tests && cmake --build build/tests --config Release && ctest --test-dir build/tests -C Release
cmake_minimum_required(VERSION 3.20)
if(NOT TARGET CoopCore)
    project(septim_tests CXX)
    enable_testing()
    include(${CMAKE_CURRENT_LIST_DIR}/../src/Coop/CoopCore.cmake)
endif()

file(GLOB SEPTIM_TEST_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_LIST_DIR}/*.cpp)
add_executable(septim_tests ${SEPTIM_TEST_SOURCES})
set_target_properties(septim_tests PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED ON)
target_link_libraries(septim_tests PRIVATE CoopCore)
target_compile_definitions(septim_tests PRIVATE SEPTIM_TEST_FIXTURES="${CMAKE_CURRENT_LIST_DIR}/fixtures")
if(MSVC)
    target_compile_options(septim_tests PRIVATE /EHsc /utf-8)
endif()
add_test(NAME septim_tests COMMAND septim_tests)
