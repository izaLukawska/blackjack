#pragma once
#include <algorithm>
#include <cstddef>
#include <random>
#include <vector>

#include "card.hpp"

namespace blackjack {
    class Deck {
        public:
            Deck();

            void shuffle() {
                std::ranges::shuffle(mCards, mRng);
            }

            Card drawCard();

            std::size_t cardsInDeck() const { return mCards.size(); }

        private:
            std::vector<Card> mCards{};
            std::mt19937 mRng{};
    };
}
