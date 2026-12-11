#include "book.h"

#include <stdexcept>
namespace {
constexpr int kMinYear = 1450;
constexpr int kMaxYear = 2025;
constexpr int kClassicCutoffYear = 1975;
}

// Создаёт доступную книгу и проверяет её данные перед завершением конструктора.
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

// Геттер названия книги.
std::string Book::title() const {
    return title_;
}
// Геттер имени автора.
std::string Book::author() const {
    return author_;
}
// Геттер года издания.
int Book::year() const {
    return year_;
}
// Геттер количества страниц.
int Book::pages() const {
    return pages_;
}
// Возвращает true, если книгу можно выдать.
bool Book::isAvailable() const {
    return is_available_;
}
// Формирует текстовое описание книги.
std::string Book::description() const {
    return title_ + " by " + author_ + " (" + std::to_string(year_) + ", "
        + std::to_string(pages_) + " pages)";
}
// Помечает книгу как выданную.
void Book::checkout() {
    is_available_ = false;
}
// Снова делает книгу доступной.
void Book::returnBook() {
    is_available_ = true;
}
// Сеттер названия. Проверяет, что новое название непустое, и затем сохраняет его.
void Book::updateTitle(std::string new_title) {
    if (!isValidData(new_title, author_, year_, pages_)) {
        throw std::invalid_argument("Invalid title: must be non-empty.");
    }
    title_ = std::move(new_title);
}
// Сеттер автора. Сохраняет новое имя после проверки, что оно непустое.
void Book::updateAuthor(std::string new_author) {
    if (!isValidData(title_, new_author, year_, pages_)) {
        throw std::invalid_argument("Invalid author: must be non-empty.");
    }
    author_ = std::move(new_author);
}
// Сеттер года. Принимает год от 1450 до 2025 включительно.
void Book::updateYear(int new_year) {
    if (!isValidData(title_, author_, new_year, pages_)) {
        throw std::invalid_argument("Invalid year: must be between 1450 and 2025.");
    }
    year_ = new_year;
}
// Сеттер количества страниц. Принимает только положительное число.
void Book::updatePages(int new_pages) {
    if (!isValidData(title_, author_, year_, new_pages)) {
        throw std::invalid_argument("Invalid pages: must be greater than 0.");
    }
    pages_ = new_pages;
}
// Валидатор. Проверяет непустые название и автора, год 1450–2025 и положительное число страниц.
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
// Собирает данные книги и статус выдачи в одну строку.
std::string formatBookInfo(const Book& book) {
    return "Title: " + book.title()
        + ", Author: " + book.author()
        + ", Year: " + std::to_string(book.year())
        + ", Pages: " + std::to_string(book.pages())
        + ", Status: " + (book.isAvailable() ? "Available" : "Checked Out");
}
// Считает классикой книги, изданные до 1975 года.
bool isClassic(const Book& book) {
    return book.year() < kClassicCutoffYear;
}
// Делит число страниц на темп чтения. При неположительном темпе выбрасывает исключение.
double readingTime(int pages, int pages_per_day) {
    if (pages_per_day <= 0) {
        throw std::invalid_argument("pages_per_day must be greater than 0.");
    }
    return static_cast<double>(pages) / pages_per_day;
}
// Сравнивает годы издания. Более ранний год означает более старую книгу.
bool isOlder(const Book& first, const Book& second) {
    return first.year() < second.year();
}
// Сравнивает книги по возрастанию года издания.
bool compareByYear(const Book& a, const Book& b) {
    return a.year() < b.year();
}
// Меняет названия у копий книг, переданных по значению.
void swap_titles_by_balue(Book b1, Book b2) {
    std::string tmp = b1.title();
    b1.updateTitle(b2.title());
    b2.updateTitle(tmp);
}
// Меняет названия у исходных книг, переданных по ссылке.
void swap_titles_by_reference(Book& b1, Book& b2) {
    std::string tmp = b1.title();
    b1.updateTitle(b2.title());
    b2.updateTitle(tmp);
}
// Сравнивает годы издания через константные ссылки.
bool is_older(const Book& b1, const Book& b2) {
    return b1.year() < b2.year();
}
// Меняет названия у книг по двум действительным указателям.
void swap_titles_by_pointer(Book* b1, Book* b2) {
    std::string tmp = b1->title();
    b1->updateTitle(b2->title());
    b2->updateTitle(tmp);
}
// Проверяет доступность книги через указатель. Для nullptr возвращает false.
bool is_book_available(const Book* book) {
    if (book == nullptr) {
        return false;
    }
    return book->isAvailable();
}