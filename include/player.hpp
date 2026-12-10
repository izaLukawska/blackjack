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

            Player() = default;

            bool isBroke() const {
                return mBankroll <= 0;
            }

            double getBankroll() const {
                return mBankroll;
            }

            int getDefaultWager() const {
                return mDefaultWager;
            }

            int getActiveBet() const {
                return mActiveBet;
            }

            void increaseBankroll(double amount);

            void decreaseBankroll(double amount);

            void changeDefaultWager(Chips chip);

            void increaseActiveBet(Chips chip);

            void decreaseActiveBet(Chips chip);

            void startRoundBet();

            void doubleActiveBet();

            void resetActiveBet();

            void resetDefaultWager();

        private:
            double mBankroll{config::kInitBankroll};

            int mDefaultWager{config::kMinBet};


            int mActiveBet{0};

            static constexpr int toValue(Chips chip);
    };
}
