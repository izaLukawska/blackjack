#pragma once

#include <cstddef>

namespace blackjack::config {
    // Shoe & deck configuration
    inline constexpr std::size_t kDecksInShoe{8};
    inline constexpr std::size_t kCardsPerDeck{52};
    inline constexpr std::size_t kShoeSize{kDecksInShoe * kCardsPerDeck}; // 416 cards
    inline constexpr double kReshuffleThreshold{0.25}; // Reshuffle when 25% of shoe remains

    // Table rules
    inline constexpr int kBlackjackTarget{21};
    inline constexpr int kDealerStandValue{17};
    inline constexpr bool kHitSoft17{false}; // false = S17 (dealer stands on all 17s)
    inline constexpr double kBlackjackPayout{1.5}; // 3:2 payout for natural blackjack

    //player defaults
    inline constexpr int kMinBet{10};
    inline constexpr int kInitBankroll{1000};
}
