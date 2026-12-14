#include "book.h"

#include <ctime>
#include <stdexcept>
#include <utility>

// Поля инициализируются до входа в тело конструктора. std::move разрешает
// перемещение строк из локальных параметров; проверяем уже заполненные поля.
// При исключении готового Book не будет, а созданные строковые поля разрушатся.
Book::Book(std::string title, std::string author, int year)
    : title_(std::move(title))
    , author_(std::move(author))
    , year_(year)
    , is_available_(true)
{
    if (!isValidData(title_, author_, year_)) {
        throw std::invalid_argument("Invalid book data: title and author must be non-empty, "
                                    "year must be between 1450 and the current year.");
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
bool Book::isAvailable() const {
    return is_available_;
}

void Book::checkout() {
    is_available_ = false;
}
void Book::returnBook() {
    is_available_ = true;
}

// Число переводим в строку через to_string; ?: выбирает текст по флагу.
// Метод возвращает строку, а решение о выводе в cout остаётся у вызывающего кода.
std::string Book::getInfo() const {
    return "Title: " + title_
        + ", Author: " + author_
        + ", Year: " + std::to_string(year_)
        + ", Status: " + (is_available_ ? "Available" : "Checked Out");
}

// std::time получает момент времени, localtime переводит его в местную дату.
// tm_year хранит число лет с 1900, поэтому для календарного года прибавляем 1900.
// Проверка указателя нужна до обращения ->tm_year.
bool Book::isValidData(std::string title, std::string author, int year) {
    if (title.empty() || author.empty()) {
        return false;
    }
    const std::time_t now = std::time(nullptr);
    const std::tm* local_time = std::localtime(&now);
    if (local_time == nullptr) {
        throw std::runtime_error("Cannot determine the current year.");
    }
    const int current_year = local_time->tm_year + 1900;
    return year >= 1450 && year <= current_year;
}
