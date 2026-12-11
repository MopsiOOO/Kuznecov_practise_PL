#include "library.h"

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
// Выводит описания книг библиотеки в переданный поток.
std::ostream& operator<<(std::ostream& os, const Library& lib) {
    for (const Book& book : lib.books_) {
        os << book.description() << "\n";
    }
    return os;
}
