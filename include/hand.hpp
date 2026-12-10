#pragma once
#include <vector>
#include "card.hpp"

namespace blackjack {
    class Hand {
        public:
            Hand() = default;

            virtual ~Hand() = default;

            int getHandTotal() const {
                return cardsTotal();
            }

            void addCard(const Card& card) {
                mCards.push_back(card);
            }

            void reset() {
                mCards.clear();
            }

            bool isBlackjack() const {
                return mCards.size() == 2 && cardsTotal() == 21;
            }

            bool isBust() const {
                return cardsTotal() > 21;
            }

            std::vector<Card> getCards() const {
                return mCards;
            }

            bool canSplit() const {
                return mCards.size() == 2 && mCards.front().getRank() == mCards.back().getRank();
            }

            Card splitCard();

        private:
            std::vector<Card> mCards{};

            int cardsTotal() const;
    };
}
