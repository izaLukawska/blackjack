#include <QTest>
#include <cstddef>
#include <stdexcept>
#include <string>
#include <vector>
#include "card.hpp"
#include "deck.hpp"

using namespace blackjack;

namespace {
    std::vector<std::string> snapshotCardStrings(const std::vector<Card>& cards) {
        std::vector<std::string> result;
        result.reserve(cards.size());
        for (const Card& card : cards) {
            result.push_back(card.toString());
        }
        return result;
    }

    void emptyDeck(Deck& deck) {
        while (deck.cardsInDeck() > 0) {
            deck.drawCard();
        }
    }
}  // namespace

class TestDeck : public QObject {
    Q_OBJECT

   private slots:

    void should_return52_whenCardsInDeck() {
        // given
        Deck deck{};
        std::size_t expectedCount{52};

        // when
        std::size_t actualCount{deck.cardsInDeck()};

        // then
        QCOMPARE(actualCount, expectedCount);
    }

    void should_returnDrawedCard() {
        // given
        Deck deck{};
        Card expectedCard{deck.getCards().back()};

        // when
        Card actualCard{deck.drawCard()};

        // then
        QCOMPARE(actualCard.getRank(), expectedCard.getRank());
        QCOMPARE(actualCard.getSuit(), expectedCard.getSuit());
        QCOMPARE(deck.cardsInDeck(), std::size_t{51});
    }

    void should_changeCardsOrder_whenShuffle() {
        // given
        Deck deck{};
        const std::vector<std::string> beforeOrder = snapshotCardStrings(deck.getCards());

        // when
        deck.shuffle();
        const std::vector<std::string> afterOrder = snapshotCardStrings(deck.getCards());

        // then
        QCOMPARE(afterOrder.size(), beforeOrder.size());
        QVERIFY(afterOrder != beforeOrder);

        std::vector<std::string> sortedBefore = beforeOrder;
        std::vector<std::string> sortedAfter = afterOrder;
        std::ranges::sort(sortedBefore);
        std::ranges::sort(sortedAfter);
        QVERIFY(sortedAfter == sortedBefore);
    }

    void should_throwException_whenDrawCard_andEmptyDeck() {
        // given
        Deck deck{};
        emptyDeck(deck);

        // when && then
        QVERIFY_THROWS_EXCEPTION(std::out_of_range, deck.drawCard());
    }
};

QTEST_MAIN(TestDeck)
#include "deckTest.moc"
