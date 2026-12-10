#include "game.hpp"

int main() {
    blackjack::Game game{blackjack::LogLevel::debug};
    game.run();
    return 0;
}
