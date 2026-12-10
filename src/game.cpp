#include "game.hpp"

#include <iostream>
#include <string>
#include "config.hpp"
#include "logger.hpp"

namespace blackjack {
    char Game::getAction(const bool isFirstAction) {
        std::string action{"\nS - Stand, H - hit"};

        if(isFirstAction) {
            action += ", D - double down, R - surrender (resign), or P - split";
        }

        std::cout << action << '\n';
        char decision{};
        std::cin >> decision;
        Logger::debug("Player selected action '{}'", decision);
        return decision;
    }

    void Game::handlePlayerTurn(Round& round) {
        while(!round.getPlayerHands()[0].isBust() && round.getPlayerHands()[0].getHandTotal() < config::kBlackjackTarget) {
            const char nextAction{getAction(false)};
            if(nextAction == 's' || nextAction == 'S') {
                Logger::info("Player stands at {}", round.getPlayerHands()[0].getHandTotal());
                break;
            }

            round.handlePlayerAction(nextAction);
        }
    }

    void Game::handlePlayerOutcome(const Round::PlayerOutcome outcome) {
        Logger::info("Outcome: {}", Round::toString(outcome));

        switch(outcome) {
            case Round::PlayerOutcome::win:
                mPlayer.increaseBankroll(mPlayer.getActiveBet());
                Logger::info("Bankroll increased by {}; new bankroll: {}", mPlayer.getActiveBet(), mPlayer.getBankroll());
                break;
            case Round::PlayerOutcome::loss:
            case Round::PlayerOutcome::bust:
                mPlayer.decreaseBankroll(mPlayer.getActiveBet());
                Logger::info("Bankroll decreased by {}; new bankroll: {}", mPlayer.getActiveBet(), mPlayer.getBankroll());
                break;
            case Round::PlayerOutcome::push:
                Logger::info("Push; bankroll remains: {}", mPlayer.getBankroll());
                break;
        }
    }

    void Game::playRound() {
        Logger::info("Starting round. Bankroll before bet: {}", mPlayer.getBankroll());
        mPlayer.startRoundBet();
        Logger::info("Active bet locked at: {}", mPlayer.getActiveBet());

        Round round{mPlayer.getActiveBet()};

        if(round.resolvedInitGameState(mPlayer)) {
            mPlayer.resetActiveBet();
            Logger::info("Round ended on initial deal. Bankroll: {}", mPlayer.getBankroll());
            return;
        }

        const char initChoice{getAction(true)};
        round.handlePlayerInitAction(initChoice, mPlayer);

        if(initChoice == 'r' || initChoice == 'R') {
            Logger::info("Player surrendered. Bankroll: {}", mPlayer.getBankroll());
            return;
        }

        if(initChoice == 'h' || initChoice == 'H') {
            handlePlayerTurn(round);
        }

        if(!round.getPlayerHands()[0].isBust()) {
            Logger::debug("Dealer turn starting");
            round.playDealerTurn();
        } else {
            Logger::debug("Player busted; skipping dealer turn");
        }

        const Round::PlayerOutcome outcome{round.roundOutcome()};
        handlePlayerOutcome(outcome);
        mPlayer.resetActiveBet();
        Logger::debug("Active bet reset");
    }

    void Game::run() {
        Logger::info("Game started. Initial bankroll: {}", mPlayer.getBankroll());

        while(mPlayer.getBankroll() >= config::kMinBet && !mPlayer.isBroke()) {
            std::cout << "\n=== PRESS: P -> play, Q -> quit ===\n";
            char choice{};
            std::cin >> choice;
            if(choice == 'q' || choice == 'Q') {
                Logger::info("Player quit game. Final bankroll: {}", mPlayer.getBankroll());
                break;
            }

            if(choice == 'p' || choice == 'P') {
                playRound();
            } else {
                Logger::warn("Ignoring unrecognized menu choice '{}'", choice);
            }
        }

        if(mPlayer.isBroke()) {
            Logger::warn("Player is out of funds. Game over.");
        }
    }
}