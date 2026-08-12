//
// Created by Oleksandr on 17.09.2022.
//

#ifndef ADVANCED_PROGRAMMING_CONCEPTS_1_STREAM_WRITER_H
#define ADVANCED_PROGRAMMING_CONCEPTS_1_STREAM_WRITER_H

#include "itext_writer.h"

namespace writers {
    class stream_writer : public itext_writer {
    public:
        explicit stream_writer(std::string file_name);

        itext_writer& operator<<(std::string_view data) override;
        itext_writer& operator<<(const char * data) override;
        itext_writer& operator<<(char data) override;
        itext_writer& operator<<(int data) override;
        itext_writer& operator<<(double data) override;

        ~stream_writer() override;
    private:
        FILE * m_file;
    };
}


#endif //ADVANCED_PROGRAMMING_CONCEPTS_1_STREAM_WRITER_H
