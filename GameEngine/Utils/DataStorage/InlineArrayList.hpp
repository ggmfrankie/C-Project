//
// Created by Stefan on 28.11.2026.
//

#pragma once
#include <cassert>
#include <stdexcept>
#include <iterator>
#include <memory>
#include <new>
#include <cstddef>
#include <utility>
#include <span>

#include "../ggmdef.hpp"

namespace ggm {
    template <typename T, u64 InlineCapacity = 0>
    class InlineArrayList {
    public:

        using value_type = T;

        constexpr InlineArrayList() :
            InlineArrayList(InlineCapacity)
        {}

        constexpr explicit InlineArrayList(u64 capacity) noexcept
        {
            if constexpr (InlineCapacity == 0) {
                mData = allocateNew(capacity);
                mCapacity = capacity;
                mIsHeap = true;
            } else {
                if (capacity <= InlineCapacity) {
                    mData = inlinePtr();
                    mCapacity = InlineCapacity;
                    mIsHeap = false;
                } else {
                    mData = allocateNew(capacity);
                    mCapacity = capacity;
                    mIsHeap = true;
                }
            }
            mSize = 0;
        }

        constexpr InlineArrayList(u64 capacity, const T& value) noexcept :
            InlineArrayList(capacity)
        {
            std::uninitialized_fill_n(mData, capacity, value);
            mSize = capacity;
        }

        constexpr InlineArrayList(InlineArrayList&& other) noexcept {
            if constexpr (InlineCapacity == 0) {
                mData = std::exchange(other.mData, nullptr);
                mSize = std::exchange(other.mSize, 0);
                mCapacity = std::exchange(other.mCapacity, 0);

            } else {
                if (other.mIsHeap) {
                    mData = other.mData;
                } else {
                    mData = inlinePtr();

                    std::uninitialized_move_n(other.mData, other.mSize, mData);
                    std::destroy_n(other.mData, other.mSize);
                }

                mIsHeap = std::exchange(other.mIsHeap, false);
                mCapacity = std::exchange(other.mCapacity, InlineCapacity);
                mSize = std::exchange(other.mSize, 0);

                other.mData = other.inlinePtr();
            }
        }

        constexpr InlineArrayList(const InlineArrayList& other) noexcept {
            if constexpr (InlineCapacity == 0) {
                mData = allocateNew(other.mCapacity);

                std::uninitialized_copy_n(other.mData, other.mSize, mData);

                mCapacity = other.mCapacity;
                mSize = other.mSize;
            } else {
                if (other.mIsHeap) {
                    mData = allocateNew(other.mCapacity);;
                } else {
                    mData = inlinePtr();
                }
                mCapacity = other.mCapacity;
                mIsHeap = other.mIsHeap;

                std::uninitialized_copy_n(other.mData, other.mSize, mData);
                mSize = other.mSize;
            }
        }

        constexpr ~InlineArrayList() noexcept {
            std::destroy_n(mData, mSize);
            if constexpr (InlineCapacity == 0) {
                operator delete(mData);
            } else {
                if (mIsHeap) operator delete(mData);
            }
        }

        constexpr InlineArrayList& operator=(InlineArrayList&& other) noexcept {
            if (this == &other) return *this;

            std::destroy_n(mData, mSize);

            if constexpr (InlineCapacity == 0) {
                operator delete(mData);
                mData = std::exchange(other.mData, nullptr);
                mSize = std::exchange(other.mSize, 0);
                mCapacity = std::exchange(other.mCapacity, 0);
            } else {
                if (mIsHeap) operator delete(mData);

                mIsHeap = std::exchange(other.mIsHeap, false);

                if (mIsHeap) {
                    mData = other.mData;
                } else {
                    mData = inlinePtr();
                    std::uninitialized_move_n(other.mData, other.mSize, mData);
                    std::destroy_n(other.mData, other.mSize);
                }

                mCapacity = std::exchange(other.mCapacity, InlineCapacity);
                mSize = std::exchange(other.mSize, 0);

                other.mData = other.inlinePtr();
            }
            return *this;
        }

        constexpr InlineArrayList& operator=(const InlineArrayList& other) noexcept {
            if (this == &other) return *this;

            std::destroy_n(mData, mSize);

            if constexpr (InlineCapacity == 0) {
                operator delete(mData);
                mData = allocateNew(other.mCapacity);

                mSize = other.mSize;
                mCapacity = other.mCapacity;
            } else {
                if (mIsHeap) operator delete(mData);

                mIsHeap = other.mIsHeap;

                if (mIsHeap) {
                    mData = allocateNew(other.mCapacity);
                } else {
                    mData = inlinePtr();
                }
            }
            std::uninitialized_copy_n(other.mData, other.mSize, mData);

            mCapacity = other.mCapacity;
            mSize = other.mSize;
            return *this;
        }

        constexpr T& add(const T& thing) {
            if (mCapacity <= mSize) grow(mCapacity*2+1);
            T* ptr = std::construct_at(&mData[mSize], thing);
            ++mSize;
            return *ptr;
        }

        constexpr T& add(T&& thing) {
            if (mCapacity <= mSize) grow(mCapacity*2+1);
            T* ptr = std::construct_at(&mData[mSize], std::move(thing));
            ++mSize;
            return *ptr;
        }

        template<typename... Args>
        constexpr T& push(Args&&... args) {
            if (mSize == mCapacity) grow(mCapacity*2+1);
            T* ptr = std::construct_at(&mData[mSize], std::forward<Args>(args)...);
            ++mSize;
            return *ptr;
        }

        template<typename Self>
        constexpr auto& front(this Self&& self) {
            return self.mData[0];
        }

        template<typename Self>
        constexpr auto& back(this Self&& self) {
            return self.mData[self.mSize - 1];
        }

        constexpr void growTo(u64 capacity) {
            if (capacity <= mCapacity) return;
            grow(capacity);
        }

        constexpr void growTo(u64 capacity, const T& value) {
            growTo(capacity);
            for (u64 i = mSize; i < capacity; ++i) {
                std::construct_at(mData + i, value);
            }
            mSize = capacity;
        }

        template<typename Self>
        constexpr auto& operator[](this Self&& self, u64 index) noexcept {
            assert(index < self.mCapacity);
            return self.mData[index];
        }

        template<typename Self>
        constexpr auto& get(this Self&& self, u64 index) {
            if (index >= self.mSize) throw std::out_of_range("Index out of bounds in InlineArrayList");
            return self.mData[index];
        }

        constexpr void clear() noexcept {
            std::destroy_n(mData, mSize);
            mSize = 0;
        }

        constexpr void fit() {
            if (!mIsHeap || mSize == mCapacity) return;

            T* oldData = mData;
            mData = static_cast<T*>(operator new(mSize * sizeof(T)));
            mCapacity = mSize;

            std::uninitialized_move_n(oldData, mSize, mData);
            std::destroy_n(oldData, mSize);
            operator delete(oldData);
        }

        template<typename Self>
        constexpr auto* data(this Self&& self) noexcept {
            return self.mData;
        }

        [[nodiscard]] constexpr bool empty() const noexcept {
            return mSize == 0;
        }

        [[nodiscard]] constexpr u64 size() const noexcept {
            return mSize;
        }

        [[nodiscard]] constexpr u64 capacity() const noexcept {
            return mCapacity;
        }

    private:
        bool mIsHeap = false;
        T* mData = nullptr;
        u64 mSize = 0;
        u64 mCapacity = 0;
        alignas(T) std::byte _inlineRaw_[sizeof(T) * InlineCapacity]{};

        static constexpr T* allocateNew(u64 capacity) {
            return static_cast<T*>(operator new(capacity * sizeof(T)));
        }

        constexpr void grow(u64 capacity) noexcept {
            T* oldData = mData;
            mCapacity = capacity;
            mData = static_cast<T *>(operator new(mCapacity * sizeof(T)));

            std::uninitialized_move_n(oldData, mSize, mData);
            std::destroy_n(oldData, mSize);

            if constexpr (InlineCapacity == 0) {
                operator delete(oldData);
            } else {
                if (mIsHeap) {
                    operator delete(oldData);
                }
                mIsHeap = true;
            }
        }

        constexpr T* inlinePtr() noexcept {
            static_assert(InlineCapacity > 0);
            return std::launder(reinterpret_cast<T*>(_inlineRaw_));
        }

    public:
        using Iterator = T*;
        using CIterator = const T*;

        constexpr Iterator begin() noexcept {return mData;}
        constexpr Iterator end() noexcept {return mData + mSize;}

        constexpr CIterator begin() const noexcept {return mData;}
        constexpr CIterator end() const noexcept {return mData + mSize;}

        constexpr CIterator cbegin() noexcept {return mData;}
        constexpr CIterator cend() noexcept {return mData + mSize;}

        using RIterator = std::reverse_iterator<Iterator>;
        using CRIterator = std::reverse_iterator<CIterator>;

        constexpr RIterator rbegin() noexcept { return RIterator(end()); }
        constexpr RIterator rend()   noexcept { return RIterator(begin()); }

        constexpr CRIterator rbegin() const noexcept { return CRIterator(end()); }
        constexpr CRIterator rend()   const noexcept { return CRIterator(begin()); }

        constexpr CRIterator crbegin() const noexcept { return CRIterator(end()); }
        constexpr CRIterator crend()   const noexcept { return CRIterator(begin()); }

        constexpr Iterator remove(Iterator first, Iterator last) {
            if (first == last) return first;
            auto newEnd = end() - (last - first);

            std::move(newEnd, end(), first);

            for (auto curr = newEnd; curr != end(); ++curr) {
                std::destroy_at(&(*curr));
            }
            mSize -= last-first;

            return first;
        }

        constexpr Iterator remove(Iterator pos) {
            auto last = end()-1;

            if (pos == last) {
                std::destroy_at(&(*last));
                --mSize;
                return end();
            }

            *pos = std::move(*last);
            std::destroy_at(&*last);
            --mSize;
            return pos;
        }

        constexpr Iterator pop() {
            auto last = end()-1;

            std::destroy_at(&(*last));
            --mSize;
            return end();
        }

        constexpr Iterator erase(Iterator first, Iterator last) {
            if (first == last) return first;

            std::move(last, end(), first);
            auto newEnd = end()- (last - first);

            for (auto curr = newEnd; curr != end(); ++curr) {
                std::destroy_at(&(*curr));
            }
            mSize -= last-first;

            return first;
        }

        constexpr Iterator erase(Iterator pos) {
            auto last = end()-1;

            if (pos == last) {
                std::destroy_at(&(*last));
                --mSize;
                return end();
            }

            std::move(pos+1, end(), pos);
            std::destroy_at(&*last);
            --mSize;
            return pos;
        }

        constexpr operator std::span<T>() {
            return {mData, mSize};
        }

        constexpr operator std::span<const T>() const {
            return {mData, mSize};
        }
    };
}
