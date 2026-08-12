//
// Created by Oleksandr on 26.11.2022.
//
#include <iostream>
#include "assignment.h"
#include <vector>

int main() {
    int a = 1;
    int b = 2;
    std::cout << "Task 1:\n";
    std::cout << "greater_than: " << task_1::greater_than(a, b) << std::endl;
    std::cout << "less than: " << task_1::less_than(a, b) << std::endl;
    std::cout << "compare: " << task_1::compare(a, b) << std::endl;

    double fractions[] {0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9};
    auto sum_1 = task_1::sum<double, 9>(fractions, 0.0);
    std::cout << "sum: " << sum_1 << std::endl;

    std::cout << "Task 2:\n";
    auto sum_2 = task_2::sum<9>(fractions, 0.0);
    std::cout << "sum: " << sum_2 << std::endl;

    std::cout << "Task 3:\n";
    auto sum_3 = task_3::sum(fractions, 0.0);
    std::cout << "sum: " << sum_3 << std::endl;

    std::vector numbers{0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9};

    std::cout << "Task 4:\n";
    auto sum_4 = task_4::sum(numbers, 0);
    std::cout << "sum: " << sum_4 << std::endl;

    std::cout << "Task 5:\n";

    // Failing case:
    // task_5::sum(numbers.begin(), numbers.begin() + 5, 0);

    auto sum_5 = task_5::sum(numbers.begin(), numbers.begin() + 5, 0.0);
    std::cout << "sum: " << sum_5 << std::endl;

    std::cout << "Task 6:\n";
    auto sum_6 = task_6::sum(numbers.begin(), numbers.begin() + 5, 0);
    std::cout << "sum: " << sum_6 << std::endl;

    return 0;
};