#ifndef BOOK_H
#define BOOK_H

#include <string>
// Поля закрыты: проверка конструктора и сеттеров задаёт допустимое состояние книги.
// Объявления в этом заголовке позволяют main.cpp работать с классом из book.cpp.
class Book {
public:
    // Конструктор без аргументов нужен для операций контейнеров, создающих
    // элементы по умолчанию. Он не вызывает isValidData; числовые поля
    // при обычном Book b; не инициализируются. Для рабочих книг задаём данные.
    Book() = default;
    Book(std::string title, std::string author, int year, int pages = 100);

    // const после скобок запрещает менять обычные поля через этот метод.
    // Строковые геттеры возвращают копию: изменение результата не меняет книгу.
    std::string title() const;
    std::string author() const;
    int year() const;
    int pages() const;
    bool isAvailable() const;
    virtual std::string description() const;

    // Выдача и возврат меняют только флаг доступности; повторный вызов допустим.
    void checkout();
    void returnBook();

    // Сеттеры сначала проверяют новое состояние и только затем присваивают поле.
    // При std::invalid_argument прежние данные книги сохраняются.
    void updateTitle(std::string new_title);
    void updateAuthor(std::string new_author);
    void updateYear(int new_year);
    void updatePages(int new_pages);

private:
    bool isValidData(const std::string& title, const std::string& author,
                     int year, int pages) const;

    std::string title_;
    std::string author_;
    int year_;
    int pages_;
    bool is_available_;
};

bool compareByYear(const Book& a, const Book& b);

// balue — существующее имя функции в заданной реализации.
// Book создаёт копии аргументов; Book& обращается к исходным объектам.
void swap_titles_by_balue(Book b1, Book b2);
void swap_titles_by_reference(Book& b1, Book& b2);
bool is_older(const Book& b1, const Book& b2);
// Требуются два действительных Book*: проверки nullptr в обмене нет.
// Указатели заимствованы; функция не создаёт книги и не освобождает память.
void swap_titles_by_pointer(Book* b1, Book* b2);
bool is_book_available(const Book* book);

std::string formatBookInfo(const Book& book);
bool isClassic(const Book& book);
double readingTime(int pages, int pages_per_day);
bool isOlder(const Book& first, const Book& second);
#endif
