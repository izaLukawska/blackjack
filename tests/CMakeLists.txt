set(BLACKJACK_TESTS
    cardTest
    deckTest
    handTest
    shoeTest
    playerHandTest
    playerTest
    roundTest
)

foreach(test_name IN LISTS BLACKJACK_TESTS)
    qt_add_executable(${test_name}
        ${test_name}.cpp
    )

    target_link_libraries(${test_name}
        PRIVATE
            blackjack_lib
            Qt6::Test
    )

    add_test(NAME ${test_name} COMMAND ${test_name})
endforeach()
