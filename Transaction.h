#ifndef TRANSACTION_H
#define TRANSACTION_H

#include "Book.h"
#include "Patron.h"
#include <string>

enum class Activity { CheckOut, CheckIn, FeePayment, Fine };
std::string activityToString(Activity activity);

class Transaction {
private:
    int transactionID;
    Book book;
    Patron patron;
    Activity activity;
    std::string date;
    int amount;

public:
    Transaction();
    Transaction(int id, const Book& book, const Patron& patron,
                Activity activity, const std::string& date, int amount = 0);
    int getID() const;
    const Book& getBook() const;
    const Patron& getPatron() const;
    Activity getActivity() const;
    const std::string& getDate() const;
    int getAmount() const;
    void display() const;
};
#endif
