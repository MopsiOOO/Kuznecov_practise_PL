#include "library.h"

#include <algorithm>
#include <iterator>
#include <stdexcept>

#include "book_comparators.h"

Library::Library() {
}
void Library::add(const Book& book) {
    books_.push_back(book);
}
void Library::remove(int id) {
    if (id >= 0 && id < static_cast<int>(books_.size())) {
        books_.erase(books_.begin() + id);
    }
}
size_t Library::size() const {
    return books_.size();
}

void Library::printReverse(std::ostream& os) const {
    for (auto it = books_.rbegin(); it != books_.rend(); ++it) {
        os << it->description() << "\n";
    }
}
Book Library::first() const {
    if (books_.empty()) {
        throw std::out_of_range("Library is empty");
    }
    return *books_.begin();
}

void Library::sortByYear(bool ascending) {
    std::sort(books_.begin(), books_.end(),
              [ascending](const Book& a, const Book& b) {
                  return ascending ? a.year() < b.year() : a.year() > b.year();
              });
}
void Library::sortByPages() {
    std::sort(books_.begin(), books_.end(), CompareByPages());
}
void Library::sortByTitle() {
    std::sort(books_.begin(), books_.end(),
              [](const Book& a, const Book& b) {
                  return a.title() < b.title();
              });
}

int Library::findByTitle(const std::string& title) const {
    auto it = std::find_if(books_.begin(), books_.end(),
                           [title](const Book& b) { return b.title() == title; });
    if (it == books_.end()) {
        return -1;
    }
    return static_cast<int>(std::distance(books_.begin(), it));
}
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
Library Library::findByYearRange(int from, int to) const {
    Library result;
    std::copy_if(books_.begin(), books_.end(), std::back_inserter(result.books_),
                 [from, to](const Book& b) { return b.year() >= from && b.year() <= to; });
    return result;
}
std::size_t Library::countAvailable() const {
    return std::count_if(books_.begin(), books_.end(),
                         [](const Book& b) { return b.isAvailable(); });
}

void Library::removeByAuthor(const std::string& author) {
    auto it = std::remove_if(books_.begin(), books_.end(),
                             [author](const Book& b) { return b.author() == author; });
    books_.erase(it, books_.end());
}
void Library::removeUnavailable() {
    auto it = std::remove_if(books_.begin(), books_.end(),
                             [](const Book& b) { return !b.isAvailable(); });
    books_.erase(it, books_.end());
}

std::ostream& operator<<(std::ostream& os, const Library& lib) {
    for (auto it = lib.books_.begin(); it != lib.books_.end(); ++it) {
        os << it->description() << "\n";
    }
    return os;
}
