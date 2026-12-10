#pragma once

#include <string_view>
#include <vector>
#include "hand.hpp"
#include "player.hpp"
#include "playerHand.hpp"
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

            const std::vector<PlayerHand>& getPlayerHands() const {
                return mPlayerHands;
            }

            Hand getDealerHand() const {
                return mDealerHand;
            }

            static std::string_view toString(PlayerOutcome playerOutcome);

        private:
            Shoe mShoe{};

            std::vector<PlayerHand> mPlayerHands{};

            Hand mDealerHand{};

            void dealInitCards();

            void addCardAndPrint(bool isPlayer, Hand& hand);

            bool mHoleCardRevealed{false};

            void revealDealerHoleCard();

            static void printTotal(bool isPlayer, const Hand& hand);

            static constexpr Action toAction(char c);
    };
}
