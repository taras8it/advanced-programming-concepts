//
// Created by Oleksandr on 26.11.2022.
//

#ifndef WEEK_5_ASSIGNMENT_H
#define WEEK_5_ASSIGNMENT_H

#include <iostream>

namespace task_1 {
    template <typename T>
    bool greater_than(T a, T b) {
        return a > b;
    }

    template <typename T>
    bool less_than(T a, T b) {
        return a < b;
    }

    template <typename T>
    int compare(T a, T b) {
        if (greater_than(a, b)) return 1;
        else if (less_than(a, b)) return -1;
        else return 0;
    }

    template <typename T, std::size_t SZ>
    T sum(T* array, T init = T{}) {
        for (size_t i = 0; i < SZ; i++) {
            init += array[i];
        }
        return init;
    }
}

namespace task_2 {
    template <std::size_t SZ, typename T>
    T sum(T* array, T init = T{}) {
        for (size_t i = 0; i < SZ; i++) {
            init += array[i];
        }
        return init;
    }
}

namespace task_3 {
    template <std::size_t SZ, typename T>
    T sum(T (&array)[SZ], T init = T{}) {
        for (size_t i = 0; i < SZ; i++) {
            init += array[i];
        }
        return init;
    }
}

namespace task_4 {
    template <typename Container>
    auto sum(const Container& cont, typename Container::value_type init = {}){
        for (auto value: cont){
            init += value;
        }
        return init;
    }
}

namespace task_5 {
    template <typename Iterator, typename T>
    T sum(Iterator begin, Iterator end, T init = T{}) {
        using iter_value = typename std::iterator_traits<Iterator>::value_type;
        static_assert(std::is_same_v<iter_value, T>, "init type should be the same type as the value in iterator");

        for (auto iter = begin; iter != end; iter++) {
            init += *iter;
        }
        return init;
    }
}

namespace task_6 {
    template <typename Iterator>
    auto sum(Iterator begin, Iterator end, typename std::iterator_traits<Iterator>::value_type init = {}) {
        for (auto iter = begin; iter != end; iter++) {
            init += *iter;
        }
        return init;
    }
}

#endif //WEEK_5_ASSIGNMENT_H
