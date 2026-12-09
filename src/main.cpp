#include <format>
#include <iostream>
#include <string>
#include "hand.hpp"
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

void handlePlayerRound(blackjack::Shoe& shoe, blackjack::Hand& playerHand) {
    char firstAction{getAction(true)};
    if(firstAction == 'h' || firstAction == 'H') {
        addCardAndPrint(shoe, playerHand, true);
        printTotal(playerHand, true);

        while(!playerHand.isBust() && playerHand.getHandTotal() < 21) {
            char nextAction{getAction(false)};
            if(nextAction != 'h' || nextAction != 'H') {
                break;
            }
            addCardAndPrint(shoe, playerHand, true);
            printTotal(playerHand, true);
        }
    }
}

int main() {
    blackjack::Round round{};

    handlePlayerRound(shoe, playerHand);

    if(round.getPlayerHand().isBust()) {
        std::cout << "Player busts (dealer wins)\n";
        return 0;
    }

    round.playDealerTurn();

    return 0;
}
