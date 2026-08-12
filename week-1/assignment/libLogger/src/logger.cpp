//
// Created by Dawid Zalewski on 22/08/2021.
//

#include "logger.h"
#include "system_time_source.h"

namespace loggers {
    logger::logger(std::unique_ptr<itext_writer> writer, std::unique_ptr<itime_source> time_source) noexcept :
    m_writer{std::move(writer)},
    m_time_source{std::move(time_source)} {}

    void logger::log(const std::string_view & msg) const {
        *m_writer << '[';
        output_time();
        *m_writer << "]: " <<  msg << '\n';
    }

    void logger::output_time() const {
        *m_writer << m_time_source->get_time();
    }
}