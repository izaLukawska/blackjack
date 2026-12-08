#include "deck.hpp"

#include <array>
#include <stdexcept>

#include "config.hpp"

namespace blackjack {
    namespace {
        constexpr std::array kAllSuits{
            Card::Suit::clubs,
            Card::Suit::diamonds,
            Card::Suit::hearts,
            Card::Suit::spades,
        };

        constexpr std::array kAllRanks{
            Card::Rank::ace,
            Card::Rank::two,
            Card::Rank::three,
            Card::Rank::four,
            Card::Rank::five,
            Card::Rank::six,
            Card::Rank::seven,
            Card::Rank::eight,
            Card::Rank::nine,
            Card::Rank::ten,
            Card::Rank::jack,
            Card::Rank::queen,
            Card::Rank::king,
        };

        static_assert(kAllSuits.size() * kAllRanks.size() == config::kCardsPerDeck, "Invalid deck card count");

        std::mt19937 makeSeededRng() {
            std::random_device rd{};
            std::array entropy{rd(), rd(), rd(), rd(), rd(), rd(), rd(), rd()};
            std::seed_seq seeds(entropy.begin(), entropy.end());

            return std::mt19937{seeds};
        }
    }

    Deck::Deck() : mRng{makeSeededRng()} {
        mCards.reserve(config::kCardsPerDeck);

        for(Card::Suit suit : kAllSuits) {
            for(Card::Rank rank : kAllRanks) {
                mCards.emplace_back(suit, rank); // emplace to avoid making temp Card object
            }
        }
    }

    Card Deck::drawCard() {
        if(mCards.empty()) {
            throw std::out_of_range("Draw card failed (empty deck)");
        }

        Card drawn{mCards.back()};
        mCards.pop_back();

        return drawn;
    }
}
