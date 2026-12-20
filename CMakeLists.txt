cmake_minimum_required(VERSION 3.16)
project(SubmarineGame LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(submarine
    Main.cpp
    Craft.cpp
    Game.cpp
    Global.cpp
    Items.cpp
    Menu.cpp
    Player.cpp
    Recources.cpp
    Save.cpp
    Timer.cpp
)

add_custom_command(TARGET submarine POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory $<TARGET_FILE_DIR:submarine>/Saves
)
