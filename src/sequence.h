#pragma once

#include <cstddef>
#include <string>

enum my_type {
    mut_arr_seq, 
    imm_arr_seq, 
    mut_lst_seq, 
    imm_lst_seq
};

std::string ToString(my_type t) {
    switch (t) {
        case mut_arr_seq: {
            return "mut_arr_seq";
        }
        case imm_arr_seq: {
            return "imm_arr_seq";
        }
        case mut_lst_seq: {
            return "mut_lst_seq";
        }
        case imm_lst_seq: {
            return "imm_lst_seq";
        }
        default: {
            return "unknown_seq_type";
        }
    }
}

enum my_element_type {
    int_type, 
    double_type, 
    unknown_type
};

std::string ToString(my_element_type t) {
    switch (t) {
        case int_type: {
            return "int   ";
        }
        case double_type: {
            return "double";
        }
        default: {
            return "unknown_element_type";
        }
    }
}





class ISequence {
public:
    virtual ~ISequence() = default;
    
    virtual size_t GetLength() const = 0;
    virtual my_type GetType() const = 0;
    virtual my_element_type GetElementType() const = 0;
    virtual std::string ToString() const = 0;
};

template <typename T>
class Sequence : public ISequence {
public:
    virtual ~Sequence() = default;

    virtual T GetFirst() const = 0;
    virtual T GetLast() const = 0;
    virtual T Get(size_t index) const = 0;
    size_t GetLength() const override = 0;
    virtual Sequence *GetSubSequence(size_t start, size_t end) const = 0;
    my_type GetType() const override = 0;
    my_element_type GetElementType() const override {
        if constexpr (std::is_same_v<T, int>) {
            return int_type;
        }
        else if constexpr (std::is_same_v<T, double>) {
            return double_type;
        }
        else {
            return unknown_type;
        }
    }
    std::string ToString() const override = 0;

    virtual Sequence *Set(size_t index, T item) = 0;
    virtual Sequence *Append(T item) = 0;
    virtual Sequence *Prepend(T item) = 0;
    virtual Sequence *InsertAt(size_t index, T item) = 0;
    virtual Sequence *RemoveAt(size_t index) = 0;
};