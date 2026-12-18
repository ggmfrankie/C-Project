//
// Created by ggmfrankie on 8/13/26.
//
#pragma once
#include <coroutine>
#include <exception>
#include <string>
#include <variant>

#include "EventLoop.hpp"

namespace ggm {
    template<typename T>
    struct Task {
        struct promise_type {
            std::conditional_t<
                std::is_void_v<T>,
                std::monostate,
                T
            > mValue;
            std::coroutine_handle<> mContinuation;

            Task get_return_object() {
                auto handle = Handle::from_promise(*this);
                EventLoop::submit(handle, EventLoop::Execution::MAIN);
                return Task {handle};
            }

            std::suspend_always initial_suspend() noexcept {return {};}
            auto final_suspend() noexcept {
                struct FinalAwaiter {
                    bool await_ready() noexcept {return false;}

                    std::coroutine_handle<> await_suspend(std::coroutine_handle<promise_type> h) noexcept {
                        return h.promise().mContinuation;
                    }

                    void await_resume() noexcept {}
                };

                return FinalAwaiter{};
            }

            void return_value(T result)
                requires (not std::is_void_v<T>)
            {
                mValue = std::move(result);
            }

            void return_void()
                requires std::is_void_v<T>
            {}

            void unhandled_exception() {
                std::terminate();
            }
        };

        using Handle = std::coroutine_handle<promise_type>;
        Handle mHandle;

        bool await_ready() const noexcept {
            return mHandle.done();
        }

        std::coroutine_handle<> await_suspend(std::coroutine_handle<> continuation) noexcept {
            mHandle.promise().mContinuation = continuation;
            return mHandle;
        }

        auto await_resume() {
            if constexpr (std::is_void_v<T>) {
                return;
            } else {
                return mHandle.promise().value;
            }
        }

        ~Task() {
            if (mHandle) mHandle.destroy();
        }
    };
} // ggm
