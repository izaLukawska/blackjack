#include "hand.hpp"

#include <stdexcept>

#include "card.hpp"

namespace blackjack {
    int Hand::cardsTotal() const {
        int sum{0};
        int aces{0};

        for (const auto& card : mCards) {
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

    Card Hand::splitCard() {
        if (!canSplit()) {
            throw std::logic_error("Hand cannot be split");
        }

        const Card secondCard{mCards.back()};
        mCards.pop_back();
        return secondCard;
    }
}
