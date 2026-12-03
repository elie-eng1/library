#include "Library.h"
#include "DateUtils.h"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace {
const char* BOOKS_FILE = "books.txt";
const char* PATRONS_FILE = "patrons.txt";
const char* TRANSACTIONS_FILE = "transactions.txt";
}

Library::Library() : nextTransactionID(1), loanPeriodDays(14), finePerDay(100) {
    loadData();
}

Book* Library::findBook(const std::string& isbn) {
    for (Book& book : books) if (book.getISBN() == isbn) return &book;
    return nullptr;
}
const Book* Library::findBook(const std::string& isbn) const {
    for (const Book& book : books) if (book.getISBN() == isbn) return &book;
    return nullptr;
}
Patron* Library::findPatron(const std::string& card) {
    for (Patron& patron : patrons) if (patron.getCardNumber() == card) return &patron;
    return nullptr;
}
const Patron* Library::findPatron(const std::string& card) const {
    for (const Patron& patron : patrons) if (patron.getCardNumber() == card) return &patron;
    return nullptr;
}

void Library::recordTransaction(const std::string& isbn, const std::string& card,
                                Activity activity, int amount) {
    const Book* book = findBook(isbn);
    const Patron* patron = findPatron(card);
    if (!book || !patron) return;
    transactions.emplace_back(nextTransactionID++, *book, *patron, activity, DateUtils::today(), amount);
}

bool Library::addBook(const Book& book) {
    if (book.getISBN().empty() || findBook(book.getISBN())) return false;
    books.push_back(book);
    return true;
}

bool Library::addPatron(const Patron& patron) {
    if (patron.getCardNumber().empty() || findPatron(patron.getCardNumber())) return false;
    patrons.push_back(patron);
    return true;
}

bool Library::removeBook(const std::string& isbn) {
    for (auto it = books.begin(); it != books.end(); ++it) {
        if (it->getISBN() == isbn) {
            if (it->getCheckedOut()) return false;
            books.erase(it);
            return true;
        }
    }
    return false;
}

bool Library::removePatron(const std::string& card) {
    Patron* patron = findPatron(card);
    if (!patron || patron->owesFees()) return false;
    for (const Book& book : books)
        if (book.getCheckedOut() && book.getBorrowedBy() == card) return false;
    for (auto it = patrons.begin(); it != patrons.end(); ++it) {
        if (it->getCardNumber() == card) {
            patrons.erase(it);
            return true;
        }
    }
    return false;
}

bool Library::checkOutBook(const std::string& isbn, const std::string& card) {
    Book* book = findBook(isbn);
    Patron* patron = findPatron(card);
    if (!book || !patron || patron->owesFees() || !book->isAvailable()) return false;
    std::string due = DateUtils::addDays(DateUtils::today(), loanPeriodDays);
    if (!book->checkOut(card, due)) return false;
    recordTransaction(isbn, card, Activity::CheckOut);
    return true;
}

bool Library::checkInBook(const std::string& isbn, const std::string& card) {
    Book* book = findBook(isbn);
    Patron* patron = findPatron(card);
    if (!book || !patron) return false;
    const std::string dueDate = book->getDueDate();
    if (!book->checkIn(card)) return false;

    recordTransaction(isbn, card, Activity::CheckIn);
    const int lateDays = DateUtils::daysBetween(dueDate, DateUtils::today());
    if (lateDays > 0) {
        const int fine = lateDays * finePerDay;
        patron->addFee(fine);
        recordTransaction(isbn, card, Activity::Fine, fine);
        std::cout << "Overdue by " << lateDays << " day(s). Fine added: "
                  << fine << " RWF.\n";
    }
    return true;
}

bool Library::payPatronFees(const std::string& card, int amount) {
    Patron* patron = findPatron(card);
    if (!patron || !patron->payFees(amount)) return false;
    recordTransaction("-", card, Activity::FeePayment, amount);
    return true;
}

bool Library::addPatronFee(const std::string& card, int amount) {
    Patron* patron = findPatron(card);
    if (!patron || amount <= 0) return false;
    patron->addFee(amount);
    return true;
}

void Library::searchBookByISBN(const std::string& isbn) const {
    const Book* book = findBook(isbn);
    if (book) std::cout << *book;
    else std::cout << "Book not found.\n";
}

void Library::searchBooksByTitle(const std::string& title) const {
    bool found = false;
    for (const Book& book : books) {
        if (book.getTitle().find(title) != std::string::npos) {
            std::cout << book << "-------------------------\n";
            found = true;
        }
    }
    if (!found) std::cout << "No matching books found.\n";
}

void Library::searchPatron(const std::string& card) const {
    const Patron* patron = findPatron(card);
    if (!patron) {
        std::cout << "Patron not found.\n";
        return;
    }
    std::cout << "Name: " << patron->getUsername()
              << " | Card: " << patron->getCardNumber()
              << " | Fees owed: " << patron->getOwedFees() << " RWF\n";
}

void Library::displayBooks() const {
    if (books.empty()) { std::cout << "No books registered.\n"; return; }
    for (const Book& book : books) { std::cout << book << "-------------------------\n"; }
}
void Library::displayAvailableBooks() const {
    bool found = false;
    for (const Book& book : books) if (book.isAvailable()) { std::cout << book << '\n'; found = true; }
    if (!found) std::cout << "No available books.\n";
}
void Library::displayBorrowedBooks() const {
    bool found = false;
    for (const Book& book : books) if (book.getCheckedOut()) { std::cout << book << '\n'; found = true; }
    if (!found) std::cout << "No borrowed books.\n";
}
void Library::displayPatrons() const {
    if (patrons.empty()) { std::cout << "No patrons registered.\n"; return; }
    for (const Patron& p : patrons)
        std::cout << p.getUsername() << " | Card: " << p.getCardNumber()
                  << " | Fees: " << p.getOwedFees() << " RWF\n";
}
void Library::displayTransactions() const {
    if (transactions.empty()) { std::cout << "No transactions recorded.\n"; return; }
    for (const Transaction& transaction : transactions) transaction.display();
}
void Library::displayDebtors() const {
    bool found = false;
    for (const Patron& p : patrons) if (p.owesFees()) {
        std::cout << p.getUsername() << " | " << p.getCardNumber()
                  << " | Owes " << p.getOwedFees() << " RWF\n";
        found = true;
    }
    if (!found) std::cout << "No patrons owe fees.\n";
}
void Library::displayOverdueBooks() const {
    bool found = false;
    const std::string current = DateUtils::today();
    for (const Book& book : books) {
        if (book.getCheckedOut() && DateUtils::daysBetween(book.getDueDate(), current) > 0) {
            int days = DateUtils::daysBetween(book.getDueDate(), current);
            std::cout << book.getTitle() << " | Borrower: " << book.getBorrowedBy()
                      << " | Due: " << book.getDueDate() << " | Days late: " << days
                      << " | Estimated fine: " << days * finePerDay << " RWF\n";
            found = true;
        }
    }
    if (!found) std::cout << "No overdue books.\n";
}

bool Library::saveData() const {
    std::ofstream bookFile(BOOKS_FILE), patronFile(PATRONS_FILE), transactionFile(TRANSACTIONS_FILE);
    if (!bookFile || !patronFile || !transactionFile) return false;

    for (const Book& b : books) {
        bookFile << std::quoted(b.getISBN()) << ' ' << std::quoted(b.getTitle()) << ' '
                 << std::quoted(b.getAuthor()) << ' ' << b.getCopyrightDate() << ' '
                 << static_cast<int>(b.getGenre()) << ' ' << b.getCheckedOut() << ' '
                 << std::quoted(b.getBorrowedBy()) << ' ' << std::quoted(b.getDueDate()) << '\n';
    }
    for (const Patron& p : patrons)
        patronFile << std::quoted(p.getUsername()) << ' ' << std::quoted(p.getCardNumber())
                   << ' ' << p.getOwedFees() << '\n';
    for (const Transaction& t : transactions) {
        const Book& b = t.getBook();
        const Patron& p = t.getPatron();
        transactionFile << t.getID() << ' '
            << std::quoted(b.getISBN()) << ' ' << std::quoted(b.getTitle()) << ' '
            << std::quoted(b.getAuthor()) << ' ' << b.getCopyrightDate() << ' '
            << static_cast<int>(b.getGenre()) << ' '
            << std::quoted(p.getUsername()) << ' ' << std::quoted(p.getCardNumber()) << ' '
            << p.getOwedFees() << ' ' << static_cast<int>(t.getActivity()) << ' '
            << std::quoted(t.getDate()) << ' ' << t.getAmount() << '\n';
    }
    return true;
}

bool Library::loadData() {
    books.clear(); patrons.clear(); transactions.clear();
    {
        std::ifstream file(BOOKS_FILE);
        std::string isbn, title, author, borrower, due;
        int year, genreValue; bool checked;
        while (file >> std::quoted(isbn) >> std::quoted(title) >> std::quoted(author)
                    >> year >> genreValue >> checked >> std::quoted(borrower) >> std::quoted(due)) {
            if (genreValue < 0 || genreValue > 3) continue;
            Book b(isbn, title, author, year, static_cast<Genre>(genreValue));
            b.restoreCheckout(checked, borrower, due);
            books.push_back(b);
        }
    }
    {
        std::ifstream file(PATRONS_FILE);
        std::string name, card; int fees;
        while (file >> std::quoted(name) >> std::quoted(card) >> fees)
            patrons.emplace_back(name, card, fees);
    }
    {
        std::ifstream file(TRANSACTIONS_FILE);
        int id, activity, amount, year, genreValue, fees;
        std::string isbn, title, author, patronName, card, date;
        while (file >> id >> std::quoted(isbn) >> std::quoted(title) >> std::quoted(author)
                    >> year >> genreValue >> std::quoted(patronName) >> std::quoted(card)
                    >> fees >> activity >> std::quoted(date) >> amount) {
            if (activity < 0 || activity > 3 || genreValue < 0 || genreValue > 3) continue;
            Book bookSnapshot(isbn, title, author, year, static_cast<Genre>(genreValue));
            Patron patronSnapshot(patronName, card, fees);
            transactions.emplace_back(id, bookSnapshot, patronSnapshot,
                                      static_cast<Activity>(activity), date, amount);
            if (id >= nextTransactionID) nextTransactionID = id + 1;
        }
    }
    return true;
}
