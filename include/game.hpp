#pragma once
#include "logger.hpp"
#include "player.hpp"
#include "round.hpp"

namespace blackjack {
    class Game {
        public:
            explicit Game(const LogLevel level = LogLevel::info) {
                Logger::setLevel(level);
            }

            void run();

        private:
            Player mPlayer{};

            void playRound();

            static void handlePlayerTurn(Round& round, std::size_t handIdx, Player& player);

            void handlePlayerOutcome(Round::PlayerOutcome outcome, int handBet);

            static char getAction(bool isFirstAction, bool canDouble, bool canSplit);

            void settleRoundHands(const Round& round);

            static bool anyHandAlive(const Round& round);

            void playPlayerTurns(Round& round, char initChoice);
    };
}
