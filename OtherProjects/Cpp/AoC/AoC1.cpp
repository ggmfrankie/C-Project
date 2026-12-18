//
// Created by ggmfrankie on 12/1/26.
//

#include "AoC1.hpp"

#include <assert.h>
#include <complex>
#include <iostream>
#include <ranges>
#include <map>
#include <span>
#include <string>
#include <print>
#include <fstream>
#include <charconv>

#include "ggmdef.hpp"
#include "DataStorage/String/StringView.hpp"

namespace AoC {
    using namespace ggm;

    int getDistance(const std::string &pattern, const std::string &program) {
        const auto size = pattern.size();
        std::map<const char, int> indexMap {{'b', 4}, {'g', 3}, {'o', 1}, {'r', 0}, {'v', 5}, {'y', 2}};
        int curr = 0;
        int total = 0;

        for (const char nextChar : program) {
            const int next = indexMap[nextChar];

            total += (next <= curr) ? ((size) - (curr - next)) : next - curr;
            curr = next;
        }

        return total;
    }

    std::string getPassword(const std::string& input, const size_t pwStart, const size_t pwLen) {
        std::string out = input;

        for (size_t curr = 0; out.size() < pwStart + pwLen; ++curr) {
            std::cout << out << " " << curr <<'\n';
            auto start = out.begin() + curr;
            auto readPart = std::string_view {&*out.cbegin(), 2*curr +1};
            std::cout << (readPart) << "\n\n";
            out += (std::span{start, start + curr + 1} | std::views::reverse | std::ranges::to<std::string>());
        }

        return out.substr(pwStart-1, pwLen);
    }

    int sum(int i) {
        return (i*(i+1))/2;
    }

    int invSum(int sum) {
        return (std::sqrt(8*sum+1) - 1) / 2;
    }

    std::string getPasswordFast(const std::string& input, const size_t pwStart, const size_t pwLen) {
        std::string out = input;
        /**
         *  required length = invSum(pwEnd) +
         *
         */

        auto invSumV = invSum(pwStart + pwLen);
        u64 size = invSumV * 2;
        out.reserve(size);

        int index = 0;

        while (index <= size) {
            auto start = out.begin() + index;
            auto append = std::span{start, start + 2*index};
            index += append.size();
            out += append | std::views::reverse | std::ranges::to<std::string>();
        }

        size = out.size();

        while (size < pwStart) {
            index += 2;
            size += index;
        }

        std::string pw {};
        pw.reserve(pwLen);

        return out;
    }

    i64 getId(std::ifstream& program, i64 start) {
        i64 accumulator = start;

        const auto getNum = [&](StringView line, u64 first) {
            const char* curr = line.begin() + first;

            if (*curr == '-') ++curr;
            while (std::isdigit(*curr)) ++curr;
            i64 num = 0;

            //std::string_view numstr {line.begin() + first, curr};
            std::from_chars(line.begin() + first, curr, num);

            //std::println("\nLine: '{}'\n {} => {}", line, numstr, num);
            return num;
        };

        const auto evalIf = [&](StringView line) {
            if (const auto it = line.findAfter(" if "); it != StringView::npos) {
                const char comparator = line.at(it + 4);

                const i64 num = getNum(line, it + 6);

                switch (comparator) {
                    case '<':
                        return accumulator < num;
                    case '>':
                        return accumulator > num;
                    default:
                        std::unreachable();
                }
            } else {
                return true;
            }
        };

        const auto adder = [&](StringView line) {
            if (not evalIf(line)) {
                std::println("Expression |{}| did not execute. (Acc was {})", line, accumulator);
                return;
            }

            const i64 num = getNum(line, line.findAfter(" + "));
            const i64 temp = num + accumulator;
            std::println("Before: {}\n |{}| vs |{} + {}|\nAfter: {}", accumulator, line.substr(5), accumulator, num, temp);
            accumulator = temp;
        };

        const auto subtractor = [&](StringView line) {
            if (not evalIf(line)) {
                std::println("Expression |{}| did not execute. (Acc was {})", line, accumulator);
                return;
            }

            const i64 num = getNum(line, 6);
            const i64 temp = num - accumulator;
            std::println("Before: {}\n |{}| vs |{} - {}|\nAfter: {}", accumulator, line.substr(5), num, accumulator, temp);
            accumulator = temp;
        };

        for (std::string line; std::getline(program, line);) {

            if (line [6] == 'a') adder(line); else subtractor(line);
        }

        return accumulator;
    }
}
