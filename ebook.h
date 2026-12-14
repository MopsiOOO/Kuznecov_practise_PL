#ifndef EBOOK_H
#define EBOOK_H

#include <string>
#include "book.h"

class Ebook : public Book {
public:
    Ebook(std::string title, std::string author, int year, int pages,
          std::string url);
    std::string url() const;
    void download() const;
    // override проверяет, что сигнатура совпала с виртуальным методом Book,
    // включая const. Ошибка в сигнатуре будет обнаружена при компиляции.
    std::string description() const override;

private:
    std::string url_;
};

#endif // EBOOK_H
