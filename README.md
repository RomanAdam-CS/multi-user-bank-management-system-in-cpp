# multi-user-bank-management-system-in-cpp
A console-based Multiple User Bank Account Management System in C++. Supports account creation, secure login, deposits, withdrawals, and balance checks. Built using OOP concepts: inheritance, polymorphism, and encapsulation.

## Features

- Create a new account with name, email, password, and initial balance
- Secure login using email and password
- View account details
- Deposit money
- Withdraw money (with balance check to prevent overdraft)
- Check current balance
- Supports multiple user accounts (up to 100)
- Menu-driven, easy-to-use console interface

---

## OOP Concepts Used

- **Inheritance** – `Account` class inherits from the base `Person` class
- **Polymorphism** – `displayDetails()` is overridden in `Account` to show extended info
- **Encapsulation** – Data members like `balance` and `password` are kept private/protected
- **Constructors & Destructors** – Used in `Person` class to demonstrate object lifecycle

---

## Project Structure

| Class | Role |
|---|---|
| `Person` | Base class — stores name, email, password |
| `Account` | Derived class — adds balance and account status |
| `BankManager` | Core logic — create account, login, deposit, withdraw |
| `BankSystem` | Menu-driven interface and user interaction |
| `main()` | Entry point |

---

## How to Compile and Run

Make sure you have a C++ compiler installed (like `g++`).

**Compile:**
```bash
g++ -o bank_system main.cpp
```

**Run (Linux/Mac):**
```bash
./bank_system
```

**Run (Windows):**
```bash
bank_system.exe
```

---

## How to Use

1. Run the program — the main menu will appear.
2. Choose **1** to create a new account.
3. Choose **2** to log in with your email and password.
4. After logging in, you can:
   - View account details
   - Deposit money
   - Withdraw money
   - Check balance
   - Logout
5. Choose **3** from the main menu to exit.

---

## Requirements

- C++ compiler supporting C++11 or later
- No external libraries needed (standard library only)

---

## Future Improvements

- Save data to a file so accounts persist after the program closes
- Add fund transfer between accounts
- Add transaction history
- Add admin panel to manage all accounts
- Improve password security with hashing

---

## License

This project is open source and free to use for learning purposes.
