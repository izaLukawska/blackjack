#include "shoe.hpp"

#include "config.hpp"
#include "deck.hpp"
#include "random.hpp"

namespace blackjack {
    Shoe::Shoe() : mRng{makeSeededRng()} {
        refill();
    }

    void Shoe::refill() {
        mShoe.clear();
        mShoe.reserve(config::kShoeSize);

        for(std::size_t i{0}; i < config::kDecksInShoe; ++i) {
            Deck deck{};
            while(deck.cardsInDeck() > 0) {
                mShoe.push_back(deck.drawCard());
            }
        }

        shuffle();
    }

    Card Shoe::drawCard() {
        if(mShoe.empty()) {
            throw std::out_of_range("Cannot draw card: shoe is empty");
        }

        Card drawn{mShoe.back()};
        mShoe.pop_back();
        return drawn;
    }
}
