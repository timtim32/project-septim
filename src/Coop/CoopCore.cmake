# The engine-independent co-op core (openspec: coop-transport, design D1) as the CoopCore library. Included by the
# top-level CMakeLists.txt and by tests/CMakeLists.txt when the unit tests are built on their own (CI).
file(GLOB COOP_CORE_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_LIST_DIR}/core/*.cpp)
add_library(CoopCore STATIC ${COOP_CORE_SOURCES})
set_target_properties(CoopCore PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED ON)
target_include_directories(CoopCore PUBLIC ${CMAKE_CURRENT_LIST_DIR}/..)
if(WIN32)
    target_compile_definitions(CoopCore PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN)
    target_compile_options(CoopCore PRIVATE /EHsc)
    target_link_libraries(CoopCore PUBLIC ws2_32)
elseif(NOT APPLE AND NOT NX)
    target_link_libraries(CoopCore PUBLIC pthread)
endif()
