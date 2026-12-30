set(EXECUTABLE_NAME soundboard)

add_executable(${EXECUTABLE_NAME}
    main.cpp
    Audio.cpp
    miniaudio.c
)

target_link_libraries(${EXECUTABLE_NAME} PRIVATE
    ExternalDependencies
)
