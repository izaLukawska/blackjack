#include <QTest>
#include <cstddef>
#include "card.hpp"
#include "config.hpp"
#include "shoe.hpp"

using namespace blackjack;
using Suit = Card::Suit;
using Rank = Card::Rank;

namespace {
    void drawCards(Shoe& shoe, std::size_t count) {
        while (count > 0 && shoe.cardCount() > 0) {
            (void)shoe.drawCard();
            --count;
        }
    }

    void emptyShoe(Shoe& shoe) {
        while (shoe.cardCount() > 0) {
            (void)shoe.drawCard();
        }
    }
}  // namespace

class TestShoe : public QObject {
    Q_OBJECT

   private slots:

    void should_retrunDrawedCard() {
        // given
        Shoe shoe{};
        Card expected{shoe.getCards().back()};

        // when
        Card actual{shoe.drawCard()};

        // then
        QCOMPARE(actual.toString(), expected.toString());
    }

    void should_refillShoeToFullSize() {
        // given
        Shoe shoe{};
        shoe.drawCard();
        shoe.drawCard();

        // when
        shoe.refill();

        // then
        QCOMPARE(shoe.cardCount(), config::kShoeSize);
    }

    void should_returnTrue_whenNeedsReshuffle() {
        // given
        Shoe shoe{};
        const auto threshold{static_cast<std::size_t>(config::kShoeSize * config::kReshuffleThreshold)};
        const std::size_t cardsToDraw{shoe.cardCount() >= threshold ? (shoe.cardCount() - threshold + 1) : 0};
        drawCards(shoe, cardsToDraw);

        // when
        const bool result{shoe.needsReshuffle()};

        // then
        QVERIFY(result);
    }

    void should_throwException_whenDrawFromEmptyShoe() {
        // given
        Shoe shoe{};
        emptyShoe(shoe);

        // when && then
        QVERIFY_THROWS_EXCEPTION(std::out_of_range, shoe.drawCard());
    }
};

QTEST_MAIN(TestShoe);
#include "shoeTest.moc"
