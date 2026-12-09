#pragma once

#include <string>
#include "hand.hpp"
#include "player.hpp"
#include "shoe.hpp"

namespace blackjack {
    class Round {
        public:
            enum class Action {
                stand, hit, doubleDown, surrender, split
            };

            enum class PlayerOutcome {
                win, loss, bust, push
            };

            Round();

            void handlePlayerInitAction(char choice, Player& player);

            void handlePlayerAction(char choice);

            void playDealerTurn();

            bool resolvedInitGameState() const;

            PlayerOutcome roundOutcome() const;

            Hand getPlayerHand() const {
                return mPlayerHand;
            }

            Hand getDealerHand() const {
                return mDealerHand;
            }

            static constexpr std::string toString(PlayerOutcome playerOutcome);

        private:
            Shoe mShoe{};
            Hand mPlayerHand{};
            Hand mDealerHand{};

            void dealInitCards();

            void addCardAndPrint(bool isPlayer);

            void printTotal(bool isPlayer) const;

            static constexpr Action toAction(char c);
    };
}
