#pragma once

#include <iostream>

#include "manual_read.h"
#include "list_sequence.h"
#include "assign_UI.h"


template <typename T>
ListSequence<T> *ConcatUI(Sequence<T> *seq) {
    ListSequence<T> *lseq = dynamic_cast<ListSequence<T>*>(seq);
    std::cout << "--- Concat ---\n"
        "First sequence:\n";
    ListSequence<T> *first_seq = ConcatOptionUI(lseq);

    std::cout << "Second sequence:\n";
    ListSequence<T> *second_seq = ConcatOptionUI(lseq);

    ListSequence<T> *result_seq = first_seq->Concat(*second_seq);
    delete first_seq;
    delete second_seq;
    return result_seq;
}

template <typename T>
ListSequence<T> *ConcatOptionUI(Sequence<T> *seq) {
    ListSequence<T> *lseq = dynamic_cast<ListSequence<T>*>(seq);
    ListSequence<T> *chosen_seq = nullptr;
    
    std::cout << "Options:\n"
        "1. Input new\n"
        "2. Subsequence\n"
        "3. Current\n"
        "\n";
    while (true) {
        std::cout << "\nOption: ";
        try {
            size_t choice = ReadOne<size_t>();
            switch (choice) {
                case 1: {
                    if (seq->GetType() == mut_lst_seq) {
                        chosen_seq = CreationUI<MutableListSequence<T>, T>();
                    }
                    else if (seq->GetType() == imm_lst_seq) {
                        chosen_seq = CreationUI<ImmutableListSequence<T>, T>();
                    }
                    break;
                }
                case 2: {
                    std::cout << "Start and end index: ";
                    DynamicArray<size_t> *indexes = ReadMany<size_t>(2);
                    chosen_seq = lseq->GetSubSequence(
                        indexes->Get(0), indexes->Get(1));
                    delete indexes;
                    break;
                }
                case 3: {
                    if (lseq->GetLength() == 0) {
                    if (seq->GetType() == mut_lst_seq) {
                        chosen_seq = new MutableListSequence<T>();
                    }
                    else if (seq->GetType() == imm_lst_seq) {
                        chosen_seq = new ImmutableListSequence<T>();
                    }
                    }
                    else {
                        chosen_seq = lseq->GetSubSequence(
                            0, lseq->GetLength() - 1);
                    }
                    break;
                }
                default: {
                    throw InvalidInput(std::to_string(choice),"Wrong index of option");
                    break;
                }
            }
            break;
        }
        catch (const std::logic_error &e) {
            std::cout << e.what() << "\n";
        }
    }
    return chosen_seq;
}
