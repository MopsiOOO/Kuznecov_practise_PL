#ifndef EBOOK_H
#define EBOOK_H

#include <string>
#include "book.h"

// Расширяет Book адресом электронной книги.
class Ebook : public Book {
public:
    // Создаёт электронную книгу и сохраняет её URL.
    Ebook(std::string title, std::string author, int year, int pages,
          std::string url);
    // Возвращает URL электронной книги.
    std::string url() const;
    // Печатает сообщение о начале загрузки книги.
    void download() const;
    // Формирует текстовое описание электронной книги с URL.
    std::string description() const override;

private:
    std::string url_;
};

#endif // EBOOK_H
