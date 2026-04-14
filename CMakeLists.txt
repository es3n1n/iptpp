cmake_minimum_required(VERSION 3.17)
project(iptpp)

include(FetchContent)
FetchContent_Declare(libipt
    GIT_REPOSITORY https://github.com/intel/libipt.git
    GIT_TAG        v2.2
)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(CMAKE_WARN_DEPRECATED OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(libipt)
set(CMAKE_WARN_DEPRECATED ON CACHE BOOL "" FORCE)

# set_property(TARGET libipt PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

add_library(iptpp INTERFACE)

target_include_directories(iptpp INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${libipt_BINARY_DIR}/libipt/include
    ${libipt_SOURCE_DIR}/include
)

target_link_libraries(iptpp INTERFACE libipt)
target_compile_definitions(iptpp INTERFACE
    pt_export=
)
