LIBRARY MANAGEMENT SYSTEM (C++17)
================================

FILES
-----
main.cpp          Interactive menu and admin login
Book.h/.cpp      Book class, genres, operator overloads, borrower and due date
Patron.h/.cpp    Patron class and fee/payment functions
Transaction.h/.cpp Transaction history records (each transaction stores Book and Patron snapshots, as required by the assignment)
Library.h/.cpp   Library vectors, checkout/check-in, search, reports, persistence
DateUtils.h      Date calculations

COMPILE (g++)
-------------
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp Book.cpp Patron.cpp Transaction.cpp Library.cpp -o library

RUN
---
Windows PowerShell:
  .\library.exe

Linux/macOS:
  ./library

DEMO ADMIN LOGIN
----------------
Username: admin
Password: library123

Change these values in main.cpp before using the program beyond a classroom demo.
This is a simple demonstration login, not production-grade authentication.

DATA FILES
----------
The program saves books.txt, patrons.txt and transactions.txt in its current
working directory when option 0 is selected. Keep these files together with
the executable. Back them up before deleting or moving them.

DEFAULT RULES
-------------
- Loan period: 14 days.
- Overdue fine rate shown in reports: 100 RWF per overdue day.
- Checkout is blocked if a patron has outstanding fees.
- A book can only be returned by the patron recorded as its borrower.
- Books cannot be removed while checked out.
- Patrons cannot be removed while they owe fees or have a borrowed book.

NOTE ABOUT OVERDUE FINES
------------------------
Overdue fines are calculated when a late book is checked in and are added
once to the patron's balance. The overdue report displays the estimated amount
while a book is still out; it does not charge the patron until check-in.

The data files are plain text and are suitable for a learning project, not
for sensitive real-world library data. The admin password is also a demo only.
