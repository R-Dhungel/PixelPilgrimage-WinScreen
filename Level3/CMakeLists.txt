cmake_minimum_required(VERSION 3.10)
project(RescueThePrincess LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- Point this at wherever your SFML folder actually lives ---
set(SFML_ROOT "E:/CPP_Workspace/SFML-2.6.1")

include_directories("${SFML_ROOT}/include")
link_directories("${SFML_ROOT}/lib")

add_executable(game
    main.cpp
    Game.cpp
    Prince.cpp
    Villain.cpp
    Princess.cpp
    Coin.cpp
    SoundManager.cpp
)

target_link_libraries(game sfml-graphics sfml-window sfml-system sfml-audio)

# Put game.exe right back in the project root (next to assets/ and the
# DLLs that are already there) instead of burying it inside build/ -
# the game loads "assets/..." as relative paths, so it needs to run
# from the same folder assets/ lives in.
set_target_properties(game PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}"
)