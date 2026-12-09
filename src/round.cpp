#include "round.hpp"
#include <format>
#include <iostream>
#include "config.hpp"

namespace blackjack {
    void Round::printTotal(const bool isPlayer) const {
        const Hand hand{isPlayer ? mPlayerHand : mDealerHand};
        std::cout << std::format("TOTAL SCORE ({}): {}\n", isPlayer ? "P" : "D", hand.getHandTotal());
    }

    void Round::addCardAndPrint(const bool isPlayer) {
        const Card card{mShoe.drawCard()};
        if(isPlayer) {
            mPlayerHand.addCard(card);
        } else {
            mDealerHand.addCard(card);
        }

        std::cout << std::format("{} card added: {}\n", isPlayer ? "Player" : "Dealer", card.getValue());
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

    void Round::resolveInitGameState() const {
        if(mPlayerHand.isBlackjack()) {
            if(mDealerHand.isBlackjack()) {
                std::cout << "Push (both Blackjack)\n";
            } else {
                std::cout << "Player Blackjack (pays 1.5x)\n";
            }
        }
    }

    Round::Round() {
        dealInitCards();
        resolveInitGameState();
    }
}
