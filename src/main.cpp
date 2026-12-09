#include <format>
#include <iostream>
#include <string>
#include "config.hpp"
#include "hand.hpp"
#include "player.hpp"
#include "round.hpp"
#include "shoe.hpp"

char getAction(bool isFirstAction) {
    std::string action{"\nS - Stand, H - hit"};

    if(isFirstAction) {
        action += ", D - double down, R - surrender (resign), or P - split";
    }

    std::cout << action << '\n';
    char decision{};
    std::cin >> decision;
    return decision;
}

void handlePlayerTurn(blackjack::Round& round) {
    while(!round.getPlayerHand().isBust() &&
          round.getPlayerHand().getHandTotal() < blackjack::config::kBlackjackTarget) {
        const char nextAction{getAction(false)};
        if(nextAction == 's' || nextAction == 'S') {
            break;
        }
        round.handlePlayerAction(nextAction);
    }
}

int main() {
    blackjack::Player player{};
    player.startRoundBet();
    blackjack::Round round{};

    if (round.resolvedInitGameState(player)) {
        player.resetActiveBet();
        return 0;
    }

    char initChoice{getAction(true)};
    round.handlePlayerInitAction(initChoice, player);

    handlePlayerTurn(round);

    if (!round.getPlayerHand().isBust()) {
        round.playDealerTurn();
    }

    const blackjack::Round::PlayerOutcome outcome{round.roundOutcome()};
    std::cout << blackjack::Round::toString(outcome) << '\n';

    return 0;
}