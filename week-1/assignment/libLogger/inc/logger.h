//
// Created by Dawid Zalewski on 17/08/2021.
//

#ifndef LESSON_LOGGER_H
#define LESSON_LOGGER_H

#include <iostream>
#include "ilogger.h"
#include "itime_source.h"
#include "itext_writer.h"

namespace loggers {
class logger: public loggers::ilogger {
    public:
        explicit logger(std::unique_ptr<itext_writer> writer, std::unique_ptr<itime_source> time_source) noexcept;
        void log(const std::string_view & msg) const override;
    private:
        std::unique_ptr<itext_writer> m_writer;
        std::unique_ptr<itime_source> m_time_source;
        void output_time() const;
    };
}

#endif //LESSON_LOGGER_H
