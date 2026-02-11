
cmake_minimum_required ( VERSION 3.10.0 )

project ( CPUinfo )

set (  CODE_PATH "${CMAKE_CURRENT_LIST_DIR}/code" )
set ( CPUID_PATH "${CMAKE_CURRENT_LIST_DIR}/../libraries/cpuid" )

set ( CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}/binary )
set ( CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O2" )
set ( CMAKE_CONFIGURATION_TYPES "Debug;Release" CACHE STRING "Limited configurations" FORCE )

file (
    GLOB_RECURSE
    SOURCES
    ${CODE_PATH}/*.cpp
)

add_library (
    cpuid
    STATIC
    IMPORTED
)

if (CMAKE_GENERATOR MATCHES "Visual Studio")
    set_target_properties (
        cpuid
        PROPERTIES
        IMPORTED_LOCATION_DEBUG   ${CPUID_PATH}/lib/visual-studio-2022/x64/debug/cpuid.lib
        IMPORTED_LOCATION_RELEASE ${CPUID_PATH}/lib/visual-studio-2022/x64/release/cpuid.lib
    )
elseif (CMAKE_GENERATOR MATCHES "Xcode")
    set_target_properties (
        cpuid
        PROPERTIES
        IMPORTED_LOCATION_DEBUG   ${CPUID_PATH}/lib/xcode-15/arm64/debug/libcpuid.a
        IMPORTED_LOCATION_RELEASE ${CPUID_PATH}/lib/xcode-15/arm64/release/libcpuid.a
    )
endif()

add_executable (
    cpu-info
    ${SOURCES}
)

target_include_directories (
    cpu-info
    PRIVATE
    ${CPUID_PATH}/include
)

target_link_libraries (
    cpu-info
    PRIVATE
    cpuid
)

set_property ( DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT cpu-info )
