#include "round.hpp"
#include <cctype>
#include <stdexcept>
#include <cstddef>
#include "config.hpp"
#include "logger.hpp"
#include "player.hpp"

namespace blackjack {

    void Round::initRound(const int initialBet) {
        mPlayerHands.emplace_back();
        mPlayerHands[0].setBet(initialBet);
        dealInitCards();
    }

    Round::Round(const int initialBet) : mShoe(mDefaultShoe) { initRound(initialBet); }

    Round::Round(const int initialBet, Shoe& shoe) : mShoe(shoe) { initRound(initialBet); }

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

    bool Round::resolvedInitGameState() {
        if (mPlayerHands[0].isBlackjack()) {
            revealDealerHoleCard();
            if (mDealerHand.isBlackjack()) {
                Logger::info("Push (both Blackjack)");
            } else {
                Logger::info("Player Blackjack (pays 1.5x)");
            }
            return true;
        }

        if (mDealerHand.isBlackjack()) {
            Logger::info("Dealer Blackjack (dealer wins)");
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

    Round::PlayerOutcome Round::roundOutcome(const PlayerHand& playerHand) const {
        if (playerHand.getIsSurrendered()) {
            return PlayerOutcome::surrendered;
        }

        if (playerHand.isBust()) {
            return PlayerOutcome::bust;
        }

        if(mDealerHand.isBust()) {
            return PlayerOutcome::win;
        }

        const int playerTotal{playerHand.getHandTotal()};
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
            case PlayerOutcome::surrendered:
                return "Player surrendered";
            case PlayerOutcome::playerBlackjack:
                return "Player Blackjack";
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
            case Action::doubleDown: {
                PlayerHand& hand{mPlayerHands[0]};
                handleDoubleDownAction(hand, player);
                Logger::info("Doubled hand {} bet to {}", 0, hand.getBet());
                break;
            }
            case Action::surrender: {
                mPlayerHands[0].markAsSurrendered();
                Logger::info("Hand 0 surrendered");
                printTotal(mPlayerHands[0]);
                break;
            }
            case Action::split: {
                handleSplitAction(0, player);
                break;
            }
        }
    }

    void Round::handlePlayerAction(const char choice, const std::size_t handIdx, const Player& player) {
        PlayerHand& hand{mPlayerHands.at(handIdx)};

        switch(toAction(choice)) {
            case Action::hit:
                addCardAndPrint(hand);
                printTotal(hand);
                break;
            case Action::stand:
                break;
            case Action::doubleDown: {
                handleDoubleDownAction(hand, player);
                Logger::info("Doubled hand {} bet to {}", handIdx, hand.getBet());
                break;
            }
            case Action::surrender:
                throw std::runtime_error("Surrender is not allowed after initial action!");
            case Action::split:
                handleSplitAction(handIdx, player);
                break;
        }
    }

    void Round::handleSplitAction(const std::size_t handIdx, const Player& player) {
        PlayerHand& playerHand{mPlayerHands[handIdx]};
        if(!playerHand.canSplit()) {
            throw std::runtime_error("Cannot split this hand!");
        }
        int activeBet{playerHand.getBet()};

        if(player.getBankroll() < activeBet * 2) {
            throw std::runtime_error("Not enough fund (split)!");
        }

        playerHand.markAsSplit();
        const Card nextHandCard{playerHand.splitCard()};
        PlayerHand nextHand{nextHandCard, activeBet, true};
        const std::size_t nextHandIdx{handIdx + 1};
        mPlayerHands.insert(
            mPlayerHands.begin() + static_cast<std::ptrdiff_t>(nextHandIdx),
            std::move(nextHand)
        );

        addCardAndPrint(mPlayerHands[handIdx]);
        addCardAndPrint(mPlayerHands[nextHandIdx]);
        printTotal(mPlayerHands[handIdx]);
        printTotal(mPlayerHands[nextHandIdx]);
    }

    void Round::handleDoubleDownAction(PlayerHand& hand, const Player& player) {
        if(hand.getCards().size() != 2) {
            throw std::runtime_error("Double down not allowed on this hand!");
        }

        const int doubledBet{hand.getBet() * 2};
        if(player.getBankroll() < doubledBet) {
            throw std::runtime_error("Not enough funds for DD");
        }

        hand.setBet(doubledBet);

        addCardAndPrint(hand);
        printTotal(hand);
    }

    int Round::totalActiveBetSum() const {
        int sum{};

        for(const PlayerHand& playerHand : mPlayerHands) {
            sum += playerHand.getBet();
        }

        return sum;
    }
}
