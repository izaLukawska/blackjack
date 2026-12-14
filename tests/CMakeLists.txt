qt_add_executable(cardTest
    cardTest.cpp
)

target_link_libraries(cardTest
    PRIVATE
        blackjack_lib
        Qt6::Test
)

add_test(NAME cardTest COMMAND cardTest)
