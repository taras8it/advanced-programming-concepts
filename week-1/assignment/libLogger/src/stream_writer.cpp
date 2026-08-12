//
// Created by Oleksandr on 17.09.2022.
//

#include <string>
#include "stream_writer.h"

writers::stream_writer::stream_writer(std::string file_name) : m_file(std::fopen(&file_name[0], "w")) {}

itext_writer &writers::stream_writer::operator<<(std::string_view data) {
    std::fprintf(m_file, "%s", &data[0]);
    return *this;
}

itext_writer &writers::stream_writer::operator<<(const char *data) {
    std::fprintf(m_file, "%s", data);
    return *this;
}

itext_writer &writers::stream_writer::operator<<(char data) {
    std::fprintf(m_file, "%c", data);
    return *this;
}

itext_writer &writers::stream_writer::operator<<(int data) {
    std::fprintf(m_file, "%d", data);
    return *this;
}

itext_writer &writers::stream_writer::operator<<(double data) {
    std::fprintf(m_file, "%f", data);
    return *this;
}

writers::stream_writer::~stream_writer() {
    std::fflush(m_file);
    std::fclose(m_file);
}
