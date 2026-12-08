#include "hand.hpp"

#include "card.hpp"

int blackjack::Hand::cardsTotal() const {
    int sum{0};
    int aces{0};

    for (const auto& card : m_cards) {
        sum += card.getValue();
        if (card.getRank() == Card::Rank::ace) {
            ++aces;
        }
    }

    while (sum > 21 && aces > 0) {
        sum -= 10;
        --aces;
    }

    return sum;
}
