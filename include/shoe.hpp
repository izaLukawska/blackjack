#pragma once
#include <algorithm>
#include <random>
#include <stdexcept>
#include <vector>

#include "card.hpp"
#include "config.hpp"

namespace blackjack {
    class Shoe {
        public:
            Shoe();

            void refill();

            Card drawCard();

            void shuffle() {
                std::ranges::shuffle(mShoe, mRng);
            }

            bool needsReshuffle() const {
                return cardsInShoe() < config::kShoeSize * config::kReshuffleThreshold;
            }

            std::size_t cardsInShoe() const {
                return mShoe.size();
            }

        private:
            std::vector<Card> mShoe{};
            std::mt19937 mRng{};
    };
}
