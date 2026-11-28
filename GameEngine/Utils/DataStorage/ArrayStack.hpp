\usepackage{amssymb}
\usepackage{amssymb}
\usepackage{amssymb}
\usepackage{amssymb}
\usepackage{amssymb}//
// Created by Stefan on 28.11.2026.
//

#pragma once
#include <initializer_list>
#include <memory>
#include <type_traits>

#include "ggmdef.hpp"
#include "Debug/Assert.hpp"
#include "Debug/Exception.hpp"
#include "Memory/Memory.hpp"

namespace ggm {
    template<typename T, u64 N>
    class ArrayStack {
        using SizeType =
            std::conditional_t<N <= UINT8_MAX,  u8,
            std::conditional_t<N <= UINT16_MAX, u16,
            std::conditional_t<N <= UINT32_MAX, u32, u64>>>;

        union Slot {
            u8 empty;
            T value;

            constexpr Slot() : empty() {}
            constexpr ~Slot() {}
        };

        Slot mData[N];
        SizeType mSize = 0;

    public:

        struct iterator {
            Slot* slot;

            constexpr T& operator*() const noexcept {
                return slot->value;
            }

            constexpr iterator& operator++() noexcept {
                ++slot;
                return *this;
            }

            constexpr iterator operator++(int) noexcept {
                auto copy = *this;
                ++(*this);
                return copy;
            }

            constexpr iterator operator+(u64 i) {
                return {slot + i};
            }

            constexpr iterator operator-(u64 i) {
                return {slot - i};
            }

            constexpr T* operator->() const noexcept {
                return std::addressof(slot->value);
            }

            auto operator<=>(const iterator&) const = default;
        };

        constexpr ArrayStack() = default;

        constexpr ArrayStack(std::initializer_list<T> list) :
            mSize(list.size())
        {
            Memory::uninitializedCopy(list.begin(), list.end(), mData);
        }

        constexpr ~ArrayStack() {
            clear();
        }

        constexpr void push(const T& thing) {
            if (mSize == N) throw Exception{{"Array Stack with size {} cant fit more elements", N}};
            std::construct_at(&mData[mSize].value, thing);
            ++mSize;
        }

        constexpr void push(T&& thing) {
            if (mSize == N) throw Exception{{"Array Stack with size {} cant fit more elements", N}};
            std::construct_at(&mData[mSize].value, std::move(thing));
            ++mSize;
        }

        template<typename... Args>
        constexpr void insert(Args&&... args) {
            if (mSize == N) throw Exception{{"Array Stack with size {} cant fit more elements", N}};
            std::construct_at(&mData[mSize].value, std::forward<Args>(args)...);
            ++mSize;
        }

        template<typename Self>
        constexpr auto& operator[](this Self&& self, SizeType index) {
            Assert::check(index < self.mSize);
            return self.mData[index].value;
        }

        template<typename Self>
        constexpr auto& front(this Self&& self) {
            return *self.begin();
        }

        template<typename Self>
        constexpr auto& back(this Self&& self) {
            return *(self.end()-1);
        }

        constexpr u64 size() const {
            return static_cast<u64>(mSize);
        }

        template<typename Self>
        constexpr auto begin(this Self&& self) {
            return iterator{self.mData};
        }

        template<typename Self>
        constexpr auto end(this Self&& self) {
            return self.begin() + self.mSize;
        }

        constexpr void pop() {
            Assert::check(mSize > 0);
            if constexpr (!std::is_trivially_copyable_v<T>) std::destroy_at(&mData[--mSize].value);
        }

        constexpr void clear() {
            while (mSize > 0) {
                pop();
            }
        }

        constexpr u64 capacity() const {
            return N;
        }
    };
} // ggm
