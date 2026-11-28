//
// Created by Stefan on 24.10.2026.
//

#pragma once
#include <concepts>
#include <iostream>
#include <source_location>

#include "Message.hpp"
#include "Os/FileIO.hpp"

namespace ggm::Assert {
    [[noreturn]] constexpr void fail(const std::source_location& loc, std::string_view msg) {
        std::cerr << std::format(
                "[ASSERT FAILED]: {}:{} {}\n",
                FileIO::Path(loc.file_name()).filename().string(),
                loc.line(),
                msg
            );
        std::exit(-1);
    }

    void openGlLoaded(const std::source_location& loc = std::source_location::current());

    template<std::predicate<> Callable>
    constexpr void run(Callable callable, Message&& message = {}, const std::source_location& loc = std::source_location::current()) {
        if (callable()) return;
        fail(loc, std::move(message.data));
    }

    template<std::convertible_to<bool> Expression>
        requires (!std::predicate<Expression>)
    constexpr void check(Expression expression, Message&& message = {}, const std::source_location& loc = std::source_location::current()) {
        if (expression) return;
        fail(loc, std::move(message.data));
    }
}
