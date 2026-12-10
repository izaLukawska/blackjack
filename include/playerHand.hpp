#pragma once
#include "hand.hpp"

namespace blackjack {
    class PlayerHand : public Hand {
        public:
            PlayerHand() = default;

            void setIsSplit() {
                mIsSplit = true;
            }

            bool getIsSplit() const {
                return mIsSplit;
            }

            int getBet() const {
                return mBet;
            }

            void setBet(int bet) {
                mBet = bet;
            }

        private:
            bool mIsSplit{};

            int mBet{};
    };
}
