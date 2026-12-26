#include "CSparseSet.h"
#include <stdlib.h>
#include <string.h>
#include "../Logging/Logging.h"
#include "CArrayList.h"

static constexpr size_t SparseSet_NULL = SIZE_MAX;

static void _SparseSet_resizeIndices(SparseSet* set, size_t newCapacity){
    size_t* toData = realloc(set->indices.toData, newCapacity * sizeof(size_t));
    size_t* fromData = realloc(set->indices.fromData, newCapacity * sizeof(size_t));
    if (toData == nullptr || fromData == nullptr) ERROR_("Reallocation failed");
    set->indices.toData = toData;
    set->indices.fromData = fromData;
    set->indices.capacity = newCapacity;
}   

static void _SparseSet_resizeData(SparseSet* set, size_t newCapacity) {
    void* newData = realloc(set->data.m, newCapacity * set->VALUE_SIZE);
    if (newData == nullptr) ERROR_("Reallocation failed");
    set->data.m = newData;
    set->data.capacity = newCapacity;
}

static int _getOffset(const SparseSet* set, int idx){
    return idx * set->VALUE_SIZE;
}

SparseSet _SparseSet_new(size_t valueSize, size_t capacity) {
    void* data = malloc(capacity * valueSize);
    if (data == nullptr) goto Error;

    size_t* indices = malloc(capacity * sizeof(size_t));
    if (indices == nullptr) goto Error;
    memset(indices, (int)SparseSet_NULL, capacity * sizeof(size_t));

    size_t* reverseIndices = malloc(capacity * sizeof(size_t));
    if (reverseIndices == nullptr) goto Error;
    memset(reverseIndices, (int)SparseSet_NULL, capacity * sizeof(size_t));

    return (SparseSet){
        .VALUE_SIZE = valueSize,
        .aFreeList = nullptr,
        .data = {.size = 0, .capacity = capacity, .m = data}, 
        .indices = {.capacity = capacity, .toData = indices, .fromData = reverseIndices}
    };

    Error:
    ERROR_("Sparse Set allocation failed");
}

void SparseSet_delete(SparseSet* set){
    free(set->data.m);
    free(set->indices.toData);
    free(set->indices.fromData);
    arrFree(set->aFreeList);
    memset(set, 0, sizeof(SparseSet));
}

ssize_t _SparseSet_add(SparseSet *set, const void *value) {
    size_t id;
    if (arrIsEmpty(set->aFreeList)) {
        if (set->numElements == set->indices.capacity) {
            _SparseSet_resizeIndices(set, set->indices.capacity*2);
        }
        id = set->indices.nextId++;
    } else {
        id = arrPop(set->aFreeList);
    }

    if (set->data.size == set->data.capacity) _SparseSet_resizeData(set, set->data.capacity*2);

    const size_t index = set->data.size++;
    memcpy(&set->data.m[_getOffset(set, index)], value, set->VALUE_SIZE);

    set->indices.toData[id] = index;
    set->indices.fromData[index] = id;

    set->numElements++;
    return id;
}

void SparseSet_remove(SparseSet *set, size_t id) {
    TODO_("Implement");
}

void SparseSet_remove_keepOrder(SparseSet *set, size_t id) {
    if (id >= set->indices.capacity) ERROR_("Index %llu out of bounds for size %llu", id, set->indices.capacity);

    const size_t toData = set->indices.toData[id];

    if (toData == SparseSet_NULL)
        ERROR_("Id %llu already freed", id);

    Log_trace("Deleted Element: %zu", id);

    const size_t removedIndex = toData;
    set->indices.toData[id] = SparseSet_NULL;
    set->indices.fromData[removedIndex] = SparseSet_NULL;

    const size_t length = set->data.size - removedIndex - 1;
    if (removedIndex < set->data.size - 1) {
        memmove(
            set->data.m + _getOffset(set, removedIndex), 
            set->data.m + _getOffset(set, removedIndex + 1),
            length * set->VALUE_SIZE
        );

        memmove(
            set->indices.fromData + (removedIndex), 
            set->indices.fromData + (removedIndex + 1),
            length * sizeof(size_t)
        );
    }
    
    --set->data.size;

    for (size_t i = removedIndex; i < set->data.size; ++i) {
        --set->indices.toData[set->indices.fromData[i]];
    }

    --set->numElements;
    arrPush(set->aFreeList, id);
}

void* _SparseSet_get(const SparseSet *set, size_t id) {
    if (id >= set->indices.capacity) {
        ERROR_("Index %zu out of bounds for size %zu", id, set->numElements);
    }

    const size_t index = set->indices.toData[id];

    if (index == SparseSet_NULL) {
        ERROR_("Element with index %zu does not exist", index);
    }

    return &set->data.m[index * set->VALUE_SIZE];
}
