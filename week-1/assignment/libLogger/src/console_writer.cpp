//
// Created by Oleksandr on 17.09.2022.
//

#include <iostream>
#include "console_writer.h"

itext_writer &writers::console_writer::operator<<(std::string_view data) {
    std::cout << data;
    return *this;
}

itext_writer &writers::console_writer::operator<<(const char * data) {
    std::cout << data;
    return *this;
}

itext_writer &writers::console_writer::operator<<(char data) {
    std::cout << data;
    return *this;
}

itext_writer &writers::console_writer::operator<<(int data) {
    std::cout << data;
    return *this;
}

itext_writer &writers::console_writer::operator<<(double data) {
    std::cout << data;
    return *this;
}
