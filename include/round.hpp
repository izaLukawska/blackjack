#pragma once

#include <string>
#include <string_view>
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

            bool resolvedInitGameState(Player& player);

            PlayerOutcome roundOutcome() const;

            Hand getPlayerHand() const {
                return mPlayerHand;
            }

            Hand getDealerHand() const {
                return mDealerHand;
            }

            static std::string_view toString(PlayerOutcome playerOutcome);

        private:
            Shoe mShoe{};
            Hand mPlayerHand{};
            Hand mDealerHand{};

            void dealInitCards();

            void addCardAndPrint(bool isPlayer);

            void printTotal(bool isPlayer) const;

            bool mHoleCardRevealed{false};

            void revealDealerHoleCard();

            static constexpr Action toAction(char c);
    };
}
