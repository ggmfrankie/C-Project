//
// Created by Stefan on 04.12.2026.
//

#pragma once
#include <stddef.h>
#include <stdint.h>
#include  <unistd.h>

typedef struct ElementHandle {
    size_t ID;
} ElementHandle;

constexpr ElementHandle ElementHandle_NULL = {.ID = 0};
