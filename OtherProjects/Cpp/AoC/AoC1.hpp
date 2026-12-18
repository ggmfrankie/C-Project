//
// Created by ggmfrankie on 12/1/26.
//

#pragma once
#include <string>

#include "ggmdef.hpp"

namespace AoC {
    int getDistance(const std::string &pattern, const std::string &program);

    std::string getPassword(const std::string& input, const size_t pwStart, const size_t pwLen);
    std::string getPasswordFast(const std::string& input, const size_t pwStart, const size_t pwLen);

    ggm::i64 getId(std::ifstream& program, ggm::i64 start);
}
