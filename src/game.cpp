#include <iostream>
#include <limits>
#include <string>
#include "config.hpp"
#include "game.hpp"
#include "logger.hpp"

namespace blackjack {
    bool readCharChoice(char& out) {
        if (!(std::cin >> out)) {
            if (std::cin.eof()) {
                return false;
            }
            std::cin.clear();
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return true;
    }

    char Game::getAction(const bool isFirstAction, const bool canDouble, const bool canSplit) {
        std::string action{"\nS - Stand, H - hit"};

        if (canDouble) {
            action += ", D - double down";
        }
        if (canSplit) {
            action += ", P - split";
        }
        if (isFirstAction) {
            action += ", R - surrender (resign)";
        }

        std::cout << action << '\n';
        char decision{};

        if (!readCharChoice(decision)) {
            return 's';
        }

        Logger::debug("Player selected action '{}'", decision);
        return decision;
    }

    void Game::handlePlayerTurn(Round& round, const std::size_t handIdx, Player& player) {
        while(true) {
            const PlayerHand& hand{round.getPlayerHands().at(handIdx)};
            if(hand.isBust() || hand.getHandTotal() >= config::kBlackjackTarget) {
                break;
            }

            const bool canDouble{hand.getCards().size() == 2 && player.getBankroll() >= hand.getBet() * 2};
            const bool canSplit{hand.canSplit() && player.getBankroll() >= hand.getBet() * 2};
            const char nextAction{getAction(false, canDouble, canSplit)};

            if (nextAction == 's' || nextAction == 'S') {
                Logger::info("Hand {} stands at {}", handIdx, hand.getHandTotal());
                break;
            }

            round.handlePlayerAction(nextAction, handIdx, player);

            if(nextAction == 'd' || nextAction == 'D') {
                Logger::info("Hand {} doubled down; turn complete", handIdx);
                break;
            }
        }
    }

    void Game::handlePlayerOutcome(const Round::PlayerOutcome outcome, const int handBet) {
        Logger::info("Outcome: {}", Round::toString(outcome));

        switch(outcome) {
            case Round::PlayerOutcome::win:
                mPlayer.increaseBankroll(handBet);
                Logger::info("Bankroll increased by {}; new bankroll: {}", handBet, mPlayer.getBankroll());
                break;
            case Round::PlayerOutcome::loss:
            case Round::PlayerOutcome::bust:
                mPlayer.decreaseBankroll(handBet);
                Logger::info("Bankroll decreased by {}; new bankroll: {}", handBet, mPlayer.getBankroll());
                break;
            case Round::PlayerOutcome::push:
                Logger::info("Push; bankroll remains: {}", mPlayer.getBankroll());
                break;
        }
    }

    void Game::playPlayerTurns(Round& round, const char initChoice) {
        if(initChoice == 'h' || initChoice == 'H') {
            handlePlayerTurn(round, 0, mPlayer);
            return;
        }

        if(initChoice == 'p' || initChoice == 'P') {
            for (std::size_t i{0}; i < round.getPlayerHands().size(); ++i) {
                Logger::info("Playing split hand {}", i);
                handlePlayerTurn(round, i, mPlayer);
            }
        }
    }

    bool Game::anyHandAlive(const Round& round) {
        for(const PlayerHand& hand : round.getPlayerHands()) {
            if(!hand.isBust()) {
                return true;
            }
        }

        return false;
    }

    void Game::settleRoundHands(const Round& round) {
        for(const PlayerHand& hand : round.getPlayerHands()) {
            const Round::PlayerOutcome outcome{round.roundOutcome(hand)};
            handlePlayerOutcome(outcome, hand.getBet());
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

        const bool canInitDouble{round.getPlayerHands().at(0).getCards().size() == 2};
        const bool canInitSplit{round.getPlayerHands().at(0).canSplit()};
        const char initChoice{getAction(true, canInitDouble, canInitSplit)};
        round.handlePlayerInitAction(initChoice, mPlayer);

        if(initChoice == 'r' || initChoice == 'R') {
            Logger::info("Player surrendered. Bankroll: {}", mPlayer.getBankroll());
            return;
        }

        playPlayerTurns(round, initChoice);

        if(anyHandAlive(round)) {
            Logger::debug("Dealer turn starting");
            round.playDealerTurn();
        } else {
            Logger::debug("All player hands busted; skipping dealer turn");
        }

        settleRoundHands(round);
        mPlayer.resetActiveBet();
        Logger::debug("Active bet reset");
    }

    void Game::run() {
        Logger::info("Game started. Initial bankroll: {}", mPlayer.getBankroll());

        while(mPlayer.getBankroll() >= config::kMinBet && !mPlayer.isBroke()) {
            std::cout << "\n=== PRESS: P -> play, Q -> quit ===\n";
            char choice{};
            if (!readCharChoice(choice)) {
                Logger::info("Input closed; exiting game loop.");
                break;
            }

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
