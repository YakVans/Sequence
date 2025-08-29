#pragma once
#include "doctest.h"

#include "list_sequence.h"

TEST_CASE("test_list_sequence_immutable_constructor") {
    ImmutableListSequence<int> list1;
    CHECK(list1.GetLength() == 0);

    int values[] = {4, 0, 56, -2, 9};
    ImmutableListSequence<int> list3(values, 5);
    CHECK(list3.GetLength() == 5);
    for (int i = 0; i < 5; i++) {
        CHECK(list3.Get(i) == values[i]);
    }

    ImmutableListSequence<int> list4(list3);
    CHECK(list4.GetLength() == 5);
    for (int i = 0; i < 5; i++) {
        CHECK(list4.Get(i) == values[i]);
    }
}

TEST_CASE("test_list_sequence_immutable_getter") {
    int values[] = {4, 0, 56, -2, 9};
    ImmutableListSequence<int> list(values, 5);

    CHECK(list.GetLength() == 5);
    CHECK(list.GetFirst() == 4);
    CHECK(list.GetLast() == 9);
    for (int i = 0; i < 5; i++) {
        CHECK(list.Get(i) == values[i]);
    }
    CHECK_THROWS_AS(list.Get(5), IndexOutOfRange);
    CHECK_THROWS_AS(list.Get(10), IndexOutOfRange);

    ImmutableListSequence<int> empty_list;
    CHECK(empty_list.GetLength() == 0);
    CHECK_THROWS_AS(empty_list.GetFirst(), IndexOutOfRange);
    CHECK_THROWS_AS(empty_list.GetLast(), IndexOutOfRange);
    CHECK_THROWS_AS(empty_list.Get(0), IndexOutOfRange);
}

TEST_CASE("test_list_sequence_immutable_get_subarray") {
    int values[] = {4, 0, 56, -2, 9};
    ImmutableListSequence<int> list(values, 5);

    ListSequence<int> *sub_arr = list.GetSubSequence(1, 3);
    CHECK(sub_arr->GetLength() == 3);
    for (int i = 0; i < 3; i++) {
        CHECK(sub_arr->Get(i) == values[i + 1]);
    }
    delete(sub_arr);

    ListSequence<int> *single_arr = list.GetSubSequence(1, 1);
    CHECK(single_arr->GetLength() == 1);
    CHECK(single_arr->Get(0) == values[1]);
    delete(single_arr);

    CHECK_THROWS_AS(list.GetSubSequence(1, 8), IndexOutOfRange);
    CHECK_THROWS_AS(list.GetSubSequence(8, 1), IndexOutOfRange);
    CHECK_THROWS_AS(list.GetSubSequence(3, 1), InvalidRange);

    ImmutableListSequence<int> empty_list;
    CHECK_THROWS_AS(empty_list.GetSubSequence(0, 0), IndexOutOfRange);
}

TEST_CASE("test_list_sequence_immutable_set") {
    int values[] = {4, 0, 56, -2, 9};
    int values1[] = {-12, 13, 21, -2, 9};

    ImmutableListSequence<int> list1(values, 5);

    ListSequence<int> *list2 = list1.Set(0, -12);

    ListSequence<int> *list3 = list2->Set(2, 21);
    
    ListSequence<int> *list4 = list3->Set(1, 13);
    
    for (int i = 1; i < 4; i++) {
        CHECK(list4->Get(i) == values1[i]);
    }
    delete(list2);
    delete(list3);
    delete(list4);

    CHECK_THROWS_AS(list1.Set(5, 3), IndexOutOfRange);
    CHECK_THROWS_AS(list1.Set(10, 3), IndexOutOfRange);
}

TEST_CASE("test_list_sequence_immutable_append") {
    ImmutableListSequence<int> list;

    ListSequence<int> *list1 = list.Append(-3);
    CHECK(list1->GetLength() == 1);
    CHECK(list1->Get(0) == -3);
    CHECK(list1->GetFirst() == -3);
    CHECK(list1->GetLast() == -3);

    ListSequence<int> *list2 = list1->Append(56);
    CHECK(list2->GetLength() == 2);
    CHECK(list2->Get(0) == -3);
    CHECK(list2->Get(1) == 56);
    CHECK(list2->GetFirst() == -3);
    CHECK(list2->GetLast() == 56);
    
    delete(list1);
    delete(list2);
}

TEST_CASE("test_list_sequence_immutable_prepend") {
    ImmutableListSequence<int> list;

    ListSequence<int> *list1 = list.Prepend(-3);
    CHECK(list1->GetLength() == 1);
    CHECK(list1->Get(0) == -3);
    CHECK(list1->GetFirst() == -3);
    CHECK(list1->GetLast() == -3);

    ListSequence<int> *list2 = list1->Prepend(56);
    CHECK(list2->GetLength() == 2);
    CHECK(list2->Get(0) == 56);
    CHECK(list2->Get(1) == -3);
    CHECK(list2->GetFirst() == 56);
    CHECK(list2->GetLast() == -3);

    delete(list1);
    delete(list2);
}

TEST_CASE("test_list_sequence_immutable_insert_at") {
    int values[] = {4, 0, 56, -2, 9};
    ImmutableListSequence<int> list;

    ListSequence<int> *list1 = list.InsertAt(0, 0);
    CHECK(list1->GetLength() == 1);
    CHECK(list1->Get(0) == values[1]);

    ListSequence<int> *list2 = list1->InsertAt(1, 56);
    CHECK(list2->GetLength() == 2);
    CHECK(list2->Get(0) == values[1]);
    CHECK(list2->Get(1) == values[2]);

    ListSequence<int> *list3 = list2->InsertAt(2, 9);
    CHECK(list3->GetLength() == 3);
    CHECK(list3->Get(0) == values[1]);
    CHECK(list3->Get(1) == values[2]);
    CHECK(list3->Get(2) == values[4]);

    ListSequence<int> *list4 = list3->InsertAt(2, -2);
    CHECK(list4->GetLength() == 4);
    CHECK(list4->Get(0) == values[1]);
    CHECK(list4->Get(1) == values[2]);
    CHECK(list4->Get(2) == values[3]);
    CHECK(list4->Get(3) == values[4]);

    ListSequence<int> *list5 = list4->InsertAt(0, 4);
    CHECK(list5->GetLength() == 5);
    for (int i = 0; i < 5; i++) {
        CHECK(list5->Get(i) == values[i]);
    }

    CHECK_THROWS_AS(list5->InsertAt(8, -3), IndexOutOfRange);

    delete(list1);
    delete(list2);
    delete(list3);
    delete(list4);
    delete(list5);
}

TEST_CASE("test_list_sequence_immutable_remove_at") {
    int values[] = {4, 0, 56, -2, 9};
    ImmutableListSequence<int> list(values, 5);
    
    CHECK_THROWS_AS(list.RemoveAt(5), IndexOutOfRange);
    CHECK_THROWS_AS(list.RemoveAt(8), IndexOutOfRange);

    ListSequence<int> *list1 = list.RemoveAt(0);
    CHECK(list1->GetLength() == 4);
    CHECK(list1->Get(0) == values[1]);
    CHECK(list1->Get(1) == values[2]);
    CHECK(list1->Get(2) == values[3]);
    CHECK(list1->Get(3) == values[4]);

    ListSequence<int> *list2= list1->RemoveAt(3);
    CHECK(list2->GetLength() == 3);
    CHECK(list2->Get(0) == values[1]);
    CHECK(list2->Get(1) == values[2]);
    CHECK(list2->Get(2) == values[3]);

    ListSequence<int> *list3 = list2->RemoveAt(1);
    CHECK(list3->GetLength() == 2);
    CHECK(list3->Get(0) == values[1]);
    CHECK(list3->Get(1) == values[3]);

    ListSequence<int> *list4 = list3->RemoveAt(1);
    CHECK(list4->GetLength() == 1);
    CHECK(list4->Get(0) == values[1]);

    ListSequence<int> *list5 = list4->RemoveAt(0);
    CHECK(list5->GetLength() == 0);
    
    CHECK_THROWS_AS(list5->RemoveAt(0), IndexOutOfRange);
    
    delete(list1);
    delete(list2);
    delete(list3);
    delete(list4);
    delete(list5);
}

TEST_CASE("test_list_sequence_immutable_concat") {
    int values1[] = {4, 0, 56, -2, 9};
    int values2[] = {42, -5, 3, 1};
    ImmutableListSequence<int> list1(values1, 5);
    ImmutableListSequence<int> list2(values2, 4);


    ListSequence<int> *list3 = list1.Concat(list2);

    CHECK(list3->GetLength() == 9);
    CHECK(list1.GetLength() == 5);
    for (int i = 0; i < 5; i++) {
        CHECK(list3->Get(i) == values1[i]);
    }

    CHECK(list2.GetLength() == 4);
    for (int i = 0; i < 4; i++) {
        CHECK(list3->Get(i + 5) == values2[i]);
    }
    CHECK(list3->GetLast() == values2[3]);
    delete(list3);
    

    ImmutableListSequence<int> empty_list;

    ListSequence<int> *list4 = list2.Concat(empty_list);

    CHECK(list4->GetLength() == 4);
    for (int i = 0; i < 4; i++) {
        CHECK(list4->Get(i) == values2[i]);
    }
    delete(list4);

    
    ListSequence<int> *list5 = empty_list.Concat(list2);

    CHECK(list5->GetLength() == 4);
    for (int i = 0; i < 4; i++) {
        CHECK(list5->Get(i) == values2[i]);
    }
    delete(list5);
}