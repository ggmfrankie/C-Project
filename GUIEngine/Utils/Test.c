#include "Test.h"
#include "DataStructures/CArrayList.h"
#include "DataStructures/Hashing/CHashMap.h"
#include "DataStructures/CSparseSet.h"
#include "DataStructures/String/CStr.h"
#include "Os/Time.h"
#include <stdio.h>
#include <string.h>

#include "DataStructures/Hashing/CHashTable.h"
#include "DataStructures/String/CSStringView.h"
#include "Json/CJson.h"
#include "Macros/Defer.h"
#include "OtherProjects/C/Extern/CVector.h"

#define TEST(condition, msg...) if(!(condition)) ERROR_(msg)


// Enable to manually verify aborting behavior (double-remove / get-removed-id).
// Disabled by default because ERROR_ aborts the whole test run.
#define RUN_ABORTING_SPARSESET_TESTS 0

static void Test_cString() {
    Str empty = strNew(8);
    TEST(empty != nullptr, "strNew should allocate memory");
    TEST(strLen(empty) == 0, "new string length expected 0, got %zu", strLen(empty));
    TEST(strCap(empty) == 8, "new string capacity expected 8, got %zu", strCap(empty));
    TEST(strIsEmpty(empty), "new string should be empty");
    TEST(!strIsFull(empty), "new string with spare capacity should not be full");
    TEST(strcmp(empty, "") == 0, "new string content expected empty, got '%s'", empty);
    strFree(&empty);
    TEST(empty == nullptr, "strDelete should null the pointer");

    defer(strFree) Str copy = strNew_copy("hello");
    TEST(copy != nullptr, "strNew_copy should allocate memory");
    TEST(strcmp(copy, "hello") == 0, "strNew_copy content mismatch, got '%s'", copy);
    TEST(strLen(copy) == 5, "strNew_copy length expected 5, got %zu", strLen(copy));
    TEST(strCap(copy) == 5, "strNew_copy capacity expected 5, got %zu", strCap(copy));
    TEST(!strIsEmpty(copy), "copied string should not be empty");
    TEST(strIsFull(copy), "copied string should be full when cap == len");
    TEST(strAt(copy, 0) == 'h', "strAt(copy, 0) expected 'h', got '%c'", strAt(copy, 0));
    TEST(strAt(copy, 4) == 'o', "strAt(copy, 4) expected 'o', got '%c'", strAt(copy, 4));

    defer(strFree) Str copyn = strNew_copyn("truncate", 4);
    TEST(copyn != nullptr, "strNew_copyn should allocate memory");
    TEST(strcmp(copyn, "trun") == 0, "strNew_copyn content mismatch, got '%s'", copyn);
    TEST(strLen(copyn) == 4, "strNew_copyn length expected 4, got %zu", strLen(copyn));
    TEST(strCap(copyn) == 4, "strNew_copyn capacity expected 4, got %zu", strCap(copyn));

    defer(strFree) Str formatted = strNew_sprintf("%s %d %.1f", "value", 42, 3.5f);
    TEST(formatted != nullptr, "strNew_sprintf should allocate memory");
    TEST(strcmp(formatted, "value 42 3.5") == 0, "strNew_sprintf content mismatch, got '%s'", formatted);
    TEST(strLen(formatted) == strlen("value 42 3.5"), "strNew_sprintf length mismatch, got %zu", strLen(formatted));
    TEST(strCap(formatted) == strlen("value 42 3.5"), "strNew_sprintf capacity mismatch, got %zu", strCap(formatted));

    defer(strFree) Str prefixSource = strNew_copy("prefix-value");
    defer(strFree) Str prefix = strNew_copy("prefix");
    defer(strFree) Str wrongPrefix = strNew_copy("value");
    defer(strFree) Str tooLongPrefix = strNew_copy("prefix-value-extra");
    TEST(strStartsWith(prefixSource, prefix), "strStartsWith should detect valid prefix");
    TEST(!strStartsWith(prefixSource, wrongPrefix), "strStartsWith should reject invalid prefix");
    TEST(!strStartsWith(prefixSource, tooLongPrefix), "strStartsWith should reject longer prefix");

    defer(strFree) Str concatLeft = strNew_copy("left");
    defer(strFree) Str concatRight = strNew_copy("-right");
    defer(strFree) Str combined = strConcat(concatLeft, concatRight);
    TEST(combined != nullptr, "strConcat should allocate memory");
    TEST(strcmp(combined, "left-right") == 0, "strConcat content mismatch, got '%s'", combined);
    TEST(strLen(combined) == 10, "strConcat length expected 10, got %zu", strLen(combined));
    TEST(strCap(combined) == 10, "strConcat capacity expected 10, got %zu", strCap(combined));

    defer(strFree) Str appendFormatted = strNew(32);
    strAppend_sprintf(&appendFormatted, "%s", "prefix");
    strAppend_sprintf(&appendFormatted, "-%d", 7);
    TEST(strcmp(appendFormatted, "prefix-7") == 0, "strAppend_sprintf content mismatch, got '%s'", appendFormatted);
    TEST(strLen(appendFormatted) == 8, "strAppend_sprintf length expected 8, got %zu", strLen(appendFormatted));
    TEST(strCap(appendFormatted) >= 8, "strAppend_sprintf should retain enough capacity, got %zu", strCap(appendFormatted));

    defer(strFree) Str appendGrow = strNew(4);
    strAppend_sprintf(&appendGrow, "%s", "abcdef");
    TEST(strcmp(appendGrow, "abcdef") == 0, "strAppend_sprintf should grow capacity, got '%s'", appendGrow);
    TEST(strLen(appendGrow) == 6, "grown append length expected 6, got %zu", strLen(appendGrow));
    TEST(strCap(appendGrow) >= 6, "grown append capacity expected >= 6, got %zu", strCap(appendGrow));

    defer(strFree) Str fit = strNew(16);
    strAppend_sprintf(&fit, "%s", "data");
    TEST(strCap(fit) == 16, "pre-fit capacity expected 16, got %zu", strCap(fit));
    strFit(&fit);
    TEST(strcmp(fit, "data") == 0, "strFit should preserve content, got '%s'", fit);
    TEST(strLen(fit) == 4, "strFit length expected 4, got %zu", strLen(fit));
    TEST(strCap(fit) == 4, "strFit capacity expected 4, got %zu", strCap(fit));

    defer(strFree) Str cleared = strNew_copy("erase me");
    strClear(cleared);
    TEST(strcmp(cleared, "") == 0, "strClear should empty the string, got '%s'", cleared);
    TEST(strLen(cleared) == 0, "strClear length expected 0, got %zu", strLen(cleared));
    TEST(strCap(cleared) == 8, "strClear should keep capacity, got %zu", strCap(cleared));
    TEST(strIsEmpty(cleared), "strClear should leave the string empty");

    defer(strFree) Str cConcat = cstrConcat("foo", "bar");
    TEST(cConcat != nullptr, "cstrConcat should allocate memory");
    TEST(strcmp(cConcat, "foobar") == 0, "cstrConcat content mismatch, got '%s'", cConcat);
    TEST(strLen(cConcat) == 6, "cstrConcat length expected 6, got %zu", strLen(cConcat));

    char buffer[16];
    cstrbConcat(buffer, sizeof(buffer), "foo", "bar");
    TEST(strcmp(buffer, "foobar") == 0, "cstrbConcat content mismatch, got '%s'", buffer);

    defer(strFree) Str cAppendAt = strNew_copy("Hllo");
    strAppendAt(&cAppendAt, 'e', 1);
    TEST(strcmp(cAppendAt, "Hello") == 0, "cAppendAt did not work, got '%s'", cAppendAt);


    INFO_("CString methods not exercised here because they are not implemented or abort: strAppend, strCopy, strSplit");
}

static void Test_sparseSet_edgeCases() {
    SparseSet set = SparseSet_new(int, 2);

    // Fill initial capacity.
    size_t id0 = SparseSet_add(&set, 100);
    size_t id1 = SparseSet_add(&set, 200);
    TEST(id0 == 0, "id0 expected 0, got %zu", id0);
    TEST(id1 == 1, "id1 expected 1, got %zu", id1);

    // Growth case: adding a third element should keep mappings/data valid.
    size_t id2 = SparseSet_add(&set, 300);
    TEST(id2 == 2, "id2 expected 2 after growth, got %zu", id2);
    TEST(set.numElements == 3, "numElements expected 3 after growth insert, got %zu", set.numElements);
    TEST(set.data.size == 3, "data.size expected 3 after growth insert, got %zu", set.data.size);

    TEST(*SparseSet_get(&set, 0, int) == 100, "id0 value expected 100, got %d", *SparseSet_get(&set, 0, int));
    TEST(*SparseSet_get(&set, 1, int) == 200, "id1 value expected 200, got %d", *SparseSet_get(&set, 1, int));
    TEST(*SparseSet_get(&set, 2, int) == 300, "id2 value expected 300, got %d", *SparseSet_get(&set, 2, int));

    // Remove middle id, verify order and index-array maintenance.
    SparseSet_remove_keepOrder(&set, 1);
    TEST(set.numElements == 2, "numElements expected 2 after removing id 1, got %zu", set.numElements);
    TEST(set.data.size == 2, "data.size expected 2 after removing id 1, got %zu", set.data.size);

    int* dense = (int*)set.data.m;
    TEST(dense[0] == 100, "dense[0] expected 100 after middle remove, got %d", dense[0]);
    TEST(dense[1] == 300, "dense[1] expected 300 after middle remove, got %d", dense[1]);

    TEST(set.indices.toData[0] == 0, "toData[0] expected 0 after middle remove, got %zd", set.indices.toData[0]);
    TEST(set.indices.toData[1] == -1, "toData[1] expected -1 (removed), got %zd", set.indices.toData[1]);
    TEST(set.indices.toData[2] == 1, "toData[2] expected 1 after middle remove, got %zd", set.indices.toData[2]);

    TEST(set.indices.fromData[0] == 0, "fromData[0] expected 0 after middle remove, got %zd", set.indices.fromData[0]);
    TEST(set.indices.fromData[1] == 2, "fromData[1] expected 2 after middle remove, got %zd", set.indices.fromData[1]);

    TEST(arrLen(set.aFreeList) == 1, "free-list length expected 1 after one remove, got %zu", arrLen(set.aFreeList));
    TEST(*arrPeek(set.aFreeList) == 1, "free-list last expected removed id 1, got %zu", *arrPeek(set.aFreeList));

    // Reinsert should reuse a free id.
    size_t reused = SparseSet_add(&set, 250);
    TEST(reused == 1, "reused id expected 1 from free-list, got %zu", reused);
    TEST(*SparseSet_get(&set, 1, int) == 250, "reused id 1 value expected 250, got %d", *SparseSet_get(&set, 1, int));

#if RUN_ABORTING_SPARSESET_TESTS
    // Expected to abort in a defensive implementation.
    SparseSet_remove_keepOrder(&set, 1);
    SparseSet_remove_keepOrder(&set, 1); // double remove should be rejected
    SparseSet_get(&set, 1, int);         // getting removed id should be rejected
#endif

    SparseSet_delete(&set);
}

static void Test_arrayList_erase() {
    int* array = nullptr;
    arrInit(array, 8);

    for (int i = 0; i < 8; ++i)
        arrPush(array, i);

    // Remove first element
    arrErase(array, 0);

    TEST(arrLen(array) == 7, "length after first erase expected 7, got %zu", arrLen(array));
    for (int i = 0; i < 7; ++i)
        TEST(array[i] == i + 1, "first erase: array[%d] expected %d, got %d", i, i + 1, array[i]);

    // Remove middle element
    arrErase(array, 3);

    TEST(arrLen(array) == 6, "length after middle erase expected 6, got %zu", arrLen(array));
    const int expected1[] = {1, 2, 3, 5, 6, 7};
    for (int i = 0; i < 6; ++i)
        TEST(array[i] == expected1[i], "middle erase: array[%d] expected %d, got %d", i, expected1[i], array[i]);

    // Remove last element
    arrErase(array, 5);

    TEST(arrLen(array) == 5, "length after last erase expected 5, got %zu", arrLen(array));
    const int expected2[] = {1, 2, 3, 5, 6};
    for (int i = 0; i < 5; ++i)
        TEST(array[i] == expected2[i], "last erase: array[%d] expected %d, got %d", i, expected2[i], array[i]);

    arrFree(array);
}

static void Test_arrayList_eraseIf() {
    int* array = nullptr;
    arrInit(array, 8);

    for (int i = 0; i < 8; ++i)
        arrPush(array, i);

    arrEraseFirstIf(num, array, *num == 0);
    TEST(arrLen(array) == 7, "eraseIf first: expected 7 elements, got %zu", arrLen(array));
    TEST(array[0] == 1, "eraseIf first: expected 1, got %d", array[0]);

    arrEraseFirstIf(num, array, *num == 4);
    TEST(arrLen(array) == 6, "eraseIf middle: expected 6 elements, got %zu", arrLen(array));

    arrEraseFirstIf(num, array, *num == 7);
    TEST(arrLen(array) == 5, "eraseIf last: expected 5 elements, got %zu", arrLen(array));

    const size_t prevSize = arrLen(array);
    arrEraseFirstIf(num, array, *num == 100);
    TEST(arrLen(array) == prevSize, "eraseIf no match changed array size");

    const int expected[] = {1, 2, 3, 5, 6};
    for (int i = 0; i < 5; ++i)
        TEST(array[i] == expected[i], "eraseIf: array[%d] expected %d, got %d", i, expected[i], array[i]);

    arrFree(array);
}

static void Test_arrayList_resize() {
    int* array = nullptr;
    arrInit(array, 1);

    for (int i = 0; i < 32; ++i)
        arrPush(array, i);

    TEST(arrLen(array) == 32, "expected 32 elements, got %zu", arrLen(array));

    for (int i = 0; i < 32; ++i)
        TEST(array[i] == i, "resize corrupted array[%d]: expected %d, got %d", i, i, array[i]);

    arrClear(array);

    TEST(arrLen(array) == 0, "clear expected size 0, got %zu", arrLen(array));
    TEST(_CArrayList_getHeader(array)->capacity >= 32,
         "clear unexpectedly reduced capacity to %zu", _CArrayList_getHeader(array)->capacity);

    arrFree(array);
}

static void Test_arrayList_structErase() {
    typedef struct {
        int x;
        int y;
        int z;
    } Triple;

    Triple* array = nullptr;
    arrInit(array, 4);

    for (int i = 0; i < 4; ++i)
        arrPush(array, ((Triple){.x = i, .y = i + 10, .z = i + 20}));

    arrErase(array, 1);

    TEST(arrLen(array) == 3, "struct erase expected 3 elements, got %zu", arrLen(array));

    const int expected[] = {0, 2, 3};

    for (int i = 0; i < 3; ++i) {
        TEST(array[i].x == expected[i], "struct erase x[%d] expected %d, got %d", i, expected[i], array[i].x);
        TEST(array[i].y == expected[i] + 10, "struct erase y[%d] expected %d, got %d", i, expected[i] + 10, array[i].y);
        TEST(array[i].z == expected[i] + 20, "struct erase z[%d] expected %d, got %d", i, expected[i] + 20, array[i].z);
    }

    arrFree(array);
}

static void Test_arrayList_basic() {
    int* array = nullptr;

    arrInit(array, 2);
    TEST(_CArrayList_getHeader(array)->capacity == 2, "arrInit capacity expected 2, got %zu", _CArrayList_getHeader(array)->capacity);
    TEST(arrLen(array) == 0, "arrInit size expected 0, got %zu", arrLen(array));

    arrPush(array, 0);
    TEST(array[0] == 0, "array[0] expected 0, got %d", array[0]);
    TEST(*arrPeek(array) == 0, "arrGetLast expected 0, got %d", *arrPeek(array));

    for (int i = 1; i < 10; ++i){
        arrPush(array, i);
    }
    TEST(arrLen(array) == 10, "arrLen expected 10 after pushes, got %zu", arrLen(array));
    TEST(*arrPeek(array) == 9, "arrGetLast expected 9 after pushes, got %d", *arrPeek(array));
    TEST(_CArrayList_getHeader(array)->capacity >= 10, "capacity expected growth to >= 10, got %zu", _CArrayList_getHeader(array)->capacity);

    int a = arrPop(array);
    TEST(a == 9, "arrPop expected 9, got %d", a);
    TEST(arrLen(array) == 9, "arrLen expected 9 after pop, got %zu", arrLen(array));

    int sum = 0;
    for arrEach(num, array) {
        sum += *num;
    }
    TEST(0+1+2+3+4+5+6+7+8 == sum, "forward sum mismatch, expected %d got %d", 0+1+2+3+4+5+6+7+8, sum);

    sum = 0;
    for arrEachRev(num, array) {
        sum += *num;
    }
    TEST(0+1+2+3+4+5+6+7+8 == sum, "reverse sum mismatch, expected %d got %d", 0+1+2+3+4+5+6+7+8, sum);

    typedef struct {
        int x;
        int y;
    } Pair;

    Pair* pairs = nullptr;
    arrInit(pairs, 1);
    TEST(_CArrayList_getHeader(pairs)->capacity == 1, "pair array capacity expected 1, got %zu", _CArrayList_getHeader(pairs)->capacity);

    arrPush(pairs, ((Pair){.x = 1, .y = 2}));
    arrPush(pairs, ((Pair){.x = 3, .y = 4}));
    TEST(arrLen(pairs) == 2, "pair array length expected 2, got %zu", arrLen(pairs));
    TEST(pairs[0].x == 1 && pairs[0].y == 2, "pair[0] mismatch, got {%d,%d}", pairs[0].x, pairs[0].y);
    TEST(pairs[1].x == 3 && pairs[1].y == 4, "pair[1] mismatch, got {%d,%d}", pairs[1].x, pairs[1].y);

    Pair popped = arrPop(pairs);
    TEST(popped.x == 3 && popped.y == 4, "pair pop mismatch, got {%d,%d}", popped.x, popped.y);
    TEST(arrLen(pairs) == 1, "pair array length expected 1 after pop, got %zu", arrLen(pairs));

    arrClear(array);
    TEST(_CArrayList_getHeader(array)->capacity >= 9, "capacity expected >= 9 after clear, got %zu", _CArrayList_getHeader(array)->capacity);
    TEST(_CArrayList_getHeader(array)->size == 0, "size expected 0 after clear, got %zu", _CArrayList_getHeader(array)->size);
    TEST(arrPeek(array) == nullptr, "arrTryGetLast on empty array should return nullptr");

    int* res = arrGet(array, 100);
    TEST(res == nullptr, "arrTryGet out-of-range expected nullptr");

    arrFree(array);
    arrFree(pairs);
    TEST(array == nullptr, "arrDelete should null the pointer");
    TEST(pairs == nullptr, "arrDelete should null the pointer for struct array");
}

static void Test_hashMap() {
    int* map = nullptr;
    TEST(mapIsEmpty(map) == true, "new map should be empty");

    mapInsert(map, "one", 1);
    TEST(*mapGet(map, "one") == 1, "map['one'] expected 1, got %d", *mapGet(map, "one"));

    mapInsert(map, "two", 2);
    TEST(*mapGet(map, "two") == 2, "map['two'] expected 2, got %d", *mapGet(map, "two"));
    TEST(mapLen(map) == 2, "mapLen expected 2, got %zu", mapLen(map));

    // Missing key should return nullptr.
    TEST(mapGet(map, "does-not-exist") == nullptr, "missing key should return nullptr");

    // Stress insertion and retrieval with stable key buffers.
    enum { extraEntries = 300 };
    char keys[extraEntries][32];
    for (int i = 0; i < extraEntries; ++i) {
        snprintf(keys[i], sizeof(keys[i]), "k_%d", i);
        mapInsert(map, keys[i], i * 3);
    }

    TEST(mapLen(map) == (size_t)(2 + extraEntries), "mapLen expected %zu after bulk insert, got %zu", (size_t)(2 + extraEntries), mapLen(map));
    TEST(mapCap(map) > 256, "mapCap expected growth beyond 256, got %zu", mapCap(map));

    for (int i = 0; i < extraEntries; ++i) {
        int* value = mapGet(map, keys[i]);
        TEST(value != nullptr, "value for key '%s' should not be nullptr", keys[i]);
        TEST(*value == i * 3, "value for key '%s' expected %d got %d", keys[i], i * 3, value ? *value : -1);
    }

    // Original entries must still be retrievable after rehash growth.
    TEST(*mapGet(map, "one") == 1, "map['one'] changed after growth, got %d", *mapGet(map, "one"));
    TEST(*mapGet(map, "two") == 2, "map['two'] changed after growth, got %d", *mapGet(map, "two"));

    mapFree(map);
}

static void Test_hashTable() {
    typedef struct {
        const char* key;
        int value;
    } TestStruct;

    TestStruct* map = nullptr;

    //------------------------------------------------------------------------//
    // Basic insertion / retrieval

    TEST(CHashTable_isEmpty(map) == true,
         "new map should be empty");

    CHashTable_insert(map, "one", 1);
    TEST(*CHashTable_get(map, "one") == 1,
         "map['one'] expected 1, got %d",
         *CHashTable_get(map, "one"));

    CHashTable_insert(map, "two", 2);
    TEST(*CHashTable_get(map, "two") == 2,
         "map['two'] expected 2, got %d",
         *CHashTable_get(map, "two"));

    TEST(CHashTable_len(map) == 2,
         "mapLen expected 2, got %zu",
         CHashTable_len(map));

    TEST(CHashTable_get(map, "does-not-exist") == nullptr,
         "missing key should return nullptr");


    //------------------------------------------------------------------------//
    // Bulk insertion / growth

    enum { extraEntries = 300 };
    char keys[extraEntries][32];

    for (int i = 0; i < extraEntries; ++i) {
        snprintf(keys[i], sizeof(keys[i]), "k_%d", i);
        CHashTable_insert(map, keys[i], i * 3);
    }

    TEST(CHashTable_len(map) == (size_t)(2 + extraEntries),
         "mapLen expected %zu after bulk insert, got %zu",
         (size_t)(2 + extraEntries),
         CHashTable_len(map));

    TEST(CHashTable_len(map) > 256,
         "mapCap expected growth beyond 256, got %zu",
         CHashTable_len(map));

    for (int i = 0; i < extraEntries; ++i) {
        const auto value = CHashTable_get(map, keys[i]);

        TEST(value != nullptr,
             "value for key '%s' should not be nullptr",
             keys[i]);

        TEST(*value == i * 3,
             "value for key '%s' expected %d got %d",
             keys[i],
             i * 3,
             value ? *value : -1);
    }

    TEST(*CHashTable_get(map, "one") == 1,
         "map['one'] changed after growth, got %d",
         *CHashTable_get(map, "one"));

    TEST(*CHashTable_get(map, "two") == 2,
         "map['two'] changed after growth, got %d",
         *CHashTable_get(map, "two"));


    //------------------------------------------------------------------------//
    // Delete missing key

    const size_t sizeBeforeMissingDelete = CHashTable_len(map);

    CHashTable_remove(map, "does-not-exist");

    TEST(CHashTable_len(map) == sizeBeforeMissingDelete,
         "removing missing key changed map size");

    TEST(CHashTable_get(map, "one") != nullptr,
         "'one' disappeared after removing missing key");


    //------------------------------------------------------------------------//
    // Delete an element

    CHashTable_remove(map, "one");

    TEST(CHashTable_get(map, "one") == nullptr,
         "deleted key 'one' should return nullptr");

    TEST(CHashTable_len(map) == sizeBeforeMissingDelete - 1,
         "map size incorrect after deleting 'one'");


    //------------------------------------------------------------------------//
    // Delete another element

    CHashTable_remove(map, "two");

    TEST(CHashTable_get(map, "two") == nullptr,
         "deleted key 'two' should return nullptr");

    TEST(CHashTable_len(map) == sizeBeforeMissingDelete - 2,
         "map size incorrect after deleting 'two'");

    TEST(CHashTable_get(map, keys[0]) != nullptr,
         "bulk entry disappeared after deleting unrelated keys");


    //------------------------------------------------------------------------//
    // Delete a middle element.
    //
    // This is particularly important because your implementation moves the
    // final data element into the deleted element's physical data slot.

    const size_t sizeBeforeMiddleDelete = CHashTable_len(map);

    CHashTable_remove(map, keys[100]);

    TEST(CHashTable_get(map, keys[100]) == nullptr,
         "deleted middle key should return nullptr");

    TEST(CHashTable_len(map) == sizeBeforeMiddleDelete - 1,
         "map size incorrect after middle deletion");

    for (int i = 0; i < extraEntries; ++i) {
        if (i == 100)
            continue;

        const auto value = CHashTable_get(map, keys[i]);

        TEST(value != nullptr,
             "key '%s' disappeared after deleting keys[100]",
             keys[i]);

        if (value) {
            TEST(*value == i * 3,
                 "key '%s' changed value after deletion",
                 keys[i]);
        }
    }


    //------------------------------------------------------------------------//
    // Delete the last logical element.
    //
    // This exercises the index == size - 1 path where no memcpy is performed.

    const size_t sizeBeforeLastDelete = CHashTable_len(map);

    CHashTable_remove(map, keys[299]);

    TEST(CHashTable_get(map, keys[299]) == nullptr,
         "deleted last key should return nullptr");

    TEST(CHashTable_len(map) == sizeBeforeLastDelete - 1,
         "map size incorrect after deleting last element");


    //------------------------------------------------------------------------//
    // Delete many elements.
    //
    // This stresses repeated cluster rebuilding and physical compaction.

    for (int i = 0; i < extraEntries; i += 3) {
        if (i == 100 || i == 299)
            continue;

        CHashTable_remove(map, keys[i]);

        TEST(CHashTable_get(map, keys[i]) == nullptr,
             "key '%s' should be gone after deletion",
             keys[i]);
    }

    // Verify all remaining keys.
    for (int i = 0; i < extraEntries; ++i) {
        if (i == 100 || i == 299 || i % 3 == 0)
            continue;

        const auto value = CHashTable_get(map, keys[i]);

        TEST(value != nullptr,
             "remaining key '%s' disappeared after repeated deletions",
             keys[i]);

        if (value) {
            TEST(*value == i * 3,
                 "remaining key '%s' has wrong value: expected %d got %d",
                 keys[i],
                 i * 3,
                 *value);
        }
    }


    //------------------------------------------------------------------------//
    // Reinsertion after deletion.
    //
    // Important: deleted slots must remain usable.

    CHashTable_insert(map, "reinserted", 12345);

    TEST(CHashTable_get(map, "reinserted") != nullptr,
         "reinserted key should be found");

    TEST(*CHashTable_get(map, "reinserted") == 12345,
         "reinserted key has wrong value");

    CHashTable_insert(map, "another", 54321);

    TEST(CHashTable_get(map, "another") != nullptr,
         "second reinserted key should be found");

    TEST(*CHashTable_get(map, "another") == 54321,
         "second reinserted key has wrong value");


    //------------------------------------------------------------------------//
    // Delete everything that remains.
    //
    // This catches size bookkeeping errors.

    CHashTable_remove(map, "reinserted");
    CHashTable_remove(map, "another");

    for (int i = 0; i < extraEntries; ++i) {
        if (i == 100 || i == 299 || i % 3 == 0)
            continue;

        CHashTable_remove(map, keys[i]);
    }

    TEST(CHashTable_len(map) == 0,
         "map should be empty after deleting everything, got %zu",
         CHashTable_len(map));

    TEST(CHashTable_isEmpty(map),
         "map should report empty after deleting everything");


    //------------------------------------------------------------------------//
    // Insert into completely emptied table.

    CHashTable_insert(map, "after-empty", 999);

    TEST(CHashTable_len(map) == 1,
         "map should contain one element after reinsertion");

    TEST(CHashTable_get(map, "after-empty") != nullptr,
         "key inserted into emptied table should be found");

    TEST(*CHashTable_get(map, "after-empty") == 999,
         "key inserted into emptied table has wrong value");


    CHashTable_free(map);
}

static void Test_sparseSet_removeKeepOrder() {
    SparseSet set = SparseSet_new(int, 16);

    // Dense values start in order 10..15, ids are 0..5.
    for (int i = 0; i < 6; ++i) {
        size_t id = SparseSet_add(&set, 10 + i);
        TEST(id == (size_t)i, "initial id mismatch at i=%d expected %zu got %zu", i, (size_t)i, id);
    }

    // Remove middle id (2) and verify dense order + index maps.
    SparseSet_remove_keepOrder(&set, 2);
    TEST(set.data.size == 5, "data.size expected 5 after removing middle id, got %zu", set.data.size);
    TEST(set.numElements == 5, "numElements expected 5 after removing middle id, got %zu", set.numElements);

    int* dense = (int*)set.data.m;
    TEST(dense[0] == 10, "dense[0] expected 10, got %d", dense[0]);
    TEST(dense[1] == 11, "dense[1] expected 11, got %d", dense[1]);
    TEST(dense[2] == 13, "dense[2] expected 13, got %d", dense[2]);
    TEST(dense[3] == 14, "dense[3] expected 14, got %d", dense[3]);
    TEST(dense[4] == 15, "dense[4] expected 15, got %d", dense[4]);

    TEST(set.indices.toData[0] == 0, "toData[0] expected 0, got %zd", set.indices.toData[0]);
    TEST(set.indices.toData[1] == 1, "toData[1] expected 1, got %zd", set.indices.toData[1]);
    TEST(set.indices.toData[3] == 2, "toData[3] expected 2, got %zd", set.indices.toData[3]);
    TEST(set.indices.toData[4] == 3, "toData[4] expected 3, got %zd", set.indices.toData[4]);
    TEST(set.indices.toData[5] == 4, "toData[5] expected 4, got %zd", set.indices.toData[5]);

    TEST(set.indices.fromData[0] == 0, "fromData[0] expected 0, got %zd", set.indices.fromData[0]);
    TEST(set.indices.fromData[1] == 1, "fromData[1] expected 1, got %zd", set.indices.fromData[1]);
    TEST(set.indices.fromData[2] == 3, "fromData[2] expected 3, got %zd", set.indices.fromData[2]);
    TEST(set.indices.fromData[3] == 4, "fromData[3] expected 4, got %zd", set.indices.fromData[3]);
    TEST(set.indices.fromData[4] == 5, "fromData[4] expected 5, got %zd", set.indices.fromData[4]);

    // Remove first surviving id (0) and re-check order/maps.
    SparseSet_remove_keepOrder(&set, 0);
    TEST(set.data.size == 4, "data.size expected 4 after removing first id, got %zu", set.data.size);
    TEST(set.numElements == 4, "numElements expected 4 after removing first id, got %zu", set.numElements);

    dense = (int*)set.data.m;
    TEST(dense[0] == 11, "dense[0] expected 11 after removing first, got %d", dense[0]);
    TEST(dense[1] == 13, "dense[1] expected 13 after removing first, got %d", dense[1]);
    TEST(dense[2] == 14, "dense[2] expected 14 after removing first, got %d", dense[2]);
    TEST(dense[3] == 15, "dense[3] expected 15 after removing first, got %d", dense[3]);

    TEST(set.indices.toData[1] == 0, "toData[1] expected 0 after removing first, got %zd", set.indices.toData[1]);
    TEST(set.indices.toData[3] == 1, "toData[3] expected 1 after removing first, got %zd", set.indices.toData[3]);
    TEST(set.indices.toData[4] == 2, "toData[4] expected 2 after removing first, got %zd", set.indices.toData[4]);
    TEST(set.indices.toData[5] == 3, "toData[5] expected 3 after removing first, got %zd", set.indices.toData[5]);

    TEST(set.indices.fromData[0] == 1, "fromData[0] expected 1 after removing first, got %zd", set.indices.fromData[0]);
    TEST(set.indices.fromData[1] == 3, "fromData[1] expected 3 after removing first, got %zd", set.indices.fromData[1]);
    TEST(set.indices.fromData[2] == 4, "fromData[2] expected 4 after removing first, got %zd", set.indices.fromData[2]);
    TEST(set.indices.fromData[3] == 5, "fromData[3] expected 5 after removing first, got %zd", set.indices.fromData[3]);

    // Remove id 5 (currently last dense entry) and verify state.
    SparseSet_remove_keepOrder(&set, 5);
    TEST(set.data.size == 3, "data.size expected 3 after removing last id, got %zu", set.data.size);
    TEST(set.numElements == 3, "numElements expected 3 after removing last id, got %zu", set.numElements);

    dense = (int*)set.data.m;
    TEST(dense[0] == 11, "dense[0] expected 11 at end, got %d", dense[0]);
    TEST(dense[1] == 13, "dense[1] expected 13 at end, got %d", dense[1]);
    TEST(dense[2] == 14, "dense[2] expected 14 at end, got %d", dense[2]);

    TEST(set.indices.toData[1] == 0, "toData[1] expected 0 at end, got %zd", set.indices.toData[1]);
    TEST(set.indices.toData[3] == 1, "toData[3] expected 1 at end, got %zd", set.indices.toData[3]);
    TEST(set.indices.toData[4] == 2, "toData[4] expected 2 at end, got %zd", set.indices.toData[4]);

    TEST(set.indices.fromData[0] == 1, "fromData[0] expected 1 at end, got %zd", set.indices.fromData[0]);
    TEST(set.indices.fromData[1] == 3, "fromData[1] expected 3 at end, got %zd", set.indices.fromData[1]);
    TEST(set.indices.fromData[2] == 4, "fromData[2] expected 4 at end, got %zd", set.indices.fromData[2]);

    SparseSet_delete(&set);
}

static void Test_sparseSet_removeAll() {
    SparseSet set = SparseSet_new(int, 8);
    size_t ids[8];

    for (int i = 0; i < 8; ++i)
        ids[i] = SparseSet_add(&set, i * 10);

    for (int i = 7; i >= 0; --i) {
        SparseSet_remove_keepOrder(&set, ids[i]);

        TEST(set.numElements == (size_t)i,
             "Expected %d elements, got %zu", i, set.numElements);

        TEST(set.data.size == (size_t)i,
             "Expected data size %d, got %zu", i, set.data.size);
    }

    TEST(arrLen(set.aFreeList) == 8,
         "Expected 8 free IDs, got %zu", arrLen(set.aFreeList));

    SparseSet_delete(&set);
}

static void Test_sparseSet_removeAndGrow(void) {
    SparseSet set = SparseSet_new(int, 2);

    size_t ids[10];

    for (int i = 0; i < 10; ++i)
        ids[i] = SparseSet_add(&set, i);

    for (int i = 0; i < 10; i += 2)
        SparseSet_remove_keepOrder(&set, ids[i]);

    TEST(set.numElements == 5, "Expected 5 elements");

    for (int i = 0; i < 5; ++i) {
        size_t id = SparseSet_add(&set, 100 + i);

        TEST(id == ids[8 - i * 2],
             "Expected reused ID %zu, got %zu",
             ids[8 - i * 2], id);

        TEST(set.numElements == (size_t)(6 + i),
             "After insertion %d: expected numElements %d, got %zu",
             i, 6 + i, set.numElements);

        TEST(set.data.size == set.numElements,
             "data.size (%zu) != numElements (%zu)",
             set.data.size, set.numElements);
    }

    TEST(set.numElements == 10, "Expected 10 elements");

    for (int i = 0; i < 10; ++i) {
        int* value = SparseSet_get(&set, ids[i], int);

        TEST(value != NULL, "ID %d inaccessible", i);

        if (i % 2 == 1)
            TEST(*value == i, "Original value at ID %d corrupted", i);
    }

    SparseSet_delete(&set);
}

static void Test_stringTypes() {
    defer(String_free) String s = String_new("Gelb");
    TEST(s.inlineString.len == 4, "String did not inline its data");
    defer(String_free) String longer = String_new("Gelber Sack");
    TEST(longer.inlineString.len == 0, "String did not use the heap");

    SStrView gelber = StrView_newn(String_getCValue(&longer), strlen("Gelber"));

    TEST(strcmp(StrView_toTempBuf(gelber), "Gelber")==0, "SStrView does not contain the right data, got %s", StrView_toTempBuf(gelber));

    defer(String_free) String result = StrView_toString(gelber);
    TEST(strcmp(String_getCValue(&result), "Gelber")==0, "String contents do not match SStrView contents, expected 'Gelber', got %s", String_getCValue(&result));
}

static void Test_sparseSet_basic(){
    SparseSet set = SparseSet_new(int, 16);
    size_t firstId = SparseSet_add(&set, 12);
    TEST(firstId == 0, "first sparse-set id expected 0, got %zu", firstId);

    int* a = SparseSet_get(&set, 0, int);
    TEST(*a == 12, "value at id 0 expected 12, got %d", *a);

    // Fill to capacity and verify dense index -> value mapping stays correct.
    for (int i = 1; i < 16; i++) {
        size_t id = SparseSet_add(&set, i);
        TEST(id == (size_t)i, "insert id mismatch at i=%d expected %zu got %zu", i, (size_t)i, id);
    }

    for (int i = 0; i < 16; i++) {
        int* value = SparseSet_get(&set, (size_t)i, int);
        TEST(*value == i || (i == 0 && *value == 12), "value mismatch at id=%d got %d", i, *value);
    }

    // Existing values should be mutable through returned pointer.
    int* writable = SparseSet_get(&set, 5, int);
    *writable = 42;
    TEST(*SparseSet_get(&set, 5, int) == 42, "mutated value at id 5 expected 42, got %d", *SparseSet_get(&set, 5, int));
    TEST(set.numElements == 16, "numElements expected 16 after inserts, got %zu", set.numElements);

    // Exercise keep-order remove on a safe path (remove last element).
    SparseSet_remove_keepOrder(&set, 15);
    TEST(set.numElements == 15, "numElements expected 15 after keepOrder remove(last), got %zu", set.numElements);
    TEST(set.data.size == 15, "data.size expected 15 after keepOrder remove(last), got %zu", set.data.size);
    TEST(*SparseSet_get(&set, 0, int) == 12, "id 0 should remain 12 after removing last, got %d", *SparseSet_get(&set, 0, int));
    TEST(*SparseSet_get(&set, 5, int) == 42, "id 5 should remain 42 after removing last, got %d", *SparseSet_get(&set, 5, int));

    typedef struct {
        int x;
        int y;
    } Pair;

    SparseSet pairSet = SparseSet_new(Pair, 4);
    size_t p0 = SparseSet_add(&pairSet, ((Pair){.x = 1, .y = 2}));
    size_t p1 = SparseSet_add(&pairSet, ((Pair){.x = -3, .y = 9}));
    TEST(p0 == 0, "pairSet first id expected 0, got %zu", p0);
    TEST(p1 == 1, "pairSet second id expected 1, got %zu", p1);

    Pair* first = SparseSet_get(&pairSet, 0, Pair);
    Pair* second = SparseSet_get(&pairSet, 1, Pair);
    TEST(first->x == 1 && first->y == 2, "pairSet first value mismatch, got {%d,%d}", first->x, first->y);
    TEST(second->x == -3 && second->y == 9, "pairSet second value mismatch, got {%d,%d}", second->x, second->y);

    SparseSet_remove_keepOrder(&pairSet, 1);
    TEST(pairSet.numElements == 1, "pairSet numElements expected 1 after keepOrder remove(last), got %zu", pairSet.numElements);
    TEST(pairSet.data.size == 1, "pairSet data.size expected 1 after keepOrder remove(last), got %zu", pairSet.data.size);
    Pair* remaining = SparseSet_get(&pairSet, 0, Pair);
    TEST(remaining->x == 1 && remaining->y == 2, "pairSet remaining value mismatch, got {%d,%d}", remaining->x, remaining->y);

    SparseSet_delete(&set);
    SparseSet_delete(&pairSet);
}

void Test_json() {
    int a = 342;

    defer(CJson_free) CJson json = CJson_object(
        CJson_member("test", 12012),
        CJson_member("test2", "12012"),
        CJson_member("boolean sderearaerarar", true),
        CJson_member("test4",
            CJson_object(
                CJson_member("affe", NULL),
                CJson_member("geld", CJson_object(
                    CJson_member("sfda", a),
                    CJson_member("twet", NULL),
                    CJson_member("array",
                        CJson_array(
                            CJson_value("sad"),
                            CJson_value(true),
                            CJson_value(NULL)
                        )
                    )
                ))
            )
        )
    );

    defer(strFree) Str dump1 = CJson_dump(&json);
    Log_trace("Json1: %s", dump1);

    auto json2 = CJson_parse(dump1);

    CJson* test = CJson_get(&json2, CJsonKey("test4"), CJsonKey("geld"), CJsonKey("array"), CJsonIdx(2));
    TEST(strcmp(String_getCValue(&test->stringValue), "null") == 0, "CJson_getValue return %s, expected %s", String_getCValue(&test->stringValue), "null");

    defer(strFree) Str dump2 = CJson_dump(&json2);
    Log_trace("Json2: %s", dump2);

    TEST(strcmp(dump1, dump2) == 0, "Json: \n%s\n After parse: \n%s\n dont match", dump1, dump2);
}

static void Test_arrayList_all() {
    Test_arrayList_basic();
    Test_arrayList_erase();
    Test_arrayList_eraseIf();
    Test_arrayList_resize();
    Test_arrayList_structErase();
}

static void Test_sparseSet_all() {
    Test_sparseSet_basic();
    Test_sparseSet_removeKeepOrder();
    Test_sparseSet_removeAll();
    Test_sparseSet_removeAndGrow();
    Test_sparseSet_edgeCases();
}

static void Test_dataStructures() {
    Test_arrayList_all();
    INFO_("CArrayList passed");
    Test_hashMap();
    INFO_("CHashMap passed");
    Test_hashTable();
    INFO_("CHashTable passed");
    Test_sparseSet_all();
    INFO_("CSparseSet passed");
    Test_cString();
    INFO_("CString passed");
    Test_stringTypes();
    INFO_("String types passed");
    Test_json();
    INFO_("CJson passed");
}

void Test_run() {
    Test_dataStructures();
    //Test_testPerformance();
}
