cmake_minimum_required(VERSION 3.20)
project(blackjack VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(BLACKJACK_SOURCES
        src/main.cpp
        src/card.cpp
        src/hand.cpp
        src/deck.cpp
        src/shoe.cpp
        src/round.cpp
        src/player.cpp
        src/game.cpp
)

set(BLACKJACK_HEADERS
        include/card.hpp
        include/config.hpp
        include/hand.hpp
        include/deck.hpp
        include/shoe.hpp
        include/random.hpp
        include/round.hpp
        include/player.hpp
        include/game.hpp
        include/logger.hpp
        include/playerHand.hpp
)

add_executable(blackjack
        ${BLACKJACK_SOURCES}
        ${BLACKJACK_HEADERS}
)

target_include_directories(blackjack PRIVATE include)

include(CTest)
if(BUILD_TESTING AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/CMakeLists.txt")
    add_subdirectory(tests)
endif()
