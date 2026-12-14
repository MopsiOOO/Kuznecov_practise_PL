#ifndef BOOK_H
#define BOOK_H

#include <string>

// Поля закрыты: проверка конструктора задаёт допустимое состояние книги.
// Объявления в этом заголовке позволяют main.cpp работать с классом из book.cpp.
class Book {
public:
    Book(std::string title, std::string author, int year);

    // const после скобок запрещает менять обычные поля через этот метод.
    // Строковые геттеры возвращают копию: изменение результата не меняет книгу.
    std::string title() const;
    std::string author() const;
    int year() const;
    bool isAvailable() const;

    // Выдача и возврат меняют только флаг доступности; повторный вызов допустим.
    void checkout();
    void returnBook();

    std::string getInfo() const;

private:
    bool isValidData(std::string title, std::string author, int year);

    std::string title_;
    std::string author_;
    int year_;
    bool is_available_;
};

#endif
