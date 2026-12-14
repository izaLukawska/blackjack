#include <QtTest>
#include "card.hpp"

using namespace blackjack;
using Suit = blackjack::Card::Suit;
using Rank = blackjack::Card::Rank;

class TestCard : public QObject {
    Q_OBJECT

   private slots:

    void should_constructCard_success() {
        // given
        Suit suit{Suit::clubs};
        Rank rank{Rank::ace};

        // when
        Card card{suit, rank};

        // then
        QCOMPARE(card.getSuit(), suit);
        QCOMPARE(card.getRank(), rank);
    }

    void should_returnCardNumericValue_data() {
        QTest::addColumn<Rank>("rank");
        QTest::addColumn<int>("expectedValue");

        QTest::newRow("two") << Rank::two << 2;
        QTest::newRow("three") << Rank::three << 3;
        QTest::newRow("four") << Rank::four << 4;
        QTest::newRow("five") << Rank::five << 5;
        QTest::newRow("six") << Rank::six << 6;
        QTest::newRow("seven") << Rank::seven << 7;
        QTest::newRow("eight") << Rank::eight << 8;
        QTest::newRow("nine") << Rank::nine << 9;
        QTest::newRow("ten") << Rank::ten << 10;
        QTest::newRow("jack") << Rank::jack << 10;
        QTest::newRow("queen") << Rank::queen << 10;
        QTest::newRow("king") << Rank::king << 10;
        QTest::newRow("ace") << Rank::ace << 11;
    }

    void should_returnCardNumericValue() {
        // given
        QFETCH(Rank, rank);
        QFETCH(int, expectedValue);
        Card card{Suit::clubs, rank};

        // when
        int value{card.getValue()};

        // then
        QCOMPARE(value, expectedValue);
    }

    void should_returnCardStringRepresentation() {
        // given
        Card card{Suit::hearts, Rank::ten};

        // when
        std::string result{card.toString()};

        // then
        QCOMPARE(result, "10H");
    }
};

QTEST_MAIN(TestCard)
#include "cardTest.moc"
