#pragma once

#include <string>
#include <variant>

namespace blackjack {
    enum class Suit {
        hearts, diamonds, clubs, spades
    };

    enum class Rank {
        // Underlying value starts at 2 (2-10 match face values), auto-incrementing to ace (14)
        two = 2, three, four, five, six, seven, eight, nine, ten, jack, queen, king, ace
    };

    enum class TurnAction {
        hit, stand, doubleDown, split, surrender
    };

    enum class RoundOutcome {
        playerBlackjack, playerWin, dealerWin, push, playerBust, dealerBust, surrendered
    };

    enum class Participant {
        player, dealer
    };

    struct CardDealtEvent {
        Participant recipient{};
        std::string cardName{};
        bool faceDown{};
    };

    struct HandSplitEvent {
        std::string cardName{};
        int newHandIndex{};
    };

    struct BustEvent {
        Participant participant{};
        int finalTotal{};
    };

    struct PayoutEvent {
        RoundOutcome roundOutcome{};
        double netAmount{};
    };

    struct ShuffleEvent {};

    using GameEvent = std::variant<CardDealtEvent, HandSplitEvent, BustEvent, PayoutEvent, ShuffleEvent>;
}