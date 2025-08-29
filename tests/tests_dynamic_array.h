#pragma once
#include "doctest.h"

#include "exceptions.h"
#include "dynamic_array.h"

TEST_CASE("test_dynamic_array_constructor") {
    DynamicArray<int> arr1;
    CHECK(arr1.GetSize() == 0);

    DynamicArray<int> arr2(7);
    CHECK(arr2.GetSize() == 0);

    int values[] = {4, 0, 56, -2, 9};
    DynamicArray<int> arr3(values, 5);
    CHECK(arr3.GetSize() == 5);
    for (int i = 0; i < 5; i++) {
        CHECK(arr3.Get(i) == values[i]);
    }

    DynamicArray<int> arr4(arr3);
    CHECK(arr4.GetSize() == 5);
    for (int i = 0; i < 5; i++) {
        CHECK(arr4.Get(i) == values[i]);
    }
}

TEST_CASE("test_dynamic_array_copy_independence") {
    int values[] = {4, 0, 56, -2, 9};
    DynamicArray<int> arr1(values, 5);
    DynamicArray<int> arr2(arr1);
    arr1.Set(2, 14);
    CHECK(arr2.Get(2) == 56);
}

TEST_CASE("test_dynamic_array_getter") {
    int values[] = {4, 0, 56, -2, 9};
    DynamicArray<int> arr(values, 5);
    CHECK(arr.GetSize() == 5);
    for (int i = 0; i < 5; i++) {
        CHECK(arr.Get(i) == values[i]);
    }
    CHECK_THROWS_AS(arr.Get(5), IndexOutOfRange);
    CHECK_THROWS_AS(arr.Get(10), IndexOutOfRange);
}

TEST_CASE("test_dynamic_array_get_subarray") {
    int values[] = {4, 0, 56, -2, 9};
    DynamicArray<int> arr(values, 5);

    DynamicArray<int> *sub_arr = arr.GetSubArray(1, 3);
    CHECK(sub_arr->GetSize() == 3);
    for (int i = 0; i < 3; i++) {
        CHECK(sub_arr->Get(i) == values[i + 1]);
    }
    delete(sub_arr);

    DynamicArray<int> *single_arr = arr.GetSubArray(1, 1);
    CHECK(single_arr->GetSize() == 1);
    CHECK(single_arr->Get(0) == values[1]);
    delete(single_arr);

    CHECK_THROWS_AS(arr.GetSubArray(1, 8), IndexOutOfRange);
    CHECK_THROWS_AS(arr.GetSubArray(8, 1), IndexOutOfRange);
    CHECK_THROWS_AS(arr.GetSubArray(3, 1), InvalidRange);

    DynamicArray<int> empty_arr;
    CHECK_THROWS_AS(empty_arr.GetSubArray(0, 0), IndexOutOfRange);
}

TEST_CASE("test_dynamic_array_set") {
    int values[] = {4, 0, 56, -2, 9};
    int values1[] = {0, 0, 0, 0, 0};
    DynamicArray<int> arr(values1, 5);
    for (int i = 1; i < 4; i++) {
        arr.Set(i, values[i]);
    }
    for (int i = 1; i < 4; i++) {
        CHECK(arr.Get(i) == values[i]);
    }
    CHECK_THROWS_AS(arr.Set(5, 3), IndexOutOfRange);
    CHECK_THROWS_AS(arr.Set(10, 3), IndexOutOfRange);
}

TEST_CASE("test_dynamic_array_resize") {
    int values[] = {4, 0, 56, -2, 9};
    DynamicArray<int> arr(values, 5);

    arr.Resize(8);
    CHECK(arr.GetSize() == 5);
    for (int i = 0; i < 5; i++) {
        CHECK(arr.Get(i) == values[i]);
    }

    arr.Resize(3);
    CHECK(arr.GetSize() == 3);
    for (int i = 0; i < 3; i++) {
        CHECK(arr.Get(i) == values[i]);
    }
    CHECK_THROWS_AS(arr.Get(3), IndexOutOfRange);

    arr.Resize(0);
    CHECK(arr.GetSize() == 0);
    CHECK_THROWS_AS(arr.Get(0), IndexOutOfRange);
}

TEST_CASE("test_dynamic_array_insert_at") {
    int values[] = {4, 0, 56, -2, 9};
    DynamicArray<int> arr;

    arr.InsertAt(0, 0);
    CHECK(arr.GetSize() == 1);
    CHECK(arr.Get(0) == values[1]);

    arr.InsertAt(1, 56);
    CHECK(arr.GetSize() == 2);
    CHECK(arr.Get(0) == values[1]);
    CHECK(arr.Get(1) == values[2]);

    arr.InsertAt(2, 9);
    CHECK(arr.GetSize() == 3);
    CHECK(arr.Get(0) == values[1]);
    CHECK(arr.Get(1) == values[2]);
    CHECK(arr.Get(2) == values[4]);

    arr.InsertAt(2, -2);
    CHECK(arr.GetSize() == 4);
    CHECK(arr.Get(0) == values[1]);
    CHECK(arr.Get(1) == values[2]);
    CHECK(arr.Get(2) == values[3]);
    CHECK(arr.Get(3) == values[4]);

    arr.InsertAt(0, 4);
    CHECK(arr.GetSize() == 5);
    for (int i = 0; i < 5; i++) {
        CHECK(arr.Get(i) == values[i]);
    }

    CHECK_THROWS_AS(arr.InsertAt(8, -3), IndexOutOfRange);
}

TEST_CASE("test_dynamic_array_remove_at") {
    int values[] = {4, 0, 56, -2, 9};
    DynamicArray<int> arr(values, 5);
    
    CHECK_THROWS_AS(arr.RemoveAt(5), IndexOutOfRange);
    CHECK_THROWS_AS(arr.RemoveAt(8), IndexOutOfRange);

    arr.RemoveAt(0);
    CHECK(arr.GetSize() == 4);
    CHECK(arr.Get(0) == values[1]);
    CHECK(arr.Get(1) == values[2]);
    CHECK(arr.Get(2) == values[3]);
    CHECK(arr.Get(3) == values[4]);

    arr.RemoveAt(3);
    CHECK(arr.GetSize() == 3);
    CHECK(arr.Get(0) == values[1]);
    CHECK(arr.Get(1) == values[2]);
    CHECK(arr.Get(2) == values[3]);

    arr.RemoveAt(1);
    CHECK(arr.GetSize() == 2);
    CHECK(arr.Get(0) == values[1]);
    CHECK(arr.Get(1) == values[3]);

    arr.RemoveAt(1);
    CHECK(arr.GetSize() == 1);
    CHECK(arr.Get(0) == values[1]);

    arr.RemoveAt(0);
    CHECK(arr.GetSize() == 0);
    
    CHECK_THROWS_AS(arr.RemoveAt(0), IndexOutOfRange);
}