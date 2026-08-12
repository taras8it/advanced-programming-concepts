//
// Created by Dawid Zalewski on 9/5/2021.
//

#include "logger.h"
#include "program.h"
#include "system_time_source.h"
#include "console_writer.h"
#include "stream_writer.h"
#include <memory>

int main(){
    auto file_writer = std::make_unique<writers::stream_writer>("../log.txt");
    auto text_writer = std::make_unique<writers::console_writer>();
    auto time = std::make_unique<writers::system_time_source>();
    auto log = std::make_unique<loggers::logger>(std::move(text_writer), std::move(time));

    program prog{ std::move(log) };
    prog.run();
}