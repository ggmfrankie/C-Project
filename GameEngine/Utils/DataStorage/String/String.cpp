//
// Created by ggmfrankie on 11/17/26.
//

#include "String.hpp"

#include <ranges>

#include "../ArrayList.hpp"
#include "StringView.hpp"

namespace ggm {
    namespace {
        void test() {
            std::string stst {"sdasd"};
            String s = "323";
            String s2 = stst;
            s.append("it is working");

            const String sds = "asda";
            auto& c = sds[4];

            auto b = s2.contains("asda");

        }
    }

    String::String(const String &other) :
        mData(other.mData)
    {}

    String::String(String &&other) noexcept :
        mData(std::move(other.mData))
    {}

    size_t String::size() const {
        return mData.size();
    }

    size_t String::capacity() const {
        return mData.capacity();
    }

    const char* String::data() const {
        return mData.data();
    }

    const char* String::cStr() const {
        return mData.c_str();
    }

    String String::substr(size_t from) const {
        return {mData.substr(from)};
    }

    String String::substr(size_t from, size_t to) const {
        return {mData.substr(from, to)};
    }

    bool String::isEmpty() const {
        return mData.empty();
    }

    auto String::split(char delim) {
        ArrayList<StringView> out {size() / 10};

        for (auto&& part : *this | std::views::split(delim)) {
            const auto it = part.begin();
            if (it == part.end())
                continue;

            auto* ptr = &*it;

            size_t len = 0;
            for (auto jt = it; jt != part.end(); ++jt)
                ++len;

            out.insert(ptr, len);
        }

        return out;
    }
} // ggm