
cmake_minimum_required ( VERSION 3.10.0 )

project ( ProducerConsumer )

set ( CODE_PATH ${CMAKE_CURRENT_LIST_DIR}/code )
set ( CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}/binary )
set ( CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O2" )

file (
    GLOB_RECURSE
    SOURCES
    ${CODE_PATH}/*.cpp
)

add_executable (
    producer-consumer
    ${SOURCES}
)

set_property ( TARGET producer-consumer PROPERTY CXX_STANDARD 20 )
set_property ( TARGET producer-consumer PROPERTY CXX_STANDARD_REQUIRED ON )
set_property ( DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT producer-consumer )
