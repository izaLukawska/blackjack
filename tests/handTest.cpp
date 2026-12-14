#include <QTest>
#include <cstddef>
#include <stdexcept>
#include <vector>
#include "hand.hpp"

using namespace blackjack;

using Suit = blackjack::Card::Suit;
using Rank = blackjack::Card::Rank;

class TestHand : public QObject {
    Q_OBJECT

   private slots:
    void should_returnHandTotal() {
        // given
        Hand hand{};
        Card card1{Suit::clubs, Rank::four};
        Card card2{Suit::diamonds, Rank::queen};
        hand.addCard(card1);
        hand.addCard(card2);
        int expectedTotal{card1.getValue() + card2.getValue()};

        // when
        int actualTotal{hand.getHandTotal()};

        // then
        QCOMPARE(actualTotal, expectedTotal);
    }

    void should_addCardToHand() {
        // given
        Hand hand{};
        Card card1{Suit::clubs, Rank::four};

        // when
        hand.addCard(card1);

        // then
        std::vector<Card> handCards{hand.getCards()};
        QCOMPARE(handCards.size(), 1);
        QCOMPARE(hand.getCards().back().toString(), card1.toString());
    }

    void should_resetHand() {
        // given
        Hand hand{};
        Card card1{Suit::clubs, Rank::four};
        Card card2{Suit::diamonds, Rank::queen};
        hand.addCard(card1);
        hand.addCard(card2);
        std::size_t beforeHandSize{hand.getCards().size()};

        // when
        hand.reset();

        // then
        QCOMPARE(beforeHandSize, 2);
        QVERIFY(hand.getCards().empty());
    }

    void should_returnTrue_whenIsBlackjack() {
        // given
        Hand hand{};
        Card card1{Suit::clubs, Rank::ace};
        Card card2{Suit::diamonds, Rank::queen};
        hand.addCard(card1);
        hand.addCard(card2);

        // when
        bool result{hand.isBlackjack()};

        // then
        QCOMPARE(result, true);
    }

    void should_returnTrue_whenHandBust() {
        // given
        Hand hand{};
        Card card{Suit::diamonds, Rank::queen};
        hand.addCard(card);
        hand.addCard(card);
        hand.addCard(card);

        // when
        bool result{hand.isBust()};

        // then
        QCOMPARE(result, true);
    }

    void should_returnTrue_whenCanSplit_andSameRankCards() {
        // given
        Hand hand{};
        Card card1{Suit::clubs, Rank::ace};
        hand.addCard(card1);
        hand.addCard(card1);

        // when
        bool result{hand.canSplit()};

        // then
        QCOMPARE(result, true);
    }

    void should_returnBackCard_when_slitHand_success() {
        // given
        Hand hand{};
        Card card1{Suit::clubs, Rank::ace};
        Card card2{Suit::spades, Rank::ace};
        hand.addCard(card1);
        hand.addCard(card2);

        // when
        Card result{hand.splitCard()};

        // then
        QCOMPARE(result.toString(), card2.toString());
    }

    void should_throwException_whenSplitHand_withDifferentRanks() {
        // given
        Hand hand{};
        Card card1{Suit::clubs, Rank::ace};
        Card card2{Suit::diamonds, Rank::queen};
        hand.addCard(card1);
        hand.addCard(card2);

        // when && then
        QVERIFY_THROWS_EXCEPTION(std::logic_error, hand.splitCard());
    }
};

QTEST_MAIN(TestHand)
#include "handTest.moc"
