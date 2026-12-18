//
// Created by ertls on 23.02.2026.
//

#pragma once

#include <cstring>
#include <memory>
#include <new>
#include <utility>
#include <span>

#include "LazyStream.hpp"
#include "../ggmdef.hpp"
#include "Debug/Assert.hpp"
#include "Debug/Exception.hpp"

namespace ggm {
    template<typename T>
    class ArrayList {
        T* mData = nullptr;
        u64 mSize = 0;
        u64 mCapacity = 0;

        static constexpr T* allocate(u64 capacity) {
            return static_cast<T*>(operator new(capacity * sizeof(T), std::align_val_t{alignof(T)}));
        }

        static constexpr void deallocate(T* ptr) {
            if (ptr) operator delete(ptr, std::align_val_t{alignof(T)});
        }

        constexpr void resize(u64 capacity) noexcept {
            T* oldData = mData;
            mData = allocate(capacity);
            mCapacity = capacity;

            if constexpr (std::is_trivially_copyable_v<T>) {
                std::memcpy(mData, oldData, mSize * sizeof(T));
            } else {
                std::uninitialized_move_n(oldData, mSize, mData);
                std::destroy_n(oldData, mSize);
            }

            deallocate(oldData);
        }

    public:

        using value_type = T;
        using reference  = T&;
        using pointer    = T*;
        using iterator   = T*;

        constexpr ArrayList() = default;

        constexpr explicit ArrayList(u64 capacity) :
            mData(allocate(capacity)),
            mCapacity(capacity)
        {}

        constexpr ArrayList(ArrayList&& other) noexcept :
            mData(std::exchange(other.mData, nullptr)),
            mSize(std::exchange(other.mSize, 0)),
            mCapacity(std::exchange(other.mCapacity, 0))
        {}

        constexpr ArrayList(const ArrayList& other) :
            mData([&] {
               T* newData = allocate(other.mCapacity);
                if constexpr (std::is_trivially_copyable_v<T>) {
                    std::memcpy(newData, other.mData, other.mSize * sizeof(T));
                } else {
                    std::uninitialized_copy_n(other.mData, other.mSize, newData);
                }
                return newData;
            }()),
            mSize(other.mSize),
            mCapacity(other.mCapacity)
        {}

        constexpr ArrayList(u64 capacity, const T& value) :
            ArrayList(capacity)
        {
            std::uninitialized_fill_n(mData, capacity, value);
            mSize = capacity;
        }

        constexpr ArrayList& operator=(const ArrayList& other) noexcept {
            if constexpr (!std::is_trivially_copyable_v<T>) std::destroy_n(mData, mSize);

            deallocate(mData);
            mData = allocate(other.mCapacity);

            std::uninitialized_copy_n(other.mData, other.mSize, mData);

            mSize = other.mSize;
            mCapacity = other.mCapacity;

            return *this;
        }

        constexpr ArrayList& operator=(std::initializer_list<T> other) noexcept {
            if constexpr (!std::is_trivially_copyable_v<T>) std::destroy_n(mData, mSize);

            deallocate(mData);

            mData = allocate(other.capacity());

            std::uninitialized_copy_n(other.mData, other.mSize, mData);

            mSize = other.mSize;
            mCapacity = other.mCapacity;

            return *this;
        }

        constexpr ArrayList& operator=(ArrayList&& other) noexcept {
            if constexpr (!std::is_trivially_copyable_v<T>) std::destroy_n(mData, mSize);

            deallocate(mData);
            mData = std::exchange(other.mData, nullptr);
            mSize = std::exchange(other.mSize, 0);
            mCapacity = std::exchange(other.mCapacity, 0);

            return *this;
        }

        /*
        template<std::ranges::input_range Range>
            requires (not std::is_lvalue_reference_v<Range>) && std::constructible_from<T, std::ranges::range_reference_t<Range>> && (not std::same_as<std::remove_cvref_t<Range>, ArrayList>)
        constexpr ArrayList& operator=(Range&& range) {
            if constexpr (!std::is_trivially_copyable_v<T>) std::destroy_n(mData, mSize);

            deallocate(mData);

        }
        */

        constexpr ~ArrayList() {
            if constexpr (!std::is_trivially_copyable_v<T>) std::destroy_n(mData, mSize);
            deallocate(mData);
        }

        // Insertions

        constexpr void push(const T& thing) {
            if (mSize == mCapacity) resize((mCapacity ?: 8) * 2);
            std::construct_at(mData + mSize, thing);
            ++mSize;
        }

        constexpr void push(T&& thing) {
            if (mSize == mCapacity) resize((mCapacity ?: 8) * 2);
            std::construct_at(mData + mSize, std::move(thing));
            ++mSize;
        }

        template<typename... Args>
        constexpr void insert(Args&&... args) {
            if (mSize == mCapacity) resize((mCapacity ?: 8) * 2);
            std::construct_at(&mData[mSize], std::forward<Args>(args)...);
            ++mSize;
        }

        // Accessors

        template<typename Self>
        constexpr auto& front(this Self&& self) {
            return self.mData[0];
        }

        template<typename Self>
        constexpr auto& back(this Self&& self) {
            return self.mData[self.mSize - 1];
        }

        template<typename Self>
        constexpr auto* data(this Self&& self) noexcept {
            return self.mData;
        }

        template<typename Self>
        constexpr auto& operator[](this Self&& self, u64 index) noexcept {
            Assert::check(index < self.mCapacity);
            return self.mData[index];
        }

        template<typename Self>
        constexpr auto& get(this Self&& self, u64 index) {
            if (index >= self.mSize) throw Exception({"Index [{}] out of bounds in InlineArrayList", index});
            return self.mData[index];
        }

        [[nodiscard]] constexpr bool isEmpty() const noexcept {
            return mSize == 0;
        }

        [[nodiscard]] constexpr u64 size() const noexcept {
            return mSize;
        }

        [[nodiscard]] constexpr u64 capacity() const noexcept {
            return mCapacity;
        }

        // Operations

        constexpr void clear() {
            if constexpr (!std::is_trivially_copyable_v<T>) std::destroy_n(mData, mSize);
            mSize = 0;
        }

        constexpr void pop() {
            auto last = end()-1;
            if constexpr (!std::is_trivially_copyable_v<T>) std::destroy_at(last);
            --mSize;
        }

        constexpr void eraseSwap(iterator it) noexcept {
            Assert::check(end() > it);
            auto last = end()-1;
            if (it == last) return pop();

            *it = std::move(*last);
            std::destroy_at(last);
            --mSize;
        }

        constexpr void eraseSwap(u64 index) noexcept {
            eraseSwap(begin() + index);
        }

        constexpr operator std::span<T>() {
            return {mData, mSize};
        }

        constexpr operator std::span<const T>() const {
            return {mData, mSize};
        }

        constexpr void growTo(u64 capacity) {
            Assert::check(mCapacity < capacity);
            resize(capacity);
        }

        constexpr void growTo(u64 capacity, const T& value) {
            growTo(capacity);
            std::uninitialized_fill_n(mData + mSize, capacity - mSize, value);
            mSize = capacity;
        }

        // Iterators
        template<typename Self>
        constexpr auto begin(this Self&& self) {
            return self.mData;
        }

        template<typename Self>
        constexpr auto end(this Self&& self) {
            return self.mData + self.mSize;
        }

        constexpr auto stream() {
            return LazyStream {*this};
        }
    };
} // ggm