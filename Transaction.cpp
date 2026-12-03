#include "Transaction.h"
#include <iostream>

std::string activityToString(Activity activity) {
    switch (activity) {
        case Activity::CheckOut: return "Check out";
        case Activity::CheckIn: return "Check in";
        case Activity::FeePayment: return "Fee payment";
        case Activity::Fine: return "Overdue fine";
    }
    return "Unknown";
}

Transaction::Transaction() : transactionID(0), activity(Activity::CheckOut), amount(0) {}
Transaction::Transaction(int id, const Book& transactionBook, const Patron& transactionPatron,
                         Activity act, const std::string& transactionDate, int transactionAmount)
    : transactionID(id), book(transactionBook), patron(transactionPatron), activity(act),
      date(transactionDate), amount(transactionAmount) {}
int Transaction::getID() const { return transactionID; }
const Book& Transaction::getBook() const { return book; }
const Patron& Transaction::getPatron() const { return patron; }
Activity Transaction::getActivity() const { return activity; }
const std::string& Transaction::getDate() const { return date; }
int Transaction::getAmount() const { return amount; }

void Transaction::display() const {
    std::cout << "Transaction #" << transactionID
              << " | Book: " << book.getTitle() << " (" << book.getISBN() << ")"
              << " | Patron: " << patron.getUsername() << " (" << patron.getCardNumber() << ")"
              << " | Activity: " << activityToString(activity)
              << " | Date: " << date;
    if (amount > 0) std::cout << " | Amount: " << amount << " RWF";
    std::cout << '\n';
}
