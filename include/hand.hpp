#pragma once
#include <vector>
#include "card.hpp"

namespace blackjack {
    class Hand {
        public:
            Hand() = default;

            int getHandTotal() const {
                return cardsTotal();
            }

            void addCard(const Card& card) {
                m_cards.push_back(card);
            }

            void reset() {
                m_cards.clear();
            }

            bool isBlackjack() const {
                return m_cards.size() == 2 && cardsTotal() == 21;
            }

            bool isBust() const {
                return cardsTotal() > 21;
            }

        private:
            std::vector<Card> m_cards{};

            int cardsTotal() const;
    };
}
