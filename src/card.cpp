#include "../include/card.hpp"

std::string blackjack::Card::toString() const {
    return rankToString() + suitToString();
}

std::string blackjack::Card::rankToString() const {
    switch (m_rank) {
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

std::string blackjack::Card::suitToString() const {
    switch (m_suit) {
        case Suit::hearts:   return "H";
        case Suit::diamonds: return "D";
        case Suit::clubs:    return "C";
        case Suit::spades:   return "S";
    }
    return {};
}

int blackjack::Card::getValue() const {
    switch(m_rank) {
        case Rank::ten:
        case Rank::jack:
        case Rank::queen:
        case Rank::king:
            return 10;
        case Rank::ace:
            return 11;
        default:
            return static_cast<int>(m_rank);
    }
}
