#include "library.h"

Library::Library() {
}
// push_back копирует книгу в vector, потому что параметр — const Book&.
// Исходная книга остаётся у вызывающего кода.
void Library::add(const Book& book) {
    books_.push_back(book);
}
// Сначала проверяем индекс, затем получаем итератор begin()+id.
// erase уменьшает size и сдвигает все последующие элементы на одну позицию.
void Library::remove(int id) {
    if (id >= 0 && id < static_cast<int>(books_.size())) {
        books_.erase(books_.begin() + id);
    }
}
size_t Library::size() const {
    return books_.size();
}
// friend-объявление разрешает читать private books_. Константная ссылка
// исключает копирование всей библиотеки; возвращаем os для цепочки вывода.
std::ostream& operator<<(std::ostream& os, const Library& lib) {
    for (const Book& book : lib.books_) {
        os << book.description() << "\n";
    }
    return os;
}
