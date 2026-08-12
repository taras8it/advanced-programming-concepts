//
// Created by Oleksandr on 15.09.2022.
//

#include "system_time_source.h"

namespace writers {
    std::string writers::system_time_source::get_time() const {
        auto time_point = std::time(nullptr);
        auto local_time = std::localtime(&time_point);
        char buffer[16];
        std::strftime(&buffer[0], sizeof(buffer), "%H:%M:%S", local_time);

        return {buffer};
    }

    system_time_source::system_time_source() noexcept = default;
}
