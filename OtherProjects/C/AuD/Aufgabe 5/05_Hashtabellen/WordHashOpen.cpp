//
// Created by ggmfrankie on 11/30/26.
//

#include "WordHashOpen.hpp"

#include <stdexcept>
#include <utility>

WordHashOpen::WordHashOpen(size_t Tablesize) :
    WordHash(Tablesize)
{}

size_t WordHashOpen::hashfunction(const std::string &Text) {
    size_t hash = WordHash::hashfunction(Text);
    size_t amount = 0;

    for (; ({ const auto curr = operator[](hash); curr and curr->getText() != Text;}); (void)({++hash %= Tablesize, ++amount; if (amount == Tablesize) throw std::runtime_error("Hashtable is full :-(");})){}

    mCollisions = amount;
    return hash;
}

size_t WordHashOpen::pollLastCollisionDepth() {
    return std::exchange(mCollisions, 0);
}
