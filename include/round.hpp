#pragma once

#include <concepts>
#include <cstddef>
#include <string_view>
#include <type_traits>
#include <vector>
#include "hand.hpp"
#include "logger.hpp"
#include "player.hpp"
#include "playerHand.hpp"
#include "shoe.hpp"

namespace blackjack {
    template<typename T>
    concept HandLike = std::same_as<std::decay_t<T>, Hand> || std::derived_from<std::decay_t<T>, Hand>;

    class Round {
        public:
            template<HandLike T>
            void printTotal(const T& hand) {
                constexpr std::string_view tag{
                    std::same_as<std::decay_t<T>, PlayerHand> ? "P" : "D"
                };
                Logger::info("TOTAL SCORE ({}): {}", tag, hand.getHandTotal());
            }

            template<HandLike T>
            void addCardAndPrint(T& hand) {
                constexpr std::string_view tag{
                    std::same_as<std::decay_t<T>, PlayerHand> ? "P" : "D"
                };
                const Card card{mShoe.drawCard()};
                hand.addCard(card);
                Logger::debug("{} card added: {}", tag, card.toString());
            }

            enum class Action {
                stand, hit, doubleDown, surrender, split
            };

            enum class PlayerOutcome {
                win, loss, bust, push
            };

            explicit Round(int initialBet);

            Round(int initialBet, Shoe& shoe);

            void handlePlayerInitAction(char choice, Player& player);

            void handlePlayerAction(char choice, std::size_t handIdx, const Player& player);

            void playDealerTurn();

            bool resolvedInitGameState(Player& player);

            PlayerOutcome roundOutcome(const PlayerHand& playerHand) const;

            int totalActiveBetSum() const;

            const std::vector<PlayerHand>& getPlayerHands() const {
                return mPlayerHands;
            }

            Hand getDealerHand() const {
                return mDealerHand;
            }

            static std::string_view toString(PlayerOutcome playerOutcome);

        private:
         Shoe mDefaultShoe{};

         Shoe& mShoe{mDefaultShoe};

         std::vector<PlayerHand> mPlayerHands{};

         Hand mDealerHand{};

         void dealInitCards();

         bool mHoleCardRevealed{false};

         void revealDealerHoleCard();

         void handleDoubleDownAction(PlayerHand& hand, const Player& player);

         void handleSplitAction(std::size_t handIdx, const Player& player);

         void initRound(const int initialBet);

         static constexpr Action toAction(char c);
    };
}
