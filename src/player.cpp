#include "player.hpp"

#include <stdexcept>

namespace blackjack {
    constexpr int Player::toValue(const Chips chip) {
        switch(chip) {
            case Chips::ten:
                return 10;
            case Chips::twentyFive:
                return 25;
            case Chips::fifty:
                return 50;
            case Chips::oneHundred:
                return 100;
            default:
                throw std::runtime_error("Invalid chip");
        }
    }

    void Player::changeDefaultWager(const Chips chip) {
        const int value{toValue(chip)};
        if(value < config::kMinBet) {
            throw std::runtime_error("Default wager below minimum bet");
        }
        if(value > mBankroll) {
            throw std::runtime_error("Default wager exceeds bankroll");
        }

        mDefaultWager = value;
    }

    void Player::startRoundBet() {
        if(mActiveBet == 0) {
            mActiveBet = mDefaultWager;
        }

        if(mActiveBet < config::kMinBet || mActiveBet > mBankroll) {
            throw std::runtime_error("Invalid active bet for round");
        }
    }

    void Player::doubleActiveBet() {
        if(mActiveBet <= 0 || mActiveBet * 2 > mBankroll) {
            throw std::runtime_error("Insufficient bankroll to double down");
        }

        mActiveBet *= 2;
    }

    void Player::resetActiveBet() {
        mActiveBet = 0;
    }

    void Player::resetDefaultWager() {
        mDefaultWager = (config::kMinBet <= mBankroll) ? config::kMinBet : mBankroll;
    }

    void Player::increaseActiveBet(const Chips chip) {
        const int addAmount{toValue(chip)};

        if(mActiveBet + addAmount > mBankroll) {
            throw std::runtime_error("Bet exceeds bankroll");
        }

        mActiveBet += addAmount;
    }

    void Player::decreaseActiveBet(const Chips chip) {
        const int subAmount{toValue(chip)};
        mActiveBet = std::max(config::kMinBet, mActiveBet - subAmount);
    }
}
