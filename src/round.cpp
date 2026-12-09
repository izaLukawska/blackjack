#include "round.hpp"
#include <format>
#include <iostream>
#include <stdexcept>
#include "config.hpp"
#include "player.hpp"

namespace blackjack {
    void Round::printTotal(const bool isPlayer) const {
        const Hand& hand{isPlayer ? mPlayerHand : mDealerHand};
        std::cout << std::format("TOTAL SCORE ({}): {}\n", isPlayer ? "P" : "D", hand.getHandTotal());
    }

    void Round::addCardAndPrint(const bool isPlayer) {
        const Card card{mShoe.drawCard()};
        if(isPlayer) {
            mPlayerHand.addCard(card);
        } else {
            mDealerHand.addCard(card);
        }

        std::cout << std::format("{} card added: {}\n", isPlayer ? "P" : "D", card.toString());
    }

    void Round::dealInitCards() {
        for(int i{0}; i < 2; ++i) {
            addCardAndPrint(true);
            addCardAndPrint(false);
        }

        printTotal(true);
        printTotal(false);
    }

    void Round::playDealerTurn() {
        while(mDealerHand.getHandTotal() < config::kDealerStandValue) {
            addCardAndPrint(false);
        }

        printTotal(false);
    }

    bool Round::resolvedInitGameState(Player& player) const {
        if(mPlayerHand.isBlackjack()) {
            if(mDealerHand.isBlackjack()) {
                std::cout << "Push (both Blackjack)\n";
            } else {
                std::cout << "Player Blackjack (pays 1.5x)\n";
                player.increaseBankroll(1.5 * player.getActiveBet());

            }
            return true;
        }

        if(mDealerHand.isBlackjack()) {
            std::cout << "Dealer Blackjack (dealer wins)\n";
            player.decreaseBankroll(player.getActiveBet());
            return true;
        }

        return false;
    }

    Round::Round() {
        dealInitCards();
    }

    Round::PlayerOutcome Round::roundOutcome() const {
        if(mPlayerHand.isBust()) {
            return PlayerOutcome::bust;
        }

        if(mDealerHand.isBust()) {
            return PlayerOutcome::win;
        }

        const int playerTotal{mPlayerHand.getHandTotal()};
        const int dealerTotal{mDealerHand.getHandTotal()};

        if(playerTotal > dealerTotal) {
            return PlayerOutcome::win;
        }

        if(dealerTotal > playerTotal) {
            return PlayerOutcome::loss;
        }

        return PlayerOutcome::push;
    }

    std::string_view Round::toString(const PlayerOutcome playerOutcome) {
        switch(playerOutcome) {
            case PlayerOutcome::win:
                return "Player won";
            case PlayerOutcome::loss:
                return "Player lost";
            case PlayerOutcome::bust:
                return "Player busted";
            case PlayerOutcome::push:
                return "Push";
            default:
                throw std::runtime_error("Invalid outcome");
        }
    }

    constexpr Round::Action Round::toAction(const char c) {
        switch(c) {
            case 'h':
                return Action::hit;
            case 's':
                return Action::stand;
            case 'd':
                return Action::doubleDown;
            case 'r':
                return Action::surrender;
            case 'p':
                return Action::split;
            default:
                throw std::runtime_error("Invalid action");
        }
    }

    void Round::handlePlayerInitAction(const char choice, Player& player) {
        switch(toAction(choice)) {
            case Action::hit:
                addCardAndPrint(true);
                printTotal(true);
                break;
            case Action::stand:
                break;
            case Action::doubleDown:
                player.doubleActiveBet();
                addCardAndPrint(true);
                printTotal(true);
                break;
            case Action::surrender:
                player.decreaseBankroll(player.getActiveBet() / 2);
                player.resetActiveBet();
                printTotal(true);
                break;
            case Action::split:
                throw std::runtime_error("Split is not supported yet");
        }
    }

    void Round::handlePlayerAction(const char choice) {
        switch(toAction(choice)) {
            case Action::hit:
                addCardAndPrint(true);
                printTotal(true);
                break;
            case Action::stand:
                break;
            case Action::doubleDown:
            case Action::surrender:
            case Action::split:
                throw std::runtime_error("Only S or H allowed!");
        }
    }
}
