add_library(ExternalDependencies INTERFACE)

target_include_directories(ExternalDependencies INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

