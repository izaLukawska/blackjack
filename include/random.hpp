#pragma once

#include <array>
#include <random>

namespace blackjack {

    inline std::mt19937 makeSeededRng() {
        std::random_device rd{};
        std::array entropy{rd(), rd(), rd(), rd(), rd(), rd(), rd(), rd()};
        std::seed_seq seeds(entropy.begin(), entropy.end());

        return std::mt19937{seeds};
    }

}