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

            static void handlePlayerTurn(Round& round);

            void handlePlayerOutcome(Round::PlayerOutcome outcome);

            static char getAction(bool isFirstAction);
    };
}
