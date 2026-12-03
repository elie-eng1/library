#ifndef PATRON_H
#define PATRON_H

#include <string>

class Patron {
private:
    std::string username;
    std::string cardNumber;
    int owedFees;

public:
    Patron();
    Patron(const std::string& name, const std::string& card, int fees = 0);
    const std::string& getUsername() const;
    const std::string& getCardNumber() const;
    int getOwedFees() const;
    bool owesFees() const;
    void setFees(int fees);
    void addFee(int amount);
    bool payFees(int amount);
};
#endif
