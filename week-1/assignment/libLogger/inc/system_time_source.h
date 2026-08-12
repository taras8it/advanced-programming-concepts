//
// Created by Oleksandr on 15.09.2022.
//

#ifndef ADVANCED_PROGRAMMING_CONCEPTS_1_SYSTEM_TIME_SOURCE_H
#define ADVANCED_PROGRAMMING_CONCEPTS_1_SYSTEM_TIME_SOURCE_H


#include "itime_source.h"

namespace writers {
    class system_time_source: public itime_source {
    public:
        system_time_source() noexcept;
        std::string get_time() const override;
    };
}


#endif //ADVANCED_PROGRAMMING_CONCEPTS_1_SYSTEM_TIME_SOURCE_H
