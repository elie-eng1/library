#ifndef LIBRARY_H
#define LIBRARY_H

#include "Book.h"
#include "Patron.h"
#include "Transaction.h"
#include <string>
#include <vector>

class Library {
private:
    std::vector<Book> books;
    std::vector<Patron> patrons;
    std::vector<Transaction> transactions;
    int nextTransactionID;
    int loanPeriodDays;
    int finePerDay;

    Book* findBook(const std::string& isbn);
    const Book* findBook(const std::string& isbn) const;
    Patron* findPatron(const std::string& cardNumber);
    const Patron* findPatron(const std::string& cardNumber) const;
    void recordTransaction(const std::string& isbn, const std::string& card,
                           Activity activity, int amount = 0);

public:
    Library();
    bool addBook(const Book& book);
    bool addPatron(const Patron& patron);
    bool removeBook(const std::string& isbn);
    bool removePatron(const std::string& cardNumber);
    bool checkOutBook(const std::string& isbn, const std::string& cardNumber);
    bool checkInBook(const std::string& isbn, const std::string& cardNumber);
    bool payPatronFees(const std::string& cardNumber, int amount);
    bool addPatronFee(const std::string& cardNumber, int amount);

    void searchBookByISBN(const std::string& isbn) const;
    void searchBooksByTitle(const std::string& title) const;
    void searchPatron(const std::string& cardNumber) const;
    void displayBooks() const;
    void displayAvailableBooks() const;
    void displayBorrowedBooks() const;
    void displayPatrons() const;
    void displayTransactions() const;
    void displayDebtors() const;
    void displayOverdueBooks() const;

    bool saveData() const;
    bool loadData();
};
#endif
