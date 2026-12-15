#include <QTest>
#include <stdexcept>
#include "config.hpp"
#include "player.hpp"

using namespace blackjack;
using Chip = Player::Chips;

namespace {
    constexpr int chipValue(Chip chip) {
        switch (chip) {
            case Chip::ten:
                return 10;
            case Chip::twentyFive:
                return 25;
            case Chip::fifty:
                return 50;
            case Chip::oneHundred:
                return 100;
        }
        return 0;
    }
}  // namespace

class TestPlayer : public QObject {
    Q_OBJECT

   private slots:

    void should_createPlayerWithDefaultValues() {
        // when
        Player player{};

        // then
        QCOMPARE(player.getActiveBet(), 0);
        QCOMPARE(player.getBankroll(), config::kInitBankroll);
        QCOMPARE(player.getDefaultWager(), config::kMinBet);
    }

    void should_returnTrue_whenBrokePlayer() {
        // given
        Player player{};
        player.decreaseBankroll(player.getBankroll());

        // when && then
        QVERIFY(player.isBroke());
    }

    void should_changeDefaultWager_success() {
        // given
        Player player{};
        Chip chip{Chip::twentyFive};
        int expectedWager{chipValue(chip)};

        // when
        player.changeDefaultWager(chip);

        // then
        QCOMPARE(player.getDefaultWager(), expectedWager);
    }

    void should_setActiveBetToDefaultWager_whenStartRoundBet_success() {
        // given
        Player player{};

        // when
        player.startRoundBet();

        // then
        QCOMPARE(player.getActiveBet(), player.getDefaultWager());
    }

    void should_decreaseBankroll_success() {
        // given
        Player player{};
        double beforeBankroll{player.getBankroll()};
        double amount{20.0};

        // when
        player.decreaseBankroll(amount);

        // when && then
        QCOMPARE(player.getBankroll(), beforeBankroll - amount);
    }

    void should_increaseBankroll_success() {
        // given
        Player player{};
        double beforeBankroll{player.getBankroll()};
        double amount{20.0};

        // when
        player.increaseBankroll(amount);

        // when && then
        QCOMPARE(player.getBankroll(), beforeBankroll + amount);
    }

    void should_resetActiveBet() {
        // given
        Player player{};
        player.startRoundBet();
        int beforeBet{player.getActiveBet()};

        // when
        player.resetActiveBet();

        // then
        QVERIFY(beforeBet > 0);
        QCOMPARE(player.getActiveBet(), 0);
    }

    void should_setDefaultWagerToMinBet_whenBankrollCoversMinBet() {
        // given
        Player player{};
        player.changeDefaultWager(Chip::fifty);

        // when
        player.resetDefaultWager();

        // then
        QCOMPARE(player.getDefaultWager(), config::kMinBet);
    }

    void should_capDefaultWagerAtBankroll_whenBankrollBelowMinBet() {
        // given
        Player player{};
        const double lowBankroll{config::kMinBet / 2.0};
        player.decreaseBankroll(player.getBankroll() - lowBankroll);

        // when
        player.resetDefaultWager();

        // then
        QCOMPARE(player.getDefaultWager(), lowBankroll);
    }

    void should_increaseActiveBet_success() {
        // given
        Player player{};
        Chip chip{Chip::oneHundred};
        int beforeBet{player.getActiveBet()};

        // when
        player.increaseActiveBet(chip);

        // then
        QCOMPARE(player.getActiveBet(), beforeBet + chipValue(chip));
    }

    void should_decreaseActiveBet_whenDecreasingAboveMinBet() {
        // given
        Player player{};
        player.increaseActiveBet(Chip::oneHundred);
        const int expectedBet{100 - chipValue(Chip::twentyFive)};

        // when
        player.decreaseActiveBet(Chip::twentyFive);

        // then
        QCOMPARE(player.getActiveBet(), expectedBet);
    }

    void should_clampActiveBetAtMinBet_whenDecreasingBelowMinBet() {
        // given
        Player player{};
        player.increaseActiveBet(Chip::twentyFive);

        // when
        player.decreaseActiveBet(Chip::oneHundred);

        // then
        QCOMPARE(player.getActiveBet(), config::kMinBet);
    }

    void should_throw_whenIncreaseActiveBetExceedsBankroll() {
        // given
        Player player{};
        player.decreaseBankroll(player.getBankroll() - 10);

        // when && then
        QVERIFY_THROWS_EXCEPTION(std::runtime_error, player.increaseActiveBet(Chip::fifty));
    }

    void should_throw_whenWagerExceedsBankroll() {
        // given
        Player player{};
        player.decreaseBankroll(player.getBankroll() - 20.0);

        // when && then
        QVERIFY_THROWS_EXCEPTION(std::runtime_error, player.changeDefaultWager(Chip::oneHundred));
    }

    void should_throw_whenStartRoundBet_andActiveBetInvalid() {
        // given
        Player player{};
        player.decreaseBankroll(player.getBankroll());

        // when && then
        QVERIFY_THROWS_EXCEPTION(std::runtime_error, player.startRoundBet());
    }

    void should_throw_whenDecreaseBankrollByNegativeAmount() {
        // given
        Player player{};

        // when && then
        QVERIFY_THROWS_EXCEPTION(std::runtime_error, player.decreaseBankroll(-1000));
    }

    void should_throw_whenAmountExceedsBankroll() {
        // given
        Player player{};
        double amount{player.getBankroll() + 50};

        // when && then
        QVERIFY_THROWS_EXCEPTION(std::runtime_error, player.decreaseBankroll(amount));
    }

    void should_throw_whenIncreaseBankrollByNegativeAmount() {
        // given
        Player player{};

        // when && then
        QVERIFY_THROWS_EXCEPTION(std::runtime_error, player.increaseBankroll(-1000));
    }
};

QTEST_MAIN(TestPlayer)
#include "playerTest.moc"
