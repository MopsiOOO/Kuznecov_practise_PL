#include "library.h"

#include <algorithm>
#include <iterator>
#include <stdexcept>

#include "book_comparators.h"

// Создаёт пустую библиотеку.
Library::Library() {
}
// Добавляет копию книги в конец вектора.
void Library::add(const Book& book) {
    books_.push_back(book);
}
// Удаляет книгу по индексу, если индекс входит в границы вектора.
void Library::remove(int id) {
    if (id >= 0 && id < static_cast<int>(books_.size())) {
        books_.erase(books_.begin() + id);
    }
}
// Возвращает количество книг в библиотеке.
size_t Library::size() const {
    return books_.size();
}

// Выводит книги от последней к первой.
void Library::printReverse(std::ostream& os) const {
    for (auto it = books_.rbegin(); it != books_.rend(); ++it) {
        os << it->description() << "\n";
    }
}
// Возвращает копию первой книги. Пустая библиотека вызывает исключение.
Book Library::first() const {
    if (books_.empty()) {
        throw std::out_of_range("Library is empty");
    }
    return *books_.begin();
}

// Сортирует книги по году, направление задаётся параметром ascending.
void Library::sortByYear(bool ascending) {
    std::sort(books_.begin(), books_.end(),
              [ascending](const Book& a, const Book& b) {
                  return ascending ? a.year() < b.year() : a.year() > b.year();
              });
}
// Сортирует книги по возрастанию числа страниц.
void Library::sortByPages() {
    std::sort(books_.begin(), books_.end(), CompareByPages());
}
// Сортирует книги по названию в лексикографическом порядке.
void Library::sortByTitle() {
    std::sort(books_.begin(), books_.end(),
              [](const Book& a, const Book& b) {
                  return a.title() < b.title();
              });
}

// Возвращает индекс первого точного совпадения названия или -1.
int Library::findByTitle(const std::string& title) const {
    auto it = std::find_if(books_.begin(), books_.end(),
                           [title](const Book& b) { return b.title() == title; });
    if (it == books_.end()) {
        return -1;
    }
    return static_cast<int>(std::distance(books_.begin(), it));
}
// Собирает книги с указанным автором в новую библиотеку.
Library Library::findByAuthor(const std::string& author) const {
    Library result;
    auto it = books_.begin();
    while ((it = std::find_if(it, books_.end(),
                              [author](const Book& b) { return b.author() == author; }))
           != books_.end()) {
        result.add(*it);
        ++it;
    }
    return result;
}
// Собирает книги, изданные между from и to включительно.
Library Library::findByYearRange(int from, int to) const {
    Library result;
    std::copy_if(books_.begin(), books_.end(), std::back_inserter(result.books_),
                 [from, to](const Book& b) { return b.year() >= from && b.year() <= to; });
    return result;
}
// Считает книги, которые сейчас доступны для выдачи.
std::size_t Library::countAvailable() const {
    return std::count_if(books_.begin(), books_.end(),
                         [](const Book& b) { return b.isAvailable(); });
}

// Удаляет все книги указанного автора.
void Library::removeByAuthor(const std::string& author) {
    auto it = std::remove_if(books_.begin(), books_.end(),
                             [author](const Book& b) { return b.author() == author; });
    books_.erase(it, books_.end());
}
// Удаляет из библиотеки все выданные книги.
void Library::removeUnavailable() {
    auto it = std::remove_if(books_.begin(), books_.end(),
                             [](const Book& b) { return !b.isAvailable(); });
    books_.erase(it, books_.end());
}

// Выводит описания книг библиотеки в переданный поток.
std::ostream& operator<<(std::ostream& os, const Library& lib) {
    for (auto it = lib.books_.begin(); it != lib.books_.end(); ++it) {
        os << it->description() << "\n";
    }
    return os;
}
