#include "Patron.h"

Patron::Patron() : owedFees(0) {}
Patron::Patron(const std::string& name, const std::string& card, int fees)
    : username(name), cardNumber(card), owedFees(fees < 0 ? 0 : fees) {}
const std::string& Patron::getUsername() const { return username; }
const std::string& Patron::getCardNumber() const { return cardNumber; }
int Patron::getOwedFees() const { return owedFees; }
bool Patron::owesFees() const { return owedFees > 0; }
void Patron::setFees(int fees) { if (fees >= 0) owedFees = fees; }
void Patron::addFee(int amount) { if (amount > 0) owedFees += amount; }
bool Patron::payFees(int amount) {
    if (amount <= 0 || amount > owedFees) return false;
    owedFees -= amount;
    return true;
}
