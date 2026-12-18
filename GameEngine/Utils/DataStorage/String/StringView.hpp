//
// Created by Stefan on 17.11.2026.
//

#pragma once
#include <string>
#include <cstring>
#include <format>

#include "ggmdef.hpp"
#include "String.hpp"
#include "Debug/Assert.hpp"
#include <cassert>
#include <iterator>

#include "Memory/Memory.hpp"

namespace ggm {
    class String;

    class StringView {
        using Iterator = const char*;
        const char* mData = nullptr;
        u64 mSize = 0;

    public:
        static constexpr u64 npos = std::numeric_limits<u64>::max();

        constexpr StringView() = default;

        constexpr StringView(const std::string& other) :
            mData(other.data()),
            mSize(other.size())
        {}

        constexpr StringView(const String& other) :
            mData(other.data()),
            mSize(other.size())
        {}

        constexpr StringView(const char* cStr) :
            mData(cStr),
            mSize(std::char_traits<char>::length(cStr))
        {}

        constexpr StringView(Iterator start, u64 len) :
            mData(start),
            mSize(len)
        {}

        constexpr StringView(Iterator start, Iterator end) :
            mData(start),
            mSize([start, end]{assert(end > start); return end - start;}())
        {}

        constexpr StringView(const std::string_view sv) :
            mData(sv.data()),
            mSize(sv.size())
        {}

        constexpr operator std::string_view() {
            return {mData, mSize};
        }

        constexpr const char* data() const {
            return mData;
        }

        constexpr u64 size() const {
            return mSize;
        }

        constexpr char at(u64 index) const {
            Assert::check(index < mSize);
            return mData[index];
        }

        constexpr StringView substr(u64 start) const {
            return substr(start, mSize - start);
        }

        constexpr StringView substr(u64 start, u64 len) const {
            if not consteval { Assert::check(mSize >= start + len, {"start: {}, len: {}, mSize: {}", start, len, mSize});}
            return {mData + start, len};
        }

        constexpr void removePrefix(u64 length) {
            Assert::check(mSize >= length);
            mData += length;
        }

        constexpr void removePrefix(const char* prefix) {
            const u64 len = strlen(prefix);
            const char* it = mData + len;

            Assert::check((it - begin()) >= len);

            if (memcmp(mData, prefix, len) > 0) return;
            mData += len;
        }

        template<u64 N>
        constexpr void removePrefix(const char (&prefix)[N]) {
            const char* it = mData + (N-1);

            Assert::check((it - begin()) >= N-1);

            if (not Memory::equals(mData, prefix, N-1)) return;
            mData += (N-1);
        }

        constexpr void removePostfix(u64 length) {
            Assert::check(mSize >= length);
            mSize -= length;
        }

        constexpr void removePostfix(const char* postfix) {
            const u64 len = strlen(postfix);
            const char* it = mData + mSize-1 - len;

            Assert::check((end() - it) > len);

            if (not Memory::equals(it, postfix, len)) return;
            mSize -= len;
        }

        template<u64 N>
        constexpr void removePostfix(const char (&prefix)[N]) {
            const char* it = mData + mSize-1 - (N-1);

            Assert::check((end() - it) > N-1);

            if (not Memory::equals(it, prefix, N-1)) return;
            mSize -= (N-1);
        }

        template<u64 N>
        constexpr u64 find(const char (&pattern)[N]) const {
            for (Iterator it = begin(); it <= end() - (N-1); ++it) {
                if (Memory::equals(it, pattern, N-1)) return it - begin();
            }
            return npos;
        }

        template<u64 N>
        constexpr u64 findAfter(const char (&pattern)[N]) const {
            auto pos = find(pattern);
            return pos == npos ? npos : pos + N-1;
        }

        constexpr friend std::ostream& operator<<(std::ostream& os, const StringView& sv) {
            return os.write(sv.mData, static_cast<std::streamsize>(sv.mSize));
        }

        constexpr Iterator begin() const {return mData;}
        constexpr Iterator end() const {return mData + mSize;}
    };
} // ggm

template<>
    struct std::formatter<ggm::StringView> : std::formatter<std::string_view> {
    auto format(const ggm::StringView& sv, std::format_context& ctx) const {
        return std::formatter<std::string_view>::format(
            std::string_view(sv.data(), sv.size()), ctx
        );
    }
};
