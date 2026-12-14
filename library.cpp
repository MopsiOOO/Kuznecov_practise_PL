#include "library.h"

#include <algorithm>
#include <iterator>
#include <stdexcept>

#include "book_comparators.h"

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

// Обратные итераторы меняют порядок обхода, но не расположение книг в vector.
// ++it движется к предыдущему элементу обычного порядка; rend не разыменовываем.
void Library::printReverse(std::ostream& os) const {
    for (auto it = books_.rbegin(); it != books_.rend(); ++it) {
        os << it->description() << "\n";
    }
}
// В пустом vector begin()==end(): разыменование недопустимо.
// После проверки возвращается копия Book, а не ссылка на элемент.
Book Library::first() const {
    if (books_.empty()) {
        throw std::out_of_range("Library is empty");
    }
    return *books_.begin();
}

// Диапазон [begin,end) включает все книги; end указывает за последнюю.
// [ascending] сохраняет копию флага внутри лямбды. Сортировка меняет vector,
// но порядок книг с одинаковым годом std::sort не гарантирует.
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

// find_if возвращает первый подходящий итератор или end. Сначала проверяем
// отсутствие, затем distance даёт индекс в текущем (возможно отсортированном) vector.
int Library::findByTitle(const std::string& title) const {
    auto it = std::find_if(books_.begin(), books_.end(),
                           [title](const Book& b) { return b.title() == title; });
    if (it == books_.end()) {
        return -1;
    }
    return static_cast<int>(std::distance(books_.begin(), it));
}
// Повторяем поиск в оставшейся части диапазона. После совпадения нужен ++it:
// иначе find_if снова найдёт ту же книгу и цикл не продвинется. result хранит копии.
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
// copy_if копирует совпадения в result. back_inserter добавляет их через
// push_back, поэтому не требуется заранее менять размер пустого result.books_.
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

// remove_if уплотняет оставшиеся книги и возвращает новый логический конец.
// Размер vector пока прежний; erase удаляет хвост и только тогда уменьшает size.
// Состояние объектов в хвосте до erase не используется.
void Library::removeByAuthor(const std::string& author) {
    auto it = std::remove_if(books_.begin(), books_.end(),
                             [author](const Book& b) { return b.author() == author; });
    books_.erase(it, books_.end());
}
// Условие удаления — отрицание isAvailable(): true получает выданная книга.
// Как и выше, для физического удаления нужна пара remove_if + erase.
void Library::removeUnavailable() {
    auto it = std::remove_if(books_.begin(), books_.end(),
                             [](const Book& b) { return !b.isAvailable(); });
    books_.erase(it, books_.end());
}

// friend-объявление разрешает читать private books_. Константная ссылка
// исключает копирование всей библиотеки; возвращаем os для цепочки вывода.
std::ostream& operator<<(std::ostream& os, const Library& lib) {
    for (auto it = lib.books_.begin(); it != lib.books_.end(); ++it) {
        os << it->description() << "\n";
    }
    return os;
}
