#include <iostream>
#include "dynamic_array.h"

class oops {
    int n_;
public:
    oops(int n): n_{n}{}
    operator int() const { return n_; }
};

int main() {
    dynamic_array<oops> arr{19};

    for (int i = 0; i < 20; i++) {
        oops o{i};
        arr.push_back(o);
    }

    dynamic_array<oops> arr2;

    arr2 = arr;

//    const oops a{10};
//    auto i = arr.insert(arr.begin() + 5, a);
//    std::cout << "insert 1: " << *i << std::endl;
//
//    auto i1 = arr.insert(arr.begin() + 21, oops{10});
//    std::cout << "insert 2: " << *i1 << std::endl;

//    auto e = arr.erase(arr.begin() + 1);
//    std::cout << "erase 1: " << *e << std::endl;
//
//    const oops * erase_iter = arr.begin() + 2;
//    auto e1 = arr.erase(erase_iter);
//    std::cout << "erase 2: " << *e1 << std::endl;
//
//    auto e2 = arr.erase(arr.begin(), arr.begin() + 2);
//    std::cout << "erase 3: " << *e2 << std::endl;

    const oops * first = arr.begin() + 1;
    const oops * last = arr.begin() + 4;
    auto e3 = arr.erase(first, last);
    std::cout << "erase 4: " << *e3 << std::endl;

    for (auto & iter : arr) {
        std::cout << iter << ' ';
    }
    return 0;
}