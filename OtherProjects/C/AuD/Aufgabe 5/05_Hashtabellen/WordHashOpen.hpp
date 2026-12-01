//
// Created by ggmfrankie on 11/30/26.
//

#pragma once
#include "WordHash.h"

class WordHashOpen : public WordHash{
public:
    explicit WordHashOpen(size_t Tablesize);

    size_t hashfunction(const std::string& Text) override;

    size_t pollLastCollisionDepth() override;
};

