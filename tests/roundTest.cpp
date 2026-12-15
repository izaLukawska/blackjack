#include <QTest>
#include <cstddef>
#include <initializer_list>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>
#include "round.hpp"

using namespace blackjack;
using Rank = Card::Rank;
using Suit = Card::Suit;
using Chip = Player::Chips;

namespace {
    class ScriptedShoe final : public Shoe {
       public:
        explicit ScriptedShoe(std::vector<Card> cards) : mCards(std::move(cards)) {}

        Card drawCard() override {
            if (mIndex >= mCards.size()) {
                throw std::runtime_error("ScriptedShoe ran out of cards");
            }
            return mCards[mIndex++];
        }

       private:
        std::vector<Card> mCards{};
        std::size_t mIndex{0};
    };

    using ShoeFactory = ScriptedShoe (*)();

    struct TestShoes {
        static ScriptedShoe make(
            const Card p1, const Card d1, const Card p2, const Card d2, std::initializer_list<Card> extraCards = {}) {
            std::vector<Card> cards{p1, d1, p2, d2};
            cards.insert(cards.end(), extraCards.begin(), extraCards.end());
            return ScriptedShoe{std::move(cards)};
        }

        static ScriptedShoe playerSameRank() {
            return make(
                {Suit::spades, Rank::king},
                {Suit::hearts, Rank::nine},
                {Suit::spades, Rank::king},
                {Suit::diamonds, Rank::seven},
                {Card{Suit::clubs, Rank::four}, Card{Suit::diamonds, Rank::five}});
        }

        static ScriptedShoe playerBlackjack() {
            return make(
                {Suit::spades, Rank::ace},
                {Suit::hearts, Rank::nine},
                {Suit::spades, Rank::king},
                {Suit::diamonds, Rank::seven});
        }

        static ScriptedShoe bothBlackjack() {
            return make(
                {Suit::spades, Rank::ace},
                {Suit::hearts, Rank::ace},
                {Suit::spades, Rank::king},
                {Suit::hearts, Rank::queen});
        }

        static ScriptedShoe dealerBlackjack() {
            return make(
                {Suit::spades, Rank::ten},
                {Suit::hearts, Rank::ace},
                {Suit::spades, Rank::six},
                {Suit::hearts, Rank::king});
        }

        static ScriptedShoe neitherBlackjack() {
            return make(
                {Suit::spades, Rank::ten},
                {Suit::hearts, Rank::nine},
                {Suit::spades, Rank::seven},
                {Suit::hearts, Rank::eight});
        }

        static ScriptedShoe dealerDrawsToStand() {
            return make(
                {Suit::spades, Rank::ten},
                {Suit::hearts, Rank::six},
                {Suit::clubs, Rank::five},
                {Suit::diamonds, Rank::seven},
                {Card{Suit::spades, Rank::four}});
        }

        static ScriptedShoe dealerAlreadyAtStand() {
            return make(
                {Suit::spades, Rank::ten},
                {Suit::hearts, Rank::ten},
                {Suit::clubs, Rank::five},
                {Suit::diamonds, Rank::seven});
        }

        static ScriptedShoe dealerBusts() {
            return make(
                {Suit::spades, Rank::ten},
                {Suit::hearts, Rank::eight},
                {Suit::clubs, Rank::five},
                {Suit::diamonds, Rank::six},
                {Card{Suit::spades, Rank::nine}});
        }

        static ScriptedShoe playerBustsOnHit() {
            return make(
                {Suit::spades, Rank::ten},
                {Suit::hearts, Rank::nine},
                {Suit::clubs, Rank::seven},
                {Suit::diamonds, Rank::eight},
                {Card{Suit::spades, Rank::eight}});
        }

        static ScriptedShoe playerBeatsDealer() {
            return make(
                {Suit::spades, Rank::ten},
                {Suit::hearts, Rank::nine},
                {Suit::clubs, Rank::nine},
                {Suit::diamonds, Rank::eight});
        }

        static ScriptedShoe dealerBeatsPlayer() {
            return make(
                {Suit::spades, Rank::ten},
                {Suit::hearts, Rank::ten},
                {Suit::clubs, Rank::seven},
                {Suit::diamonds, Rank::eight});
        }

        static ScriptedShoe tieTotal() {
            return make(
                {Suit::spades, Rank::ten},
                {Suit::hearts, Rank::ten},
                {Suit::clubs, Rank::eight},
                {Suit::diamonds, Rank::eight});
        }

        static ScriptedShoe playerDrawsToTwentyOne() {
            return make(
                {Suit::spades, Rank::ten},
                {Suit::hearts, Rank::nine},
                {Suit::clubs, Rank::six},
                {Suit::diamonds, Rank::eight},
                {Card{Suit::spades, Rank::five}});
        }
    };

    Player makePlayerWithActiveBet(const Chip wager = Chip::fifty) {
        Player player{};
        player.changeDefaultWager(wager);
        player.startRoundBet();
        return player;
    }

    Round::PlayerOutcome outcomeAfterDealerTurn(ScriptedShoe& shoe, const int bet = 10) {
        Round round{bet, shoe};
        round.playDealerTurn();
        return round.roundOutcome(round.getPlayerHands().at(0));
    }
}  // namespace

Q_DECLARE_METATYPE(ShoeFactory)
Q_DECLARE_METATYPE(Round::PlayerOutcome)

class TestRound : public QObject {
    Q_OBJECT

   private slots:

    void should_createRoundWithInitBet() {
        // given
        const int betAmount{10};

        // when
        Round round{betAmount};
        const auto& playerHands{round.getPlayerHands()};
        const auto& playerHand{playerHands.at(0)};
        const auto& dealerCards{round.getDealerHand().getCards()};

        // then
        QCOMPARE(playerHands.size(), std::size_t{1});
        QVERIFY(!playerHand.getCards().empty());
        QCOMPARE(playerHand.getCards().size(), std::size_t{2});
        QCOMPARE(playerHand.getBet(), betAmount);
        QVERIFY(!dealerCards.empty());
        QCOMPARE(dealerCards.size(), std::size_t{2});
    }

    void should_returnTrue_whenPlayerHasBlackjackOnly() {
        // given
        Player player{makePlayerWithActiveBet()};
        const int activeBet{player.getActiveBet()};
        ScriptedShoe shoe{TestShoes::playerBlackjack()};
        Round round{activeBet, shoe};

        // when
        const bool resolved{round.resolvedInitGameState()};

        // then
        QVERIFY(resolved);
    }

    void should_returnTrue_whenBothHaveBlackjack() {
        // given
        Player player{makePlayerWithActiveBet()};
        const int activeBet{player.getActiveBet()};
        ScriptedShoe shoe{TestShoes::bothBlackjack()};
        Round round{activeBet, shoe};

        // when
        const bool resolved{round.resolvedInitGameState()};

        // then
        QVERIFY(resolved);
    }

    void should_returnTrue_whenDealerHasBlackjackOnly() {
        // given
        Player player{makePlayerWithActiveBet()};
        const int activeBet{player.getActiveBet()};
        ScriptedShoe shoe{TestShoes::dealerBlackjack()};
        Round round{activeBet, shoe};

        // when
        const bool resolved{round.resolvedInitGameState()};

        // then
        QVERIFY(resolved);
    }

    void should_returnFalse_whenNeitherHasBlackjack() {
        // given
        Player player{makePlayerWithActiveBet()};
        const int activeBet{player.getActiveBet()};
        ScriptedShoe shoe{TestShoes::neitherBlackjack()};
        Round round{activeBet, shoe};

        // when
        const bool resolved{round.resolvedInitGameState()};

        // then
        QVERIFY(!resolved);
    }

    void should_drawCardsUntilStandValue_whenDealerTotalIsBelowStandValue() {
        // given
        ScriptedShoe shoe{TestShoes::dealerDrawsToStand()};
        Round round{10, shoe};

        // when
        round.playDealerTurn();

        // then
        const Hand dealerHand{round.getDealerHand()};
        QCOMPARE(dealerHand.getCards().size(), std::size_t{3});
        QCOMPARE(dealerHand.getHandTotal(), 17);
        QVERIFY(!dealerHand.isBust());
    }

    void should_notDrawCards_whenDealerTotalAlreadyMeetsStandValue() {
        // given
        ScriptedShoe shoe{TestShoes::dealerAlreadyAtStand()};
        Round round{10, shoe};

        // when
        round.playDealerTurn();

        // then
        const Hand dealerHand{round.getDealerHand()};
        QCOMPARE(dealerHand.getCards().size(), std::size_t{2});
        QCOMPARE(dealerHand.getHandTotal(), 17);
    }

    void should_stopAndMarkBust_whenDealerDrawsPastTwentyOne() {
        // given
        ScriptedShoe shoe{TestShoes::dealerBusts()};
        Round round{10, shoe};

        // when
        round.playDealerTurn();

        // then
        const Hand dealerHand{round.getDealerHand()};
        QCOMPARE(dealerHand.getCards().size(), std::size_t{3});
        QCOMPARE(dealerHand.getHandTotal(), 23);
        QVERIFY(dealerHand.isBust());
    }

    void should_returnBust_whenPlayerHandExceedsTwentyOne() {
        // given
        Player player{};
        ScriptedShoe shoe{TestShoes::playerBustsOnHit()};
        Round round{10, shoe};
        round.handlePlayerInitAction('h', player);

        // when
        const Round::PlayerOutcome outcome{round.roundOutcome(round.getPlayerHands().at(0))};

        // then
        QCOMPARE(outcome, Round::PlayerOutcome::bust);
    }

    void should_returnWin_whenDealerBustsAndPlayerDoesNot() {
        // given
        ScriptedShoe shoe{TestShoes::dealerBusts()};

        // when
        const Round::PlayerOutcome outcome{outcomeAfterDealerTurn(shoe)};

        // then
        QCOMPARE(outcome, Round::PlayerOutcome::win);
    }

    void should_returnExpectedOutcome_whenComparingHandTotals_data() {
        QTest::addColumn<ShoeFactory>("makeShoe");
        QTest::addColumn<Round::PlayerOutcome>("expectedOutcome");

        QTest::newRow("player_beats_dealer")
            << static_cast<ShoeFactory>(&TestShoes::playerBeatsDealer) << Round::PlayerOutcome::win;
        QTest::newRow("dealer_beats_player")
            << static_cast<ShoeFactory>(&TestShoes::dealerBeatsPlayer) << Round::PlayerOutcome::loss;
        QTest::newRow("equal_totals_push")
            << static_cast<ShoeFactory>(&TestShoes::tieTotal) << Round::PlayerOutcome::push;
    }

    void should_returnExpectedOutcome_whenComparingHandTotals() {
        // given
        QFETCH(ShoeFactory, makeShoe);
        QFETCH(Round::PlayerOutcome, expectedOutcome);
        ScriptedShoe shoe{makeShoe()};

        // when
        const Round::PlayerOutcome actual{outcomeAfterDealerTurn(shoe)};

        // then
        QCOMPARE(actual, expectedOutcome);
    }

    void should_returnExpectedLabel_whenConvertingPlayerOutcomeToString() {
        QCOMPARE(Round::toString(Round::PlayerOutcome::win), std::string_view{"Player won"});
        QCOMPARE(Round::toString(Round::PlayerOutcome::loss), std::string_view{"Player lost"});
        QCOMPARE(Round::toString(Round::PlayerOutcome::bust), std::string_view{"Player busted"});
        QCOMPARE(Round::toString(Round::PlayerOutcome::push), std::string_view{"Push"});
        QCOMPARE(Round::toString(Round::PlayerOutcome::surrendered), std::string_view{"Player surrendered"});
        QCOMPARE(Round::toString(Round::PlayerOutcome::playerBlackjack), std::string_view{"Player Blackjack"});
    }

    void should_drawCard_whenHandleHitAction() {
        // given
        Player player{};
        ScriptedShoe shoe{TestShoes::playerDrawsToTwentyOne()};
        Round round{10, shoe};

        // when
        round.handlePlayerInitAction('H', player);

        // then
        QCOMPARE(round.getPlayerHands().at(0).getCards().size(), std::size_t{3});
        QCOMPARE(round.getPlayerHands().at(0).getHandTotal(), 21);
    }

    void should_keepHandUnchanged_whenHandleStandAction() {
        // given
        Player player{};
        ScriptedShoe shoe{TestShoes::neitherBlackjack()};
        Round round{10, shoe};

        // when
        round.handlePlayerInitAction('s', player);

        // then
        QCOMPARE(round.getPlayerHands().at(0).getCards().size(), std::size_t{2});
        QCOMPARE(round.getPlayerHands().at(0).getHandTotal(), 17);
    }

    void should_markSurrendered_whenHandleSurrenderInitAction() {
        // given
        Player player{makePlayerWithActiveBet()};
        ScriptedShoe shoe{TestShoes::neitherBlackjack()};
        Round round{player.getActiveBet(), shoe};

        // when
        round.handlePlayerInitAction('r', player);

        // then
        QVERIFY(round.getPlayerHands().at(0).getIsSurrendered());
        QCOMPARE(round.roundOutcome(round.getPlayerHands().at(0)), Round::PlayerOutcome::surrendered);
    }

    void should_doubleActiveBet_whenHandleDoubleDownAction_success() {
        // given
        Player player{makePlayerWithActiveBet()};
        const int initBet{player.getActiveBet()};
        ScriptedShoe shoe{TestShoes::playerDrawsToTwentyOne()};
        Round round{player.getActiveBet(), shoe};

        // when
        round.handlePlayerInitAction('d', player);

        // then
        QCOMPARE(round.getPlayerHands().at(0).getCards().size(), std::size_t{3});
        QCOMPARE(round.getPlayerHands().at(0).getBet(), initBet * 2);
    }

    void should_returnTotalActiveBetSum() {
        // given
        ScriptedShoe shoe{TestShoes::neitherBlackjack()};
        int expected{10};
        Round round{expected, shoe};

        // when
        int actual{round.totalActiveBetSum()};

        // then
        QCOMPARE(actual, expected);
    }

    void should_splitHand_whenHandleSplitAction_success() {
        // given
        Player player{makePlayerWithActiveBet()};
        const int activeBet{player.getActiveBet()};
        ScriptedShoe shoe{TestShoes::playerSameRank()};
        Round round{activeBet, shoe};

        // when
        round.handlePlayerAction('p', 0, player);

        // then
        QCOMPARE(round.getPlayerHands().size(), std::size_t{2});
        QVERIFY(round.getPlayerHands().at(0).getIsSplit());
        QCOMPARE(round.getPlayerHands().at(0).getBet(), activeBet);
        QCOMPARE(round.getPlayerHands().at(1).getBet(), activeBet);
        QCOMPARE(round.totalActiveBetSum(), activeBet * 2);
    }

    void should_throw_whenHandleSplitInsufficentFunds() {
        // given
        Player player{makePlayerWithActiveBet()};
        player.decreaseBankroll(901);
        ScriptedShoe shoe{TestShoes::playerSameRank()};
        Round round{player.getActiveBet(), shoe};

        // when && then
        QVERIFY(round.getPlayerHands().at(0).canSplit());
        QVERIFY_THROWS_EXCEPTION(std::runtime_error, round.handlePlayerAction('p', 0, player));
    }

    void should_throw_whenHandleSplitActionAndRankMismatch() {
        // given
        Player player{};
        ScriptedShoe shoe{TestShoes::neitherBlackjack()};
        Round round{player.getActiveBet(), shoe};

        // when && then
        QVERIFY(!round.getPlayerHands().at(0).canSplit());
        QVERIFY_THROWS_EXCEPTION(std::runtime_error, round.handlePlayerAction('p', 0, player));
    }

    void should_throw_whenHandleSurrenderAction() {
        // given
        Player player{};
        ScriptedShoe shoe{TestShoes::neitherBlackjack()};
        Round round{player.getActiveBet(), shoe};

        // when && then
        QVERIFY(!round.getPlayerHands().at(0).canSplit());
        QVERIFY_THROWS_EXCEPTION(std::runtime_error, round.handlePlayerAction('r', 0, player));
    }
};

QTEST_MAIN(TestRound)
#include "roundTest.moc"
