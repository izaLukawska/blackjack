#include <QtTest>
#include "card.hpp"

using namespace blackjack;
using Suit = blackjack::Card::Suit;
using Rank = blackjack::Card::Rank;

class TestHand : public QObject {
    Q_OBJECT

   private slots:

    void initialState() { Card card{Suit::clubs, Rank::ace}; }
};

QTEST_MAIN(TestHand)
#include "cardTest.moc"
