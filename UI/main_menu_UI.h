#pragma once

#include <iostream>
#include <string>
#include <stdexcept>

#include "manual_read.h"
#include "dynamic_array.h"
#include "sequence.h"
#include "assign_UI.h"
#include "concat_UI.h"

template <typename T>
size_t SaveOrNot(T *el) {
    std::cout << "Save or not?\n"
        "1. Save and back to menu\n"
        "0. Cancel\n";
    while (true) {
        std::cout << "\nChoice: ";
        size_t choice = ReadOne<size_t>();
        if (choice == 0) {
            delete el;
            return 0;
        }
        else if (choice == 1) {
            return 1;
        }
        else {
            try {
                throw InvalidInput(std::to_string(choice),"Wrong index of option");
            }
            catch (const InvalidInput &e) {
                std::cout << e.what();
            }
            return 0;
        }
    }
}

template <typename T>
Sequence<T> *SequenceUI(Sequence<T> *&seq) {
    std::cout << "--- Operations ---\n" <<
        "1. Back to menu\n"
        "\n"
        "2. Print sequence\n"
        "3. Get first element\n"
        "4. Get last element\n"
        "5. Get element by index\n"
        "6. Get length\n"
        "7. Get subsequence\n"
        "\n"
        "8. Change element by index\n"
        "9. Append\n"
        "10. Prepend\n"
        "11. Insert element by index\n"
        "12. Remove element by index\n" <<
        ((seq->GetType() == mut_lst_seq ||
            seq->GetType() == imm_lst_seq) ? 
            "\n"
            "13. Concatenate\n" : "") <<
        "\n"
        "0. Delete and back to menu\n";
    while (true) {
        try {
            std::cout << "\nOperation: ";
            size_t operation = ReadOne<size_t>();
            
            if (operation == 0) {
                delete seq;
                return nullptr;
            }
            else if (operation == 1) {
                return nullptr;
            }
            else {
                switch (operation) {
                    case 2: {
                        std::cout << "Current sequence: " << seq->ToString() << "\n";
                        break;
                    }
                    case 3: {
                        std::cout << "First element: " << seq->GetFirst() << "\n";
                        break;
                    }
                    case 4: {
                        std::cout << "Last element: " << seq->GetLast() << "\n";
                        break;
                    }
                    case 5: {
                        std::cout << "Get by index: ";
                        size_t index = ReadOne<size_t>();
                        std::cout << seq->Get(index) << "\n";
                        break;
                    }
                    case 6: {
                        std::cout << "Length: " << seq->GetLength() << "\n";
                        break;
                    }
                    case 7: {
                        std::cout << "Get subsequence start and end indexes: ";
                        DynamicArray<size_t> *indexes = ReadMany<size_t>(2);
                        Sequence<T> *subseq = seq->GetSubSequence(indexes->Get(0), indexes->Get(1));
                        std::cout << subseq->ToString() << "\n";
                        delete indexes;
                        if (SaveOrNot(subseq) == 1) {
                            return subseq;
                        }
                        break;
                    }
                    case 8: {
                        std::cout << "Change by index: ";
                        size_t index = ReadOne<size_t>();
                        std::cout << "Value: ";
                        T value = ReadOne<T>();
                        if (seq->GetType() == mut_arr_seq ||
                            seq->GetType() == mut_lst_seq) {
                            seq->Set(index, value);
                        }
                        else {
                            Sequence<T> *new_seq = seq->Set(index, value);
                            if (SaveOrNot(new_seq) == 1) {
                                return new_seq;
                            }
                        }
                        break;
                    }
                    case 9: {
                        std::cout << "Append value: ";
                        T value = ReadOne<T>();
                        if (seq->GetType() == mut_arr_seq ||
                            seq->GetType() == mut_lst_seq) {
                            seq->Append(value);
                        }
                        else {
                            Sequence<T> *new_seq = seq->Append(value);
                            if (SaveOrNot(new_seq) == 1) {
                                return new_seq;
                            }
                        }
                        break;
                    }
                    case 10: {
                        std::cout << "Prepend value: ";
                        T value = ReadOne<T>();
                        if (seq->GetType() == mut_arr_seq ||
                            seq->GetType() == mut_lst_seq) {
                            seq->Prepend(value);
                        }
                        else {
                            Sequence<T> *new_seq = seq->Prepend(value);
                            if (SaveOrNot(new_seq) == 1) {
                                return new_seq;
                            }
                        }
                        break;
                    }
                    case 11: {
                        std::cout << "Insert by index: ";
                        size_t index = ReadOne<size_t>();
                        std::cout << "Value: ";
                        T value = ReadOne<T>();
                        if (seq->GetType() == mut_arr_seq ||
                            seq->GetType() == mut_lst_seq) {
                            seq->InsertAt(index, value);
                        }
                        else {
                            Sequence<T> *new_seq = seq->InsertAt(index, value);
                            if (SaveOrNot(new_seq) == 1) {
                                return new_seq;
                            }
                        }
                        break;
                    }
                    case 12: {
                        std::cout << "Remove by index: ";
                        size_t index = ReadOne<size_t>();
                        seq->RemoveAt(index);
                        break;
                    }
                    case 13: {
                        if ((seq->GetType() == mut_lst_seq ||
                            seq->GetType() == imm_lst_seq)) {
                            Sequence<T> *new_seq = ConcatUI(seq);
                            if (SaveOrNot(new_seq) == 1) {
                                return new_seq;
                            }
                        }
                        else {
                            throw InvalidInput(std::to_string(operation), "Wrong index of operation");
                        }
                        break;
                    }
                    default: {
                        throw InvalidInput(std::to_string(operation), "Wrong index of operation");
                        break;
                    }
                }
            }
        }
        catch (const std::logic_error &e) {
            std::cout << e.what();
        }
    }
}

ISequence *ISequenceToSequenceUI(ISequence *iseq, my_element_type el_type) {
    if (el_type == int_type) {
        Sequence<int> *seq = dynamic_cast<Sequence<int>*>(iseq);
        return SequenceUI(seq);
    }
    else if (el_type == double_type) {
        Sequence<double> *seq = dynamic_cast<Sequence<double>*>(iseq);
        return SequenceUI(seq);
    }
    else {
        throw UnsupportedType();
    }
}

void MainMenuUI() {
    DynamicArray<ISequence*> *list_of_seq = new DynamicArray<ISequence*>();
    while (true) {
        std::cout << "--- Main menu ---\n"
            "\n"
            "1. Create new sequence\n";
        for (size_t i = 0; i < list_of_seq->GetSize(); i++) {
            ISequence *curr_print_seq = list_of_seq->Get(i);
            std::cout << (i + 2) << ". " <<
                ToString(curr_print_seq->GetElementType()) <<
                " " << ToString(curr_print_seq->GetType()) <<
                " " << curr_print_seq->ToString() << "\n";
        }
        std::cout << "0. Exit\n";
        size_t choice;
        while (true) {
            std::cout << "\nChoice: ";
            try {
                choice = ReadOne<size_t>();
                if (choice > 1 + list_of_seq->GetSize()) {
                    throw InvalidInput(std::to_string(choice), "Wrong index of operation");
                }
                break;
            }
            catch (const InvalidInput &e) {
                std::cout << e.what() << "\n";
            }
        }
        
        if (choice == 0) {
            break;
        }
        else if (choice == 1) {
            ISequence *iseq = AssignUI();
            list_of_seq->InsertAt(list_of_seq->GetSize(), iseq);

            ISequence *new_iseq = ISequenceToSequenceUI(iseq, iseq->GetElementType());
            if (new_iseq != nullptr) {
                list_of_seq->InsertAt(list_of_seq->GetSize(), new_iseq);
            }
        }
        else {
            choice -= 2;
            ISequence *new_iseq = ISequenceToSequenceUI(list_of_seq->Get(choice), list_of_seq->Get(choice)->GetElementType());
            if (new_iseq != nullptr) {
                list_of_seq->InsertAt(list_of_seq->GetSize(), new_iseq);
            }
        }
    }
    delete list_of_seq;
}