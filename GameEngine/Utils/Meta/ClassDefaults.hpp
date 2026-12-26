//
// Created by Stefan on 26.12.2026.
//

#pragma once

#define CLASS_DEFAULT_MOVE_ONLY(pName)\
    pName(pName&&) = default;\
    pName& operator=(pName&&) = default;\
    pName(const pName&) = delete;\
    pName& operator=(const pName&) = delete;
