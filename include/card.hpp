#pragma once
#include <string>

namespace blackjack {
    class Card {
        public:
            enum class Suit {
                hearts, diamonds, clubs, spades
            };

            enum class Rank {
                // Underlying value starts at 2 (2-10 match face values), auto-incrementing to ace (14)
                two = 2, three, four, five, six, seven, eight, nine, ten, jack, queen, king, ace
            };

            Card(const Suit& suit, const Rank& rank) : mSuit(suit), mRank(rank) {}

            const Suit& getSuit() const {
                return mSuit;
            }

            const Rank& getRank() const {
                return mRank;
            }

            int getValue() const;

            std::string toString() const;

        private:
            Suit mSuit{};

            Rank mRank{};

            std::string rankToString() const;

            std::string suitToString() const;
    };
}
