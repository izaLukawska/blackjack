#pragma once

#include "hand.hpp"
#include "shoe.hpp"

namespace blackjack {
    class Round {
        public:
            Round();

            void playDealerTurn();

            Hand getPlayerHand() const {
                return mPlayerHand;
            }

            Hand getDealerHand() const {
                return mDealerHand;
            }

        private:
            Shoe mShoe{};
            Hand mPlayerHand{};
            Hand mDealerHand{};

            void dealInitCards();

            void addCardAndPrint(bool isPlayer);

            void printTotal(bool isPlayer) const;

            void resolveInitGameState() const;

    };
}
