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

    void should_returnCardStringRepresentation_data() {
        QTest::addColumn<Suit>("suit");
        QTest::addColumn<Rank>("rank");
        QTest::addColumn<std::string>("expected");

        // All suits (hearts already covered, plus diamonds, clubs, spades)
        QTest::newRow("ten_of_hearts") << Suit::hearts << Rank::ten << std::string{"10H"};
        QTest::newRow("ten_of_diamonds") << Suit::diamonds << Rank::ten << std::string{"10D"};
        QTest::newRow("ten_of_clubs") << Suit::clubs << Rank::ten << std::string{"10C"};
        QTest::newRow("ten_of_spades") << Suit::spades << Rank::ten << std::string{"10S"};

        // All remaining ranks
        QTest::newRow("two_of_clubs") << Suit::clubs << Rank::two << std::string{"2C"};
        QTest::newRow("three_of_clubs") << Suit::clubs << Rank::three << std::string{"3C"};
        QTest::newRow("four_of_clubs") << Suit::clubs << Rank::four << std::string{"4C"};
        QTest::newRow("five_of_clubs") << Suit::clubs << Rank::five << std::string{"5C"};
        QTest::newRow("six_of_clubs") << Suit::clubs << Rank::six << std::string{"6C"};
        QTest::newRow("seven_of_clubs") << Suit::clubs << Rank::seven << std::string{"7C"};
        QTest::newRow("eight_of_clubs") << Suit::clubs << Rank::eight << std::string{"8C"};
        QTest::newRow("nine_of_clubs") << Suit::clubs << Rank::nine << std::string{"9C"};
        QTest::newRow("jack_of_clubs") << Suit::clubs << Rank::jack << std::string{"JC"};
        QTest::newRow("queen_of_clubs") << Suit::clubs << Rank::queen << std::string{"QC"};
        QTest::newRow("king_of_clubs") << Suit::clubs << Rank::king << std::string{"KC"};
        QTest::newRow("ace_of_clubs") << Suit::clubs << Rank::ace << std::string{"AC"};
    }

    void should_returnCardStringRepresentation() {
        // given
        QFETCH(Suit, suit);
        QFETCH(Rank, rank);
        QFETCH(std::string, expected);
        Card card{suit, rank};

        // when
        std::string result{card.toString()};

        // then
        QCOMPARE(result, expected);
    }
};

QTEST_MAIN(TestCard)
#include "cardTest.moc"
