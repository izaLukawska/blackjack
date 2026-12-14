cmake_minimum_required(VERSION 3.20)
project(blackjack VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Test)
qt_standard_project_setup()

set(BLACKJACK_LIB_SOURCES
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

add_library(blackjack_lib STATIC
        ${BLACKJACK_LIB_SOURCES}
        ${BLACKJACK_HEADERS}
)

target_include_directories(blackjack_lib
        PUBLIC
                ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(blackjack_lib
        PUBLIC
                Qt6::Core
)

add_executable(blackjack
        src/main.cpp
)

target_link_libraries(blackjack
        PRIVATE
                blackjack_lib
)

include(CTest)
if(BUILD_TESTING AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/CMakeLists.txt")
    add_subdirectory(tests)
endif()
