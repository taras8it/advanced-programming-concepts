//
// Created by Oleksandr on 15.09.2022.
//

#ifndef ADVANCED_PROGRAMMING_CONCEPTS_1_ITIME_SOURCE_H
#define ADVANCED_PROGRAMMING_CONCEPTS_1_ITIME_SOURCE_H

#include <string>

class itime_source {
public:
    virtual std::string get_time() const = 0;

    virtual ~itime_source() = default;
};

#endif //ADVANCED_PROGRAMMING_CONCEPTS_1_ITIME_SOURCE_H
