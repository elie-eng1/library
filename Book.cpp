#include "Book.h"
#include <ostream>

std::string genreToString(Genre genre) {
    switch (genre) {
        case Genre::Nonfiction: return "Nonfiction";
        case Genre::Periodical: return "Periodical";
        case Genre::Biography: return "Biography";
        case Genre::Children: return "Children";
    }
    return "Unknown";
}

bool stringToGenre(const std::string& text, Genre& genre) {
    if (text == "Nonfiction") genre = Genre::Nonfiction;
    else if (text == "Periodical") genre = Genre::Periodical;
    else if (text == "Biography") genre = Genre::Biography;
    else if (text == "Children") genre = Genre::Children;
    else return false;
    return true;
}

Book::Book() : copyrightDate(0), checkedOut(false), genre(Genre::Nonfiction) {}

Book::Book(const std::string& isbn, const std::string& bookTitle,
           const std::string& bookAuthor, int year, Genre bookGenre)
    : ISBN(isbn), title(bookTitle), author(bookAuthor),
      copyrightDate(year), checkedOut(false), genre(bookGenre) {}

const std::string& Book::getISBN() const { return ISBN; }
const std::string& Book::getTitle() const { return title; }
const std::string& Book::getAuthor() const { return author; }
int Book::getCopyrightDate() const { return copyrightDate; }
bool Book::getCheckedOut() const { return checkedOut; }
Genre Book::getGenre() const { return genre; }
const std::string& Book::getBorrowedBy() const { return borrowedBy; }
const std::string& Book::getDueDate() const { return dueDate; }
bool Book::isAvailable() const { return !checkedOut; }

bool Book::checkOut(const std::string& cardNumber, const std::string& due) {
    if (checkedOut) return false;
    checkedOut = true;
    borrowedBy = cardNumber;
    dueDate = due;
    return true;
}

bool Book::checkIn(const std::string& cardNumber) {
    if (!checkedOut || borrowedBy != cardNumber) return false;
    checkedOut = false;
    borrowedBy.clear();
    dueDate.clear();
    return true;
}

void Book::restoreCheckout(bool checked, const std::string& card, const std::string& due) {
    checkedOut = checked;
    borrowedBy = card;
    dueDate = due;
}

bool Book::operator==(const Book& other) const { return ISBN == other.ISBN; }
bool Book::operator!=(const Book& other) const { return !(*this == other); }

std::ostream& operator<<(std::ostream& out, const Book& book) {
    out << "Title: " << book.title << '\n'
        << "Author: " << book.author << '\n'
        << "ISBN: " << book.ISBN << '\n'
        << "Copyright year: " << book.copyrightDate << '\n'
        << "Genre: " << genreToString(book.genre) << '\n'
        << "Status: " << (book.checkedOut ? "Checked out" : "Available") << '\n';
    if (book.checkedOut)
        out << "Borrower card: " << book.borrowedBy << "\nDue date: " << book.dueDate << '\n';
    return out;
}
