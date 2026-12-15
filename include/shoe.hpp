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

            virtual ~Shoe() = default;

            void refill();

            virtual Card drawCard();

            void shuffle() {
                std::ranges::shuffle(mShoe, mRng);
            }

            bool needsReshuffle() const {
                return cardCount() < config::kShoeSize * config::kReshuffleThreshold;
            }

            std::size_t cardCount() const {
                return mShoe.size();
            }

            std::vector<Card> getCards() const {
                return mShoe;
            }

        private:
            std::vector<Card> mShoe{};

            std::mt19937 mRng{};
    };
}
