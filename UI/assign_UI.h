#pragma once

#include <iostream>
#include <string>
#include <stdexcept>

#include "manual_read.h"
#include "dynamic_array.h"
#include "sequence.h"
#include "array_sequence.h"
#include "list_sequence.h"


template <typename T>
T *dynamic_arr_to_c_arr(DynamicArray<T> *arr) {
    T *result = new T[arr->GetSize()];
    for (size_t i = 0; i < arr->GetSize(); i++) {
        result[i] = arr->Get(i);
    }
    return result;
}

template <typename Ts, typename Te>
Ts *CreationUI() {
    while (true) {
        try {
            std::cout << "\nSequence: ";
            DynamicArray<Te> *arr = ReadMany<Te>();
            Te *c_arr = dynamic_arr_to_c_arr(arr);
            Ts *seq = new Ts(c_arr, arr->GetSize());

            delete arr;
            delete[] c_arr;
            return seq;
        }
        catch (const InvalidInput &e) {
            std::cout << e.what() << "\n";
        }
    }
}

template <typename T>
ISequence *ConcretelyTypeCreation(my_type seq_type) {
    ISequence *seq = nullptr;
    if (seq_type == mut_arr_seq) {
        seq = CreationUI<MutableArraySequence<T>, T>();
    }
    else if (seq_type == imm_arr_seq) {
        seq = CreationUI<ImmutableArraySequence<T>, T>();
    }
    else if (seq_type == mut_lst_seq) {
        seq = CreationUI<MutableListSequence<T>, T>();
    }
    else if (seq_type == imm_lst_seq) {
        seq = CreationUI<ImmutableListSequence<T>, T>();
    }
    else {
        throw UnsupportedType();
    }
    return seq;
}



ISequence *ConcretelyElementTypeCreation(my_type seq_type, my_element_type el_type) {
    ISequence *seq = nullptr;
    if (el_type == int_type) {
        seq = ConcretelyTypeCreation<int>(seq_type);
    }
    else if (el_type == double_type) {
        seq = ConcretelyTypeCreation<double>(seq_type);
    }
    else {
        throw UnsupportedType();
    }
    return seq;
}

ISequence *AssignUI() {
    ISequence *seq = nullptr;
    std::cout << "--- Sequence creation ---\n";
    while (true) {
        size_t org_in_mem_choice, mut_choice, element_type_choice;

        std::cout << "\nOrganisation in memory:\n"
            "1. Dynamic array\n"
            "2. Linked list\n";
        while (true) {
            try {
                std::cout << "\nSelect organisation: ";
                org_in_mem_choice = ReadOne<size_t>();
                if (org_in_mem_choice < 1 ||
                    org_in_mem_choice > 2) {
                    throw InvalidInput(std::to_string(org_in_mem_choice), "Selection must be in 1-2");
                }
                break;
            }
            catch (const InvalidInput &e) {
                std::cout << e.what();
            }
        }
        
        std::cout << "\nMutability:\n"
            "1. Mutable\n"
            "2. Immutable\n";
        while (true) {
            try {
                std::cout << "\nSelect mutability: ";
                mut_choice = ReadOne<size_t>();
                if (mut_choice < 1 ||
                    mut_choice > 2) {
                    throw InvalidInput(std::to_string(mut_choice), "Selection must be in 1-2");
                }
                break;
            }
            catch (const InvalidInput &e) {
                std::cout << e.what();
            }
        }
        
        std::cout << "\nElement type:\n"
            "1. int\n"
            "2. double\n";
        while (true) {
            try {
                std::cout << "\nSelect element type: ";
                element_type_choice = ReadOne<size_t>();
                if (element_type_choice < 1 ||
                    element_type_choice > 2) {
                    throw InvalidInput(std::to_string(element_type_choice), "Selection must be in 1-2");
                }
                break;
            }
            catch (const InvalidInput &e) {
                std::cout << e.what();
            }
        }

        my_type seq_type;
        if (org_in_mem_choice == 1 && mut_choice == 1) {
            seq_type = mut_arr_seq;
        }
        else if (org_in_mem_choice == 1 && mut_choice == 2) {
            seq_type = imm_arr_seq;
        }
        else if (org_in_mem_choice == 2 && mut_choice == 1) {
            seq_type = mut_lst_seq;
        }
        else if (org_in_mem_choice == 2 && mut_choice == 2) {
            seq_type = imm_lst_seq;
        }
        else {
            throw UnsupportedType();
        }
        
        my_element_type el_type;
        if (element_type_choice == 1) {
            el_type = int_type;
        }
        else if (element_type_choice == 2) {
            el_type = double_type;
        }
        else {
            throw UnsupportedType();
        }

        seq = ConcretelyElementTypeCreation(seq_type, el_type);
        
        if (seq != nullptr) {
            break;
        }
    }
    return seq;
}

