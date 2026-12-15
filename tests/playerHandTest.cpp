#include <QTest>
#include <cstddef>
#include "card.hpp"
#include "playerHand.hpp"

using namespace blackjack;
using Suit = Card::Suit;
using Rank = Card::Rank;

class TestPlayerHand : public QObject {
    Q_OBJECT

   private:
    PlayerHand createDefaultHand() { return PlayerHand{Card{Suit::spades, Rank::two}, 10}; }

   private slots:

    void should_returnDefaultPlayerHand() {
        // given
        Card card{Suit::spades, Rank::two};
        int bet{10};

        // when
        PlayerHand result{card, bet};

        // then
        QVERIFY(result.getBet() == bet);
        QVERIFY(!result.getIsSplit());
        QVERIFY(result.getCards().size() == std::size_t{1});
        QVERIFY(result.getCards().at(0).toString() == card.toString());
    }

    void should_markAsSplit() {
        // given
        PlayerHand hand{createDefaultHand()};
        bool initIsSplit{hand.getIsSplit()};

        // when
        hand.markAsSplit();

        // then
        QVERIFY(!initIsSplit);
        QVERIFY(hand.getIsSplit());
    }

    void should_changeBetValue() {
        // given
        PlayerHand hand{createDefaultHand()};
        int expectedBet{20};

        // when
        hand.setBet(expectedBet);

        // then
        QCOMPARE(hand.getBet(), expectedBet);
    }
};

QTEST_MAIN(TestPlayerHand)
#include "playerHandTest.moc"
