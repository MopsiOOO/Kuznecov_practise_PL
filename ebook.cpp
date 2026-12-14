#include "ebook.h"

#include <iostream>
#include <string>

Ebook::Ebook(std::string title, std::string author, int year, int pages,
             std::string url)
    : Book(title, author, year, pages), url_(std::move(url)) {
}
std::string Ebook::url() const {
    return url_;
}
// Это демонстрационное сообщение: сетевой запрос и сохранение файла
// в методе не выполняются, URL только выводится.
void Ebook::download() const {
    std::cout << "Началась загрузка книги \"" << title() << "\" с " << url_ << std::endl;
}
// Получаем общие сведения через Book::description(), затем дописываем URL.
// Явный Book:: не запускает повторный виртуальный выбор.
std::string Ebook::description() const {
    return Book::description() + " [URL: " + url_ + "]";
}
