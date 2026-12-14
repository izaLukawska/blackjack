cmake_minimum_required(VERSION 3.20)
project(blackjack VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(blackjack
        src/main.cpp
        src/card.cpp
        include/card.hpp
        include/config.hpp
        include/hand.hpp
        src/hand.cpp
        include/deck.hpp
        src/deck.cpp
        include/shoe.hpp
        src/shoe.cpp
        include/random.hpp
        include/round.hpp
        src/round.cpp
        include/player.hpp
        src/player.cpp
        include/game.hpp
        src/game.cpp
        include/logger.hpp
        include/playerHand.hpp
)

target_include_directories(blackjack PRIVATE include)
