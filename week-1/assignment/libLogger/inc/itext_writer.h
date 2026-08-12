//
// Created by Oleksandr on 17.09.2022.
//

#ifndef ADVANCED_PROGRAMMING_CONCEPTS_1_ITEXT_WRITER_H
#define ADVANCED_PROGRAMMING_CONCEPTS_1_ITEXT_WRITER_H


#include <string_view>

struct itext_writer {
    virtual itext_writer& operator<<(std::string_view data) = 0;
    virtual itext_writer& operator<<(const char * data) = 0;
    virtual itext_writer& operator<<(char data) = 0;
    virtual itext_writer& operator<<(int data) = 0;
    virtual itext_writer& operator<<(double data) = 0;

    virtual ~itext_writer() = default;
};


#endif //ADVANCED_PROGRAMMING_CONCEPTS_1_ITEXT_WRITER_H
