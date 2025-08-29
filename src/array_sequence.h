#pragma once

#include <cstddef>

#include "dynamic_array.h"
#include "sequence.h"

template <typename T>
class ArraySequence : public Sequence<T> {
protected:
    DynamicArray<T> *array;

public:
    ArraySequence() :
        array(new DynamicArray<T>())
    {}
    ArraySequence(size_t count) :
        array(new DynamicArray<T>(count))
    {}
    ArraySequence(T *items, size_t count) :
        array(new DynamicArray<T>(items, count))
    {}
    ArraySequence(const DynamicArray<T> &arr) :
        array(new DynamicArray<T>(arr))
    {}
    ArraySequence(const ArraySequence<T> &other) :
        array(new DynamicArray<T>(*other.array))
    {}

    virtual ~ArraySequence() {
        delete array;
    }
    
    T GetFirst() const override {
        return array->Get(0);
    }
    T GetLast() const override {
        return array->Get(array->GetSize() - 1);
    }
    T Get(size_t index) const override
    {
        return array->Get(index);
    }
    size_t GetLength() const override {
        return array->GetSize();
    }
    my_type GetType() const override = 0;
    std::string ToString() const override {
        return array->ToString();
    }

    ArraySequence *GetSubSequence(size_t start, size_t end) const override
    {
        DynamicArray<T> *subArray = array->GetSubArray(start, end);
        ArraySequence *subSequence = CreateFromArray(*subArray);
        delete subArray;
        return subSequence;
    }

protected:
    virtual ArraySequence *Instance() = 0;

    virtual ArraySequence *SetInternal(size_t index, T item) = 0;
    virtual ArraySequence *AppendInternal(T item) = 0;
    virtual ArraySequence *PrependInternal(T item) = 0;
    virtual ArraySequence *InsertAtInternal(size_t index, T item) = 0;
    virtual ArraySequence *RemoveAtInternal(size_t index) = 0;

    virtual ArraySequence *CreateFromArray(const DynamicArray<T> &arr) const = 0;

public:
    ArraySequence *Set(size_t index, T item) override
    {
        return Instance()->SetInternal(index, item);
    }
    ArraySequence *Append(T item) override {
        return Instance()->AppendInternal(item);
    }
    ArraySequence *Prepend(T item) override {
        return Instance()->PrependInternal(item);
    }
    ArraySequence *InsertAt(size_t index, T item) override
    {
        return Instance()->InsertAtInternal(index, item);
    }
    ArraySequence *RemoveAt(size_t index) override
    {
        return Instance()->RemoveAtInternal(index);
    }
};

template <typename T>
class MutableArraySequence : public ArraySequence<T> {
public:
    using ArraySequence<T>::ArraySequence;

protected:
    MutableArraySequence *Instance() override {
        return this;
    }

    
    MutableArraySequence *SetInternal(size_t index, T item) override
    {
        this->array->Set(index, item);
        return this;
    }
    MutableArraySequence *AppendInternal(T item) override {
        this->array->InsertAt(this->array->GetSize(), item);
        return this;
    }
    MutableArraySequence *PrependInternal(T item) override {
        this->array->InsertAt(0, item);
        return this;
    }
    MutableArraySequence *InsertAtInternal(size_t index, T item) override
    {
        this->array->InsertAt(index, item);
        return this;
    }
    MutableArraySequence *RemoveAtInternal(size_t index) override
    {
        this->array->RemoveAt(index);
        return this;
    }

    MutableArraySequence *CreateFromArray(const DynamicArray<T> &arr) const override {
        return new MutableArraySequence(arr);
    }
public:
    my_type GetType() const override {
        return mut_arr_seq;
    }
};

template <typename T>
class ImmutableArraySequence : public ArraySequence<T> {
public:
    using ArraySequence<T>::ArraySequence;

protected:
    ImmutableArraySequence *Instance() override {
        return new ImmutableArraySequence(*this->array);
    }

    
    ImmutableArraySequence *SetInternal(size_t index, T item) override
    {
        DynamicArray<T> newArray(*this->array);
        newArray.Set(index, item);
        return new ImmutableArraySequence(newArray);
    }
    ImmutableArraySequence *AppendInternal(T item) override {
        DynamicArray<T> newArray(*this->array);
        newArray.InsertAt(this->array->GetSize(), item);
        return new ImmutableArraySequence(newArray);
    }
    ImmutableArraySequence *PrependInternal(T item) override {
        DynamicArray<T> newArray(*this->array);
        newArray.InsertAt(0, item);
        return new ImmutableArraySequence(newArray);
    }
    ImmutableArraySequence *InsertAtInternal(size_t index, T item) override
    {
        DynamicArray<T> newArray(*this->array);
        newArray.InsertAt(index, item);
        return new ImmutableArraySequence(newArray);
    }
    ImmutableArraySequence *RemoveAtInternal(size_t index) override
    {
        DynamicArray<T> newArray(*this->array);
        newArray.RemoveAt(index);
        return new ImmutableArraySequence(newArray);
    }

    ImmutableArraySequence *CreateFromArray(const DynamicArray<T> &arr) const override {
        return new ImmutableArraySequence(arr);
    }
public:
    my_type GetType() const override {
        return imm_arr_seq;
    }
};