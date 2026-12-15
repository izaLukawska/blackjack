#pragma once
#include "hand.hpp"

namespace blackjack {
    class PlayerHand : public Hand {
        public:
            PlayerHand() = default;

            PlayerHand(const Card initialCard, const int bet, const bool isSplit = false) :
                mIsSplit{isSplit},
                mBet{bet} {
                addCard(initialCard);
            }

            void markAsSplit() { mIsSplit = true; }

            void markAsSurrendered() { mIsSurrendered = true; }

            bool getIsSplit() const { return mIsSplit; }

            bool getIsSurrendered() const { return mIsSurrendered; }
            int getBet() const {
                return mBet;
            }

            void setBet(const int bet) {
                mBet = bet;
            }

        private:
         bool mIsSurrendered{};

         bool mIsSplit{};

         int mBet{};
    };
}
