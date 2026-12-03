#ifndef BOOK_H
#define BOOK_H

#include <iosfwd>
#include <string>

enum class Genre { Nonfiction, Periodical, Biography, Children };
std::string genreToString(Genre genre);
bool stringToGenre(const std::string& text, Genre& genre);

class Book {
private:
    std::string ISBN;
    std::string title;
    std::string author;
    int copyrightDate;
    bool checkedOut;
    Genre genre;
    std::string borrowedBy;
    std::string dueDate;

public:
    Book();
    Book(const std::string& isbn, const std::string& title,
         const std::string& author, int year, Genre genre);

    const std::string& getISBN() const;
    const std::string& getTitle() const;
    const std::string& getAuthor() const;
    int getCopyrightDate() const;
    bool getCheckedOut() const;
    Genre getGenre() const;
    const std::string& getBorrowedBy() const;
    const std::string& getDueDate() const;
    bool isAvailable() const;

    bool checkOut(const std::string& cardNumber, const std::string& due);
    bool checkIn(const std::string& cardNumber);
    void restoreCheckout(bool checked, const std::string& card, const std::string& due);

    bool operator==(const Book& other) const;
    bool operator!=(const Book& other) const;
    friend std::ostream& operator<<(std::ostream& out, const Book& book);
};
#endif
