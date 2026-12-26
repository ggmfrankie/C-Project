//
// Created by Stefan on 25.12.2026.
//

#include "Test.hpp"

#include <algorithm>

#include "../TestElement.hpp"
#include "GUI/GuiElement/ElementHandle.h"
#include "Utils/Logging/Logging.h"

#define TEST(condition, msg...) if(!(condition)) ERROR_(msg)

namespace ggm::Test {
    void testGui() {
        TestElement a{};

        const ElementHandle original = a.getHandle();

        TEST(original.ID != ElementHandle_NULL.ID,
             "TestElement initialization failed");

        {
            TestElement b{std::move(a)};

            TEST(a.getHandle().ID == ElementHandle_NULL.ID,
                 "Move constructor did not invalidate source");

            TEST(b.getHandle().ID == original.ID,
                 "Move constructor did not transfer handle");

            {
                TestElement c{std::move(b)};

                TEST(b.getHandle().ID == ElementHandle_NULL.ID,
                     "Second move did not invalidate source");

                TEST(c.getHandle().ID == original.ID,
                     "Second move did not transfer handle");
            }

            // c is destroyed here; ID should be deleted exactly once.
        }

        // a and b are moved-from; neither should delete anything.
    }
}
