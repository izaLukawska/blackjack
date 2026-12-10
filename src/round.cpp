#include "round.hpp"
#include <cctype>
#include <stdexcept>

#include "config.hpp"
#include "logger.hpp"
#include "player.hpp"

namespace blackjack {
    Round::Round(const int initialBet) {
        mPlayerHands.emplace_back();
        mPlayerHands[0].setBet(initialBet);
        dealInitCards();
    }

    void Round::dealInitCards() {
        Logger::debug("Dealing initial cards");
        for(int i{0}; i < 2; ++i) {
            addCardAndPrint(mPlayerHands[0]);
            const Card dealerCard{mShoe.drawCard()};
            mDealerHand.addCard(dealerCard);

            if(i == 0) {
                Logger::debug("D upcard added: {}", dealerCard.toString());
            } else {
                Logger::debug("D hole card dealt (hidden)");
            }
        }

        printTotal(mPlayerHands[0]);
        Logger::info("TOTAL SCORE (D visible): {}", mDealerHand.getCards().front().getValue());
    }

    bool Round::resolvedInitGameState(Player& player) {
        if(mPlayerHands[0].isBlackjack()) {
            revealDealerHoleCard();
            if(mDealerHand.isBlackjack()) {
                Logger::info("Push (both Blackjack)");
            } else {
                Logger::info("Player Blackjack (pays 1.5x)");
                player.increaseBankroll(1.5 * player.getActiveBet());
            }
            return true;
        }

        if(mDealerHand.isBlackjack()) {
            Logger::info("Dealer Blackjack (dealer wins)");
            player.decreaseBankroll(player.getActiveBet());
            return true;
        }

        return false;
    }

    void Round::revealDealerHoleCard() {
        if(mHoleCardRevealed) {
            return;
        }

        mHoleCardRevealed = true;
        Logger::debug("D hole card revealed");
    }

    void Round::playDealerTurn() {
        revealDealerHoleCard();
        Logger::debug("Dealer turn in progress");

        while(mDealerHand.getHandTotal() < config::kDealerStandValue) {
            addCardAndPrint(mDealerHand);
        }

        printTotal(mDealerHand);
    }

    Round::PlayerOutcome Round::roundOutcome() const {
        if(mPlayerHands[0].isBust()) {
            return PlayerOutcome::bust;
        }

        if(mDealerHand.isBust()) {
            return PlayerOutcome::win;
        }

        const int playerTotal{mPlayerHands[0].getHandTotal()};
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
        switch(static_cast<char>(std::tolower(static_cast<unsigned char>(c)))) {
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
                addCardAndPrint(mPlayerHands[0]);
                printTotal(mPlayerHands[0]);
                break;
            case Action::stand:
                break;
            case Action::doubleDown:
                if(player.getBankroll() < player.getActiveBet() * 2) {
                    throw std::runtime_error("Not enough funds (double down)!");
                }
                player.doubleActiveBet();
                Logger::info("Doubled active bet to {}", player.getActiveBet());
                addCardAndPrint(mPlayerHands[0]);
                printTotal(mPlayerHands[0]);
                break;
            case Action::surrender: {
                const double halfBet{player.getActiveBet() / 2.0};
                player.decreaseBankroll(halfBet);
                Logger::info("Surrendered; lost {} (half bet)", halfBet);
                player.resetActiveBet();
                printTotal(mPlayerHands[0]);
                break;
            }
            case Action::split:
                PlayerHand& playerHand{mPlayerHands[0]};
                if(!playerHand.canSplit()) {
                    throw std::runtime_error("Cannot split this hand!");
                }
                int activeBet{playerHand.getBet()};

                if(player.getBankroll() < activeBet) {
                    throw std::runtime_error("Not enough fund (split)!");
                }

                playerHand.markAsSplit();
                player.decreaseBankroll(activeBet);
                const Card nextHandCard{playerHand.splitCard()};
                PlayerHand nextHand{nextHandCard, activeBet, true};
                mPlayerHands.push_back(std::move(nextHand));

                addCardAndPrint(mPlayerHands[0]);
                addCardAndPrint(mPlayerHands[1]);
                printTotal(mPlayerHands[0]);
                printTotal(mPlayerHands[1]);
        }
    }

    void Round::handlePlayerAction(const char choice) {
        switch(toAction(choice)) {
            case Action::hit:
                addCardAndPrint(mPlayerHands[0]);
                printTotal(mPlayerHands[0]);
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
