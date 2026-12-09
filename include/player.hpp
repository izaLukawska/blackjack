// player.hpp
#pragma once

#include "config.hpp"

namespace blackjack {
    class Player {
        public:
            enum class Chips {
                ten,
                twentyFive,
                fifty,
                oneHundred
            };

            explicit Player() = default;

            bool isBroke() const {
                return mBankroll <= 0;
            }

            int getBankroll() const {
                return mBankroll;
            }

            int getDefaultWager() const {
                return mDefaultWager;
            }

            int getActiveBet() const {
                return mActiveBet;
            }

            void increaseBankroll(int amount);

            void decreaseBankroll(int amount);

            void changeDefaultWager(Chips chip);

            void increaseActiveBet(Chips chip);

            void decreaseActiveBet(Chips chip);

            void startRoundBet();

            void doubleActiveBet();

            void resetActiveBet();

            void resetDefaultWager();

        private:
            int mBankroll{config::kInitBankroll};
            int mDefaultWager{config::kMinBet};
            int mActiveBet{0};

            static constexpr int toValue(Chips chip);
    };
}
