//
// Created by ggmfrankie on 12/1/26.
//

#include "AoC1.hpp"

#include <iostream>
#include <map>
#include <span>
#include <string>

namespace AoC {
    int getMax(std::span<const short> nums) {

    }

    int getDistance(const std::string &pattern, const std::string &program) {
        const auto size = pattern.size();
        std::map<const char, int> indexMap {{'b', 4}, {'g', 3}, {'o', 1}, {'r', 0}, {'v', 5}, {'y', 2}};
        int curr = 0;
        int total = 0;

        for (const char nextChar : program) {
            const int next = indexMap[nextChar];

            total += (next <= curr) ? ((size) - (curr - next)) : next - curr;
            curr = next;

            std::cout << curr << ' ' << total << std::endl;
        }

        return total;
    }
}



