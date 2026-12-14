#include "book.h"

#include <stdexcept>
// Эти константы доступны только внутри book.cpp. Верхний год здесь фиксирован
// в исходнике: значение 2026 также будет отклонено, хотя это реальный год.
namespace {
constexpr int kMinYear = 1450;
constexpr int kMaxYear = 2025;
constexpr int kClassicCutoffYear = 1975;
}

// Поля инициализируются до входа в тело конструктора. std::move разрешает
// перемещение строк из локальных параметров; проверяем уже заполненные поля.
// При исключении готового Book не будет, а созданные строковые поля разрушатся.
Book::Book(std::string title, std::string author, int year, int pages)
    : title_(std::move(title))
    , author_(std::move(author))
    , year_(year)
    , pages_(pages)
    , is_available_(true)
{
    if (!isValidData(title_, author_, year_, pages_)) {
        throw std::invalid_argument("Invalid book data: title and author must be non-empty, "
                                    "year must be between 1450 and 2025, pages must be > 0.");
    }
}

std::string Book::title() const {
    return title_;
}
std::string Book::author() const {
    return author_;
}
int Book::year() const {
    return year_;
}
int Book::pages() const {
    return pages_;
}
bool Book::isAvailable() const {
    return is_available_;
}
std::string Book::description() const {
    return title_ + " by " + author_ + " (" + std::to_string(year_) + ", "
        + std::to_string(pages_) + " pages)";
}
void Book::checkout() {
    is_available_ = false;
}
void Book::returnBook() {
    is_available_ = true;
}
// Вместе с новым названием валидатор получает остальные текущие поля.
// Присваивание стоит после проверки, поэтому пустое название не попадёт в объект.
void Book::updateTitle(std::string new_title) {
    if (!isValidData(new_title, author_, year_, pages_)) {
        throw std::invalid_argument("Invalid title: must be non-empty.");
    }
    title_ = std::move(new_title);
}
void Book::updateAuthor(std::string new_author) {
    if (!isValidData(title_, new_author, year_, pages_)) {
        throw std::invalid_argument("Invalid author: must be non-empty.");
    }
    author_ = std::move(new_author);
}
void Book::updateYear(int new_year) {
    if (!isValidData(title_, author_, new_year, pages_)) {
        throw std::invalid_argument("Invalid year: must be between 1450 and 2025.");
    }
    year_ = new_year;
}
void Book::updatePages(int new_pages) {
    if (!isValidData(title_, author_, year_, new_pages)) {
        throw std::invalid_argument("Invalid pages: must be greater than 0.");
    }
    pages_ = new_pages;
}
// const std::string& позволяет проверить строки без копирования.
// Правила этой версии: непустые строки, год 1450..2025, страницы > 0.
bool Book::isValidData(const std::string& title, const std::string& author,
                       int year, int pages) const {
    if (title.empty() || author.empty()) {
        return false;
    }
    if (year < kMinYear || year > kMaxYear) {
        return false;
    }
    return pages > 0;
}
// Свободная функция использует публичные геттеры: доступ к private ей не нужен.
// Ссылка const Book& позволяет читать исходную книгу без копирования всего Book.
std::string formatBookInfo(const Book& book) {
    return "Title: " + book.title()
        + ", Author: " + book.author()
        + ", Year: " + std::to_string(book.year())
        + ", Pages: " + std::to_string(book.pages())
        + ", Status: " + (book.isAvailable() ? "Available" : "Checked Out");
}
bool isClassic(const Book& book) {
    return book.year() < kClassicCutoffYear;
}
// Проверка темпа стоит перед делением. Приведение к double сохраняет дробную
// часть: 1225 / 50 для int дало бы 24, а здесь результат равен 24.5.
double readingTime(int pages, int pages_per_day) {
    if (pages_per_day <= 0) {
        throw std::invalid_argument("pages_per_day must be greater than 0.");
    }
    return static_cast<double>(pages) / pages_per_day;
}
bool isOlder(const Book& first, const Book& second) {
    return first.year() < second.year();
}
bool compareByYear(const Book& a, const Book& b) {
    return a.year() < b.year();
}
// b1 и b2 — копии. tmp сохраняет первое название перед перезаписью.
// Меняются только title_, остальные поля и исходные объекты сохраняются.
void swap_titles_by_balue(Book b1, Book b2) {
    std::string tmp = b1.title();
    b1.updateTitle(b2.title());
    b2.updateTitle(tmp);
}
// Та же последовательность присваиваний работает с исходными объектами:
// параметры Book& являются другими именами переданных книг.
void swap_titles_by_reference(Book& b1, Book& b2) {
    std::string tmp = b1.title();
    b1.updateTitle(b2.title());
    b2.updateTitle(tmp);
}
bool is_older(const Book& b1, const Book& b2) {
    return b1.year() < b2.year();
}
// Вызов с &book передаёт адрес существующего объекта; p->title() равнозначно
// (*p).title(). Разыменовывать nullptr здесь нельзя: проверки в функции нет.
void swap_titles_by_pointer(Book* b1, Book* b2) {
    std::string tmp = b1->title();
    b1->updateTitle(b2->title());
    b2->updateTitle(tmp);
}
// Этот запрос, в отличие от обмена, разрешает nullptr. Проверяем его до ->.
// false может означать как отсутствие книги, так и уже выданную книгу.
bool is_book_available(const Book* book) {
    if (book == nullptr) {
        return false;
    }
    return book->isAvailable();
}