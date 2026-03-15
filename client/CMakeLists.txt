find_package(SDL2 REQUIRED)

add_executable(client
    src/Game.cpp
    src/main.cpp
)

if(TARGET SDL2::SDL2)
    target_link_libraries(client
        PRIVATE
            shared
            SDL2::SDL2
    )

    if(TARGET SDL2::SDL2main)
        target_link_libraries(client
            PRIVATE
                SDL2::SDL2main
        )
    endif()
else()
    target_include_directories(client
        PRIVATE
            ${SDL2_INCLUDE_DIRS}
    )

    target_link_libraries(client
        PRIVATE
            shared
            ${SDL2_LIBRARIES}
    )
endif()
