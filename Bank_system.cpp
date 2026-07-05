#include <iostream>
#include <string>
using namespace std;

const int MAX_ACCOUNTS = 100;

// ============================================================
// Base Class: Person
// Basic identity and login details shared by every user.
// ============================================================
class Person {
protected:
    string name;
    string email;
    string password;

public:
    // Constructor: runs automatically when a Person is created
    Person() {
        name = "";
        email = "";
        password = "";
        // cout << "[Person created]\n";
    }

    // Destructor: runs automatically when a Person is destroyed
    // ~Person() {
    //     cout << "[Person destroyed]\n";
    // }

    void setName(string n) { name = n; }
    void setEmail(string e) { email = e; }
    void setPassword(string p) { password = p; }

    string getName() { return name; }
    string getEmail() { return email; }

    bool checkPassword(string p) {
        return password == p;
    }

    // Virtual function: allows derived classes to override how
    // details are displayed (used here to show polymorphism).
    virtual void displayDetails() {
        cout << "Name : " << name << endl;
        cout << "Email: " << email << endl;
    }
};

// ============================================================
// Derived Class: Account (inherits from Person)
// Adds banking-specific data: balance and account status.
// ============================================================
class Account : public Person {
private:
    double balance;
    bool active;

public:
    Account() {
        balance = 0.0;
        active = false;
    }

    void openAccount(string n, string e, string p, double b) {
        setName(n);
        setEmail(e);
        setPassword(p);
        balance = b;
        active = true;
    }

    bool isActive() { return active; }
    double getBalance() { return balance; }

    void deposit(double amount) {
        balance += amount;
    }

    bool withdraw(double amount) {
        if (amount > balance) {
            return false;
        }
        balance -= amount;
        return true;
    }

    // Overrides Person::displayDetails() to also show balance.
    // This is an example of polymorphism: the same function
    // name behaves differently depending on the object type.
    void displayDetails() override {
        cout << "\n----- Account Details -----\n";
        Person::displayDetails();   // reuse the base class version
        cout << "Balance: " << balance << endl;
        cout << "----------------------------\n";
    }
};

// ============================================================
// BankManager
// Stores all accounts and handles the core account logic:
// creating accounts, logging in, deposits, withdrawals, etc.
// ============================================================
class BankManager {
private:
    Account accounts[MAX_ACCOUNTS];
    int accountCount;

public:
    BankManager() {
        accountCount = 0;
    }

    int findAccountByEmail(string email) {
        for (int i = 0; i < accountCount; i++) {
            if (accounts[i].isActive() && accounts[i].getEmail() == email) {
                return i;
            }
        }
        return -1;
    }

    bool createAccount(string name, string email, string password, double balance) {
        if (accountCount >= MAX_ACCOUNTS) {
            cout << "\nError: Maximum account limit reached.\n";
            return false;
        }

        if (findAccountByEmail(email) != -1) {
            cout << "\nError: An account with this email already exists.\n";
            return false;
        }

        if (balance < 0) {
            cout << "\nError: Initial balance cannot be negative.\n";
            return false;
        }

        accounts[accountCount].openAccount(name, email, password, balance);
        accountCount++;

        cout << "\nSuccess: Account created successfully!\n";
        return true;
    }

    int login(string email, string password) {
        int index = findAccountByEmail(email);

        if (index == -1) {
            cout << "\nError: No account found with this email.\n";
            return -1;
        }

        if (!accounts[index].checkPassword(password)) {
            cout << "\nError: Incorrect password.\n";
            return -1;
        }

        cout << "\nSuccess: Login successful! Welcome, " << accounts[index].getName() << "!\n";
        return index;
    }

    void viewDetails(int index) {
        accounts[index].displayDetails();
    }

    void deposit(int index, double amount) {
        if (amount <= 0) {
            cout << "\nError: Deposit amount must be positive.\n";
            return;
        }
        accounts[index].deposit(amount);
        cout << "\nSuccess: Amount deposited successfully!\n";
        cout << "New Balance: " << accounts[index].getBalance() << endl;
    }

    void withdraw(int index, double amount) {
        if (amount <= 0) {
            cout << "\nError: Withdrawal amount must be positive.\n";
            return;
        }
        if (accounts[index].withdraw(amount)) {
            cout << "\nSuccess: Amount withdrawn successfully!\n";
            cout << "New Balance: " << accounts[index].getBalance() << endl;
        } else {
            cout << "\nError: Insufficient balance.\n";
        }
    }

    void checkBalance(int index) {
        cout << "\nCurrent Balance: " << accounts[index].getBalance() << endl;
    }
};

// ============================================================
// BankSystem
// Handles the menu-driven interface: showing menus, reading
// input, and calling BankManager to perform the actual work.
// ============================================================
class BankSystem {
private:
    BankManager manager;

    void createAccountMenu() {
        string name, email, password;
        double balance;

        cout << "\n----- Create New Account -----\n";
        cout << "Enter Name: ";
        cin.ignore();
        getline(cin, name);

        cout << "Enter Email Address: ";
        getline(cin, email);

        cout << "Enter Password: ";
        getline(cin, password);

        cout << "Enter Initial Balance: ";
        cin >> balance;

        manager.createAccount(name, email, password, balance);
    }

    int loginMenu() {
        string email, password;

        cout << "\n----- Login -----\n";
        cout << "Enter Email Address: ";
        cin.ignore();
        getline(cin, email);

        cout << "Enter Password: ";
        getline(cin, password);

        return manager.login(email, password);
    }

    void depositMenu(int index) {
        double amount;
        cout << "\nEnter amount to deposit: ";
        cin >> amount;
        manager.deposit(index, amount);
    }

    void withdrawMenu(int index) {
        double amount;
        cout << "\nEnter amount to withdraw: ";
        cin >> amount;
        manager.withdraw(index, amount);
    }

    void accountMenu(int index) {
        int choice;
        bool loggedIn = true;

        while (loggedIn) {
            cout << "\n===== Account Menu =====\n";
            cout << "1. View Account Details\n";
            cout << "2. Deposit Money\n";
            cout << "3. Withdraw Money\n";
            cout << "4. Check Balance\n";
            cout << "5. Logout\n";
            cout << "Enter your choice: ";
            cin >> choice;

            switch (choice) {
                case 1:
                    manager.viewDetails(index);
                    break;
                case 2:
                    depositMenu(index);
                    break;
                case 3:
                    withdrawMenu(index);
                    break;
                case 4:
                    manager.checkBalance(index);
                    break;
                case 5:
                    cout << "\nLogging out...\n";
                    loggedIn = false;
                    break;
                default:
                    cout << "\nError: Invalid choice. Please try again.\n";
            }
        }
    }

public:
    void run() {
        int choice;
        bool running = true;

        while (running) {
            cout << "\n========================================\n";
            cout << "  MULTIPLE USER BANK ACCOUNT MANAGEMENT\n";
            cout << "========================================\n";
            cout << "1. Create New Account\n";
            cout << "2. Login\n";
            cout << "3. Exit\n";
            cout << "Enter your choice: ";
            cin >> choice;

            switch (choice) {
                case 1:
                    createAccountMenu();
                    break;
                case 2: {
                    int index = loginMenu();
                    if (index != -1) {
                        accountMenu(index);
                    }
                    break;
                }
                case 3:
                    cout << "\nThank you for using the Bank Account Management System. Goodbye!\n";
                    running = false;
                    break;
                default:
                    cout << "\nError: Invalid choice. Please try again.\n";
            }
        }
    }
};

// ============================================================
// main()
// ============================================================
int main() {
    BankSystem system;
    system.run();
    return 0;
}

