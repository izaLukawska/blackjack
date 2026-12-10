#include "../include/card.hpp"

namespace blackjack {
    std::string Card::toString() const {
        return rankToString() + suitToString();
    }

    std::string Card::rankToString() const {
        switch (mRank) {
            case Rank::two:   return "2";
            case Rank::three: return "3";
            case Rank::four:  return "4";
            case Rank::five:  return "5";
            case Rank::six:   return "6";
            case Rank::seven: return "7";
            case Rank::eight: return "8";
            case Rank::nine:  return "9";
            case Rank::ten:   return "10";
            case Rank::jack:  return "J";
            case Rank::queen: return "Q";
            case Rank::king:  return "K";
            case Rank::ace:   return "A";
        }
        return {};
    }

    std::string Card::suitToString() const {
        switch (mSuit) {
            case Suit::hearts:   return "H";
            case Suit::diamonds: return "D";
            case Suit::clubs:    return "C";
            case Suit::spades:   return "S";
        }
        return {};
    }

    int Card::getValue() const {
        switch(mRank) {
            case Rank::ten:
            case Rank::jack:
            case Rank::queen:
            case Rank::king:
                return 10;
            case Rank::ace:
                return 11;
            default:
                return static_cast<int>(mRank);
        }
    }
}