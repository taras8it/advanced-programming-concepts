//
// Created by Oleksandr on 17.09.2022.
//

#ifndef ADVANCED_PROGRAMMING_CONCEPTS_1_CONSOLE_WRITER_H
#define ADVANCED_PROGRAMMING_CONCEPTS_1_CONSOLE_WRITER_H

#include "itext_writer.h"

namespace writers {
    class console_writer : public itext_writer {
    public:
        itext_writer& operator<<(std::string_view data) override;
        itext_writer& operator<<(const char * data) override;
        itext_writer& operator<<(char data) override;
        itext_writer& operator<<(int data) override;
        itext_writer& operator<<(double data) override;
    };
}

#endif //ADVANCED_PROGRAMMING_CONCEPTS_1_CONSOLE_WRITER_H
