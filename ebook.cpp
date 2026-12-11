#include "ebook.h"

#include <iostream>
#include <string>

// Создаёт электронную книгу и сохраняет её URL.
Ebook::Ebook(std::string title, std::string author, int year, int pages,
             std::string url)
    : Book(title, author, year, pages), url_(std::move(url)) {
}
// Возвращает URL электронной книги.
std::string Ebook::url() const {
    return url_;
}
// Печатает сообщение о начале загрузки книги.
void Ebook::download() const {
    std::cout << "Началась загрузка книги \"" << title() << "\" с " << url_ << std::endl;
}
// Формирует текстовое описание электронной книги с URL.
std::string Ebook::description() const {
    return Book::description() + " [URL: " + url_ + "]";
}
