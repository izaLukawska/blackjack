#include "round.hpp"
#include <cctype>
#include <stdexcept>
#include "config.hpp"
#include "logger.hpp"
#include "player.hpp"

namespace blackjack {
    void Round::printTotal(const bool isPlayer, const Hand& hand) {
        Logger::info("TOTAL SCORE ({}): {}", isPlayer ? "P" : "D", hand.getHandTotal());
    }

    void Round::addCardAndPrint(const bool isPlayer, Hand& hand) {
        const Card card{mShoe.drawCard()};
        if(isPlayer) {
            hand.addCard(card);
        } else {
            mDealerHand.addCard(card);
        }

        Logger::debug("{} card added: {}", isPlayer ? "P" : "D", card.toString());
    }

    void Round::dealInitCards() {
        Logger::debug("Dealing initial cards");
        for(int i{0}; i < 2; ++i) {
            addCardAndPrint(true);
            const Card dealerCard{mShoe.drawCard()};
            mDealerHand.addCard(dealerCard);

            if(i == 0) {
                Logger::debug("D upcard added: {}", dealerCard.toString());
            } else {
                Logger::debug("D hole card dealt (hidden)");
            }
        }

        printTotal(true);
        Logger::info("TOTAL SCORE (D visible): {}", mDealerHand.getCards().front().getValue());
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
            addCardAndPrint(false);
        }

        printTotal(false);
    }

    bool Round::resolvedInitGameState(Player& player) {
        if(mPlayerHand.isBlackjack()) {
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
        const char lower{static_cast<char>(std::tolower(static_cast<unsigned char>(c)))};
        switch(lower) {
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
                if(player.getBankroll() < player.getActiveBet() * 2) {
                    throw std::runtime_error("Not enough funds (double down)!");
                }
                player.doubleActiveBet();
                Logger::info("Doubled active bet to {}", player.getActiveBet());
                addCardAndPrint(true);
                printTotal(true);
                break;
            case Action::surrender: {
                const double halfBet{player.getActiveBet() / 2.0};
                player.decreaseBankroll(halfBet);
                Logger::info("Surrendered; lost {} (half bet)", halfBet);
                player.resetActiveBet();
                printTotal(true);
                break;
            }
            case Action::split:
                if(player.getBankroll() < player.getActiveBet() * 2) {
                    throw std::runtime_error("Not enough fund (split)!");
                }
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
