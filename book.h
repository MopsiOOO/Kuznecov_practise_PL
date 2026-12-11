#ifndef BOOK_H
#define BOOK_H

#include <string>
// Хранит сведения об издании и состояние выдачи книги.
class Book {
public:
    // Создаёт книгу со значениями полей по умолчанию.
    Book() = default;
    // Создаёт доступную книгу и проверяет её данные перед завершением конструктора.
    Book(std::string title, std::string author, int year, int pages = 100);

    // Геттер названия книги.
    std::string title() const;
    // Геттер имени автора.
    std::string author() const;
    // Геттер года издания.
    int year() const;
    // Геттер количества страниц.
    int pages() const;
    // Возвращает true, если книгу можно выдать.
    bool isAvailable() const;
    // Формирует текстовое описание книги.
    virtual std::string description() const;

    // Помечает книгу как выданную.
    void checkout();
    // Снова делает книгу доступной.
    void returnBook();

    // Сеттер названия. Проверяет, что новое название непустое, и затем сохраняет его.
    void updateTitle(std::string new_title);
    // Сеттер автора. Сохраняет новое имя после проверки, что оно непустое.
    void updateAuthor(std::string new_author);
    // Сеттер года. Принимает год от 1450 до 2025 включительно.
    void updateYear(int new_year);
    // Сеттер количества страниц. Принимает только положительное число.
    void updatePages(int new_pages);

private:
    // Валидатор. Проверяет непустые название и автора, год 1450–2025 и положительное число страниц.
    bool isValidData(const std::string& title, const std::string& author,
                     int year, int pages) const;

    std::string title_;
    std::string author_;
    int year_;
    int pages_;
    bool is_available_;
};

// Сравнивает книги по возрастанию года издания.
bool compareByYear(const Book& a, const Book& b);

// Меняет названия у копий книг, переданных по значению.
void swap_titles_by_balue(Book b1, Book b2);
// Меняет названия у исходных книг, переданных по ссылке.
void swap_titles_by_reference(Book& b1, Book& b2);
// Сравнивает годы издания через константные ссылки.
bool is_older(const Book& b1, const Book& b2);
// Меняет названия у книг по двум действительным указателям.
void swap_titles_by_pointer(Book* b1, Book* b2);
// Проверяет доступность книги через указатель. Для nullptr возвращает false.
bool is_book_available(const Book* book);

// Собирает данные книги и статус выдачи в одну строку.
std::string formatBookInfo(const Book& book);
// Считает классикой книги, изданные до 1975 года.
bool isClassic(const Book& book);
// Делит число страниц на темп чтения. При неположительном темпе выбрасывает исключение.
double readingTime(int pages, int pages_per_day);
// Сравнивает годы издания. Более ранний год означает более старую книгу.
bool isOlder(const Book& first, const Book& second);
#endif
