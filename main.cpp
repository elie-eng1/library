#include "Library.h"
#include <iostream>
#include <limits>
#include <string>

namespace {
// Demonstration credentials only. Change these before using the program seriously.
const std::string ADMIN_USERNAME = "twambazimana";
const std::string ADMIN_PASSWORD = "elie123";

std::string readText(const std::string& prompt) {
    std::string value;
    std::cout << prompt;
    std::getline(std::cin, value);
    return value;
}

int readInt(const std::string& prompt) {
    while (true) {
        std::string input = readText(prompt);
        try {
            std::size_t used = 0;
            int value = std::stoi(input, &used);
            if (used == input.size()) return value;
        } catch (...) {}
        std::cout << "Please enter a valid whole number.\n";
    }
}

bool adminLogin() {
    std::cout << "===== LIBRARY ADMIN LOGIN =====\n";
    for (int attempt = 1; attempt <= 3; ++attempt) {
        std::string username = readText("Username: ");
        std::string password = readText("Password: ");
        if (username == ADMIN_USERNAME && password == ADMIN_PASSWORD) return true;
        std::cout << "Incorrect login. Attempts remaining: " << 3 - attempt << '\n';
    }
    return false;
}

Genre readGenre() {
    while (true) {
        std::cout << "Genre: 1.Nonfiction  2.Periodical  3.Biography  4.Children\n";
        int choice = readInt("Choose genre: ");
        switch (choice) {
            case 1: return Genre::Nonfiction;
            case 2: return Genre::Periodical;
            case 3: return Genre::Biography;
            case 4: return Genre::Children;
            default: std::cout << "Invalid genre. Try again.\n";
        }
    }
}

void printMenu() {
    std::cout << "\n========== LIBRARY MANAGEMENT SYSTEM ==========\n"
              << "1. Add book\n2. Register patron\n3. Display all books\n"
              << "4. Search book by ISBN\n5. Search books by title\n"
              << "6. Search patron\n7. Check out book\n8. Check in book\n"
              << "9. Pay patron fees\n10. Add fee to patron account\n"
              << "11. Remove book\n12. Remove patron\n13. Display available books\n"
              << "14. Display borrowed books\n15. Display all patrons\n"
              << "16. Display transaction history\n17. Display patrons owing fees\n"
              << "18. Display overdue books\n0. Save and exit\n"
              << "================================================\n";
}
}

int main() {
    if (!adminLogin()) {
        std::cout << "Access denied.\n";
        return 0;
    }

    Library library;
    std::cout << "Login successful. Library data loaded (if saved files exist).\n";

    bool running = true;
    while (running) {
        printMenu();
        int choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1: {
                std::string isbn = readText("ISBN: ");
                std::string title = readText("Title: ");
                std::string author = readText("Author: ");
                int year = readInt("Copyright year: ");
                if (isbn.empty() || title.empty() || author.empty() || year < 0 || year > 2100) {
                    std::cout << "Invalid book details.\n"; break;
                }
                if (library.addBook(Book(isbn, title, author, year, readGenre())))
                    std::cout << "Book added.\n";
                else std::cout << "Could not add book. ISBN may already exist.\n";
                break;
            }
            case 2: {
                std::string name = readText("Patron name: ");
                std::string card = readText("Card number: ");
                if (name.empty() || card.empty()) { std::cout << "Name and card are required.\n"; break; }
                if (library.addPatron(Patron(name, card))) std::cout << "Patron registered.\n";
                else std::cout << "Could not register patron. Card may already exist.\n";
                break;
            }
            case 3: library.displayBooks(); break;
            case 4: library.searchBookByISBN(readText("Enter ISBN: ")); break;
            case 5: library.searchBooksByTitle(readText("Enter title or part of title: ")); break;
            case 6: library.searchPatron(readText("Enter patron card number: ")); break;
            case 7: {
                std::string isbn = readText("Book ISBN: ");
                std::string card = readText("Patron card number: ");
                if (library.checkOutBook(isbn, card)) std::cout << "Checkout successful. Due in 14 days.\n";
                else std::cout << "Checkout failed. Check book, patron, availability, and unpaid fees.\n";
                break;
            }
            case 8: {
                std::string isbn = readText("Book ISBN: ");
                std::string card = readText("Patron card number: ");
                if (library.checkInBook(isbn, card)) std::cout << "Check-in successful.\n";
                else std::cout << "Check-in failed. Verify the book and original borrower.\n";
                break;
            }
            case 9: {
                std::string card = readText("Patron card number: ");
                int amount = readInt("Payment amount (RWF): ");
                if (library.payPatronFees(card, amount)) std::cout << "Payment recorded.\n";
                else std::cout << "Payment failed. Check card number, amount, and balance.\n";
                break;
            }
            case 10: {
                std::string card = readText("Patron card number: ");
                int amount = readInt("Fee amount (RWF): ");
                if (library.addPatronFee(card, amount)) std::cout << "Fee added.\n";
                else std::cout << "Could not add fee. Check card number and amount.\n";
                break;
            }
            case 11: {
                if (library.removeBook(readText("ISBN to remove: "))) std::cout << "Book removed.\n";
                else std::cout << "Could not remove book. It may not exist or may be borrowed.\n";
                break;
            }
            case 12: {
                if (library.removePatron(readText("Patron card to remove: "))) std::cout << "Patron removed.\n";
                else std::cout << "Could not remove patron. They may owe fees or have a borrowed book.\n";
                break;
            }
            case 13: library.displayAvailableBooks(); break;
            case 14: library.displayBorrowedBooks(); break;
            case 15: library.displayPatrons(); break;
            case 16: library.displayTransactions(); break;
            case 17: library.displayDebtors(); break;
            case 18: library.displayOverdueBooks(); break;
            case 0:
                if (library.saveData()) std::cout << "Data saved. Goodbye!\n";
                else std::cout << "Warning: could not save all data.\n";
                running = false;
                break;
            default: std::cout << "Invalid menu option.\n";
        }
    }
    return 0;
}
