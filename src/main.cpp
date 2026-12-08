#include <iostream>
#include "card.hpp"
#include "hand.hpp"

int main() {
    using blackjack::Card;
    using blackjack::Hand;

    // 1. Natural Blackjack (Ace + King = 21 with 2 cards)
    Hand blackjackHand;
    blackjackHand.addCard(Card{Card::Suit::spades, Card::Rank::ace});
    blackjackHand.addCard(Card{Card::Suit::hearts, Card::Rank::king});
    std::cout << "Blackjack hand -> isBlackjack: " << blackjackHand.isBlackjack()
              << ", isBust: " << blackjackHand.isBust() << '\n';

    // 2. Ace downgrade (Ace + 9 + 5 -> 25 raw, adjusted to 15)
    Hand aceHand;
    aceHand.addCard(Card{Card::Suit::clubs, Card::Rank::ace});
    aceHand.addCard(Card{Card::Suit::diamonds, Card::Rank::nine});
    aceHand.addCard(Card{Card::Suit::spades, Card::Rank::five});
    std::cout << "Ace hand (A, 9, 5) -> isBlackjack: " << aceHand.isBlackjack()
              << ", isBust: " << aceHand.isBust() << '\n';

    // 3. Bust hand (10 + 7 + 8 = 25)
    Hand bustHand;
    bustHand.addCard(Card{Card::Suit::hearts, Card::Rank::ten});
    bustHand.addCard(Card{Card::Suit::clubs, Card::Rank::seven});
    bustHand.addCard(Card{Card::Suit::diamonds, Card::Rank::eight});
    std::cout << "Bust hand (10, 7, 8) -> isBust: " << bustHand.isBust() << '\n';

    // 4. Reset clears cards
    bustHand.reset();
    std::cout << "After reset -> isBust: " << bustHand.isBust() << '\n';

    return 0;
}