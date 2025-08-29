#pragma once

#include <cstddef>
#include <string>

#include "linked_list.h"
#include "sequence.h"

template <typename T>
class ListSequence : public Sequence<T> {
protected:
    LinkedList<T> *list;

public:
    ListSequence() :
        list(new LinkedList<T>())
    {}
    ListSequence(T *items, size_t count) :
        list(new LinkedList<T>(items, count))
    {}
    ListSequence(const LinkedList<T> &lst) :
        list(new LinkedList<T>(lst))
    {}
    ListSequence(const ListSequence<T> &other) :
        list(new LinkedList<T>(*other.list))
    {}
    
    virtual ~ListSequence() {
        delete list;
    }

    T GetFirst() const override {
        return list->GetFirst();
    }
    T GetLast() const override {
        return list->GetLast();
    }
    T Get(size_t index) const override
    {
        return list->Get(index);
    }
    size_t GetLength() const override {
        return list->GetLength();
    }

    ListSequence *GetSubSequence(size_t start, size_t end) const override
    {
        LinkedList<T> *subList = list->GetSubList(start, end);
        ListSequence *subSequence = CreateFromList(*subList);
        delete subList;
        return subSequence;
    }
    
    my_type GetType() const override = 0;
    std::string ToString() const override {
        return list->ToString();
    }

    LinkedList<T> *GetList() const {
        return list;
    }

protected:
    virtual ListSequence *Instance() = 0;
    virtual ListSequence *CreateFromList(const LinkedList<T> &lst) const = 0;

public:
    ListSequence *Set(size_t index, T item) override {
        ListSequence* new_list = Instance();
        new_list->list->Set(index, item);
        return new_list;
    }
    ListSequence *Append(T item) override {
        ListSequence* new_list = Instance();
        new_list->list->Append(item);
        return new_list;
    }
    ListSequence *Prepend(T item) override {
        ListSequence* new_list = Instance();
        new_list->list->Prepend(item);
        return new_list;
    }
    ListSequence *InsertAt(size_t index, T item) override {
        ListSequence* new_list = Instance();
        new_list->list->InsertAt(index, item);
        return new_list;
    }
    ListSequence *RemoveAt(size_t index) override {
        ListSequence* new_list = Instance();
        new_list->list->RemoveAt(index);
        return new_list;
    }
    
    ListSequence *Concat(const ListSequence &lst) const {
        LinkedList<T> *concatList = list->Concat(*lst.list);
        ListSequence *concatSequence = CreateFromList(*concatList);
        delete concatList;
        return concatSequence;
    }
};

template <typename T>
class MutableListSequence : public ListSequence<T> {
public:
    using ListSequence<T>::ListSequence;

protected:
    MutableListSequence *Instance() override {
        return this;
    }

    MutableListSequence *CreateFromList(const LinkedList<T> &lst) const override {
        return new MutableListSequence(lst);
    }

public:
    my_type GetType() const override {
        return mut_lst_seq;
    }
    MutableListSequence *ConcatInPlace(const ListSequence<T> &lst) {
        this->list->ConcatInPlace(*lst.GetList());
        return this;
    }
};

template <typename T>
class ImmutableListSequence : public ListSequence<T> {
public:
    using ListSequence<T>::ListSequence;

protected:
    ImmutableListSequence *Clone() const {
        return new ImmutableListSequence(*this);
    }

    ImmutableListSequence *Instance() override {
        return Clone();
    }

    ImmutableListSequence *CreateFromList(const LinkedList<T> &lst) const override {
        return new ImmutableListSequence(lst);
    }
public:
    my_type GetType() const override {
        return imm_lst_seq;
    }
};