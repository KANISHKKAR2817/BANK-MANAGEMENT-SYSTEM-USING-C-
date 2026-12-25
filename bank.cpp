
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
#include <cmath>

using namespace std;

// ================= ACCOUNT CLASS =================

class Account {
public:
    int accountNumber;
    string name;
    string phone;
    string address;
    string pin;
    double balance;
};

// ================= TRANSACTION CLASS =================

class Transaction {
public:
    int accountNumber;
    string type;
    double amount;
    string description;
};

// ================= BANK CLASS =================

class Bank {
private:
    vector<Account> accounts;
    vector<Transaction> transactions;

    // Read valid integer input
    int readInt(string message) {
        string input;
        int value;

        while (true) {
            cout << message;
            getline(cin, input);

            stringstream ss(input);
            char extra;

            if (ss >> value && !(ss >> extra))
                return value;

            cout << "Invalid input!\n";
        }
    }

    // Read valid amount
    double readAmount(string message) {
        string input;

        while (true) {
            cout << message;
            getline(cin, input);

            try {
                size_t pos;
                double amount = stod(input, &pos);

                if (pos == input.length() &&
                    isfinite(amount) &&
                    amount > 0 &&
                    amount <= 1000000000000.0) {
                    return amount;
                }
            }
            catch (...) {
            }

            cout << "Enter a valid positive amount!\n";
        }
    }

    // Read customer details
    string readText(string message) {
        string value;

        while (true) {
            cout << message;
            getline(cin, value);

            if (value.find('|') == string::npos &&
                value.find_first_not_of(" \t") != string::npos) {
                return value;
            }

            cout << "Invalid information!\n";
        }
    }

    // Read PIN
    string readPin() {
        string pin;

        while (true) {
            cout << "Enter 4-digit PIN: ";
            getline(cin, pin);

            if (pin.length() == 4 &&
                all_of(pin.begin(), pin.end(),
                [](char c) {
                    return c >= '0' && c <= '9';
                })) {
                return pin;
            }

            cout << "PIN must contain 4 digits!\n";
        }
    }

    // Find account
    int findAccount(int number) {
        for (int i = 0; i < accounts.size(); i++) {
            if (accounts[i].accountNumber == number)
                return i;
        }

        return -1;
    }

    // Generate account number
    int generateAccountNumber() {
        int number = 100001;

        for (const auto& account : accounts) {
            if (account.accountNumber >= number)
                number = account.accountNumber + 1;
        }

        return number;
    }

    // Save account records
    bool saveAccounts() {
        ofstream file("accounts.txt");

        if (!file)
            return false;

        for (const auto& a : accounts) {
            file << a.accountNumber << "|"
                 << a.name << "|"
                 << a.phone << "|"
                 << a.address << "|"
                 << a.pin << "|"
                 << setprecision(15) << a.balance << "\n";
        }

        return file.good();
    }

    // Save transaction records
    bool saveTransactions() {
        ofstream file("transactions.txt");

        if (!file)
            return false;

        for (const auto& t : transactions) {
            file << t.accountNumber << "|"
                 << t.type << "|"
                 << setprecision(15) << t.amount << "|"
                 << t.description << "\n";
        }

        return file.good();
    }

    // Add transaction
    void addTransaction(int number, string type,
                        double amount, string description) {
        Transaction t;

        t.accountNumber = number;
        t.type = type;
        t.amount = amount;
        t.description = description;

        transactions.push_back(t);
        saveTransactions();
    }

    // Load existing accounts
    void loadData() {
        ifstream file("accounts.txt");
        string line;

        while (getline(file, line)) {
            stringstream ss(line);
            Account a;
            string number, balance;

            try {
                if (!getline(ss, number, '|') ||
                    !getline(ss, a.name, '|') ||
                    !getline(ss, a.phone, '|') ||
                    !getline(ss, a.address, '|') ||
                    !getline(ss, a.pin, '|') ||
                    !getline(ss, balance))
                    continue;

                size_t p1, p2;
                a.accountNumber = stoi(number, &p1);
                a.balance = stod(balance, &p2);

                if (p1 != number.length() ||
                    p2 != balance.length() ||
                    a.accountNumber <= 0 ||
                    !isfinite(a.balance) ||
                    a.balance < 0 ||
                    a.pin.length() != 4 ||
                    findAccount(a.accountNumber) != -1)
                    continue;

                accounts.push_back(a);
            }
            catch (...) {
                continue;
            }
        }

        file.close();

        ifstream transactionFile("transactions.txt");

        while (getline(transactionFile, line)) {
            stringstream ss(line);
            Transaction t;
            string number, amount;

            try {
                if (!getline(ss, number, '|') ||
                    !getline(ss, t.type, '|') ||
                    !getline(ss, amount, '|') ||
                    !getline(ss, t.description))
                    continue;

                size_t p1, p2;
                t.accountNumber = stoi(number, &p1);
                t.amount = stod(amount, &p2);

                if (p1 != number.length() ||
                    p2 != amount.length() ||
                    !isfinite(t.amount) ||
                    t.amount < 0)
                    continue;

                transactions.push_back(t);
            }
            catch (...) {
                continue;
            }
        }

        transactionFile.close();
    }

    // Display account information
    void displayDetails(const Account& a) {
        cout << "\n========== ACCOUNT DETAILS ==========\n";

        cout << "Account Number : " << a.accountNumber << "\n";
        cout << "Customer Name  : " << a.name << "\n";
        cout << "Phone Number   : " << a.phone << "\n";
        cout << "Address        : " << a.address << "\n";

        cout << "Balance        : Rs. "
             << fixed << setprecision(2)
             << a.balance << "\n";

        cout << "=====================================\n";
    }

    // Create new account
    void createAccount() {
        Account a;

        cout << "\n========== CREATE ACCOUNT ==========\n";

        a.accountNumber = generateAccountNumber();

        cout << "Account Number: "
             << a.accountNumber << "\n";

        a.name = readText("Customer Name: ");
        a.phone = readText("Phone Number: ");
        a.address = readText("Address: ");
        a.pin = readPin();

        cout << "Initial Deposit: Rs. ";
        a.balance = readAmount("");

        accounts.push_back(a);

        if (!saveAccounts()) {
            accounts.pop_back();
            cout << "Unable to save account!\n";
            return;
        }

        addTransaction(a.accountNumber,
                       "Opening Deposit",
                       a.balance,
                       "New account created");

        cout << "\nAccount created successfully!\n";
        cout << "Your Account Number: "
             << a.accountNumber << "\n";
    }

    // Login
    int login() {
        cout << "\n========== CUSTOMER LOGIN ==========\n";

        int number = readInt("Account Number: ");

        string pin;
        cout << "Enter PIN: ";
        getline(cin, pin);

        int index = findAccount(number);

        if (index != -1 && accounts[index].pin == pin) {
            cout << "\nLogin Successful!\n";
            cout << "Welcome, "
                 << accounts[index].name << "!\n";

            return index;
        }

        cout << "\nInvalid Account Number or PIN!\n";
        return -1;
    }

    // Check balance
    void checkBalance(int index) {
        cout << "\nAvailable Balance: Rs. "
             << fixed << setprecision(2)
             << accounts[index].balance << "\n";
    }

    // Deposit
    void deposit(int index) {
        double amount = readAmount("\nDeposit Amount: Rs.");

        if (accounts[index].balance + amount >
            1000000000000.0) {
            cout << "Balance limit exceeded!\n";
            return;
        }

        accounts[index].balance += amount;

        if (!saveAccounts()) {
            accounts[index].balance -= amount;
            cout << "Transaction failed to save!\n";
            return;
        }

        addTransaction(accounts[index].accountNumber,
                       "Deposit", amount, "Money deposited");

        cout << "\nDeposit Successful!\n";
        checkBalance(index);
    }

    // Withdraw
    void withdraw(int index) {
        double amount = readAmount("\nWithdrawal Amount: Rs.");

        if (amount > accounts[index].balance) {
            cout << "\nInsufficient Balance!\n";
            return;
        }

        accounts[index].balance -= amount;

        if (!saveAccounts()) {
            accounts[index].balance += amount;
            cout << "Transaction failed to save!\n";
            return;
        }

        addTransaction(accounts[index].accountNumber,
                       "Withdrawal", amount, "Money withdrawn");

        cout << "\nWithdrawal Successful!\n";
        checkBalance(index);
    }

    // Transfer
    void transfer(int index) {
        int receiver = readInt("\nReceiver Account Number: ");

        int receiverIndex = findAccount(receiver);

        if (receiverIndex == -1) {
            cout << "Receiver account not found!\n";
            return;
        }

        if (receiverIndex == index) {
            cout << "Cannot transfer to the same account!\n";
            return;
        }

        double amount = readAmount("Transfer Amount: Rs.");

        if (amount > accounts[index].balance) {
            cout << "Insufficient Balance!\n";
            return;
        }

        if (accounts[receiverIndex].balance + amount >
            1000000000000.0) {
            cout << "Receiver balance limit exceeded!\n";
            return;
        }

        accounts[index].balance -= amount;
        accounts[receiverIndex].balance += amount;

        if (!saveAccounts()) {
            accounts[index].balance += amount;
            accounts[receiverIndex].balance -= amount;
            cout << "Transfer could not be saved!\n";
            return;
        }

        addTransaction(accounts[index].accountNumber,
                       "Transfer", amount,
                       "Sent to account " + to_string(receiver));

        addTransaction(receiver,
                       "Received", amount,
                       "Received from account " +
                       to_string(accounts[index].accountNumber));

        cout << "\nTransfer Successful!\n";
        checkBalance(index);
    }

    // Mini statement
    void miniStatement(int index) {
        int number = accounts[index].accountNumber;
        int count = 0;

        cout << "\n========== MINI STATEMENT ==========\n";

        for (int i = (int)transactions.size() - 1;
             i >= 0 && count < 10; i--) {

            if (transactions[i].accountNumber == number) {
                cout << "\nType: " << transactions[i].type;

                cout << "\nAmount: Rs. "
                     << fixed << setprecision(2)
                     << transactions[i].amount;

                cout << "\nDescription: "
                     << transactions[i].description << "\n";

                count++;
            }
        }

        if (count == 0)
            cout << "No transactions found.\n";

        checkBalance(index);

        cout << "====================================\n";
    }

    // Change PIN
    void changePin(int index) {
        string oldPin;

        cout << "\nEnter Current PIN: ";
        getline(cin, oldPin);

        if (oldPin != accounts[index].pin) {
            cout << "Incorrect PIN!\n";
            return;
        }

        string newPin = readPin();

        string previousPin = accounts[index].pin;
        accounts[index].pin = newPin;

        if (!saveAccounts()) {
            accounts[index].pin = previousPin;
            cout << "Unable to save new PIN!\n";
            return;
        }

        cout << "\nPIN Changed Successfully!\n";
    }

    // Close account
    bool closeAccount(int index) {
        if (accounts[index].balance != 0) {
            cout << "\nAccount balance must be zero to close account.\n";
            return false;
        }

        string pin;

        cout << "Confirm PIN: ";
        getline(cin, pin);

        if (pin != accounts[index].pin) {
            cout << "Incorrect PIN!\n";
            return false;
        }

        int number = accounts[index].accountNumber;

        Account deleted = accounts[index];

        accounts.erase(accounts.begin() + index);

        if (!saveAccounts()) {
            accounts.insert(accounts.begin() + index, deleted);
            cout << "Unable to close account!\n";
            return false;
        }

        cout << "\nAccount " << number
             << " closed successfully!\n";

        return true;
    }

    // Customer dashboard
    void customerMenu(int index) {
        while (true) {
            cout << "\n====================================\n";
            cout << "          CUSTOMER DASHBOARD\n";
            cout << "====================================\n";

            cout << "1. Check Balance\n";
            cout << "2. Deposit Money\n";
            cout << "3. Withdraw Money\n";
            cout << "4. Transfer Money\n";
            cout << "5. Mini Statement\n";
            cout << "6. Account Details\n";
            cout << "7. Change PIN\n";
            cout << "8. Close Account\n";
            cout << "9. Logout\n";

            cout << "====================================\n";

            int choice = readInt("Enter Choice: ");

            switch (choice) {
                case 1:
                    checkBalance(index);
                    break;

                case 2:
                    deposit(index);
                    break;

                case 3:
                    withdraw(index);
                    break;

                case 4:
                    transfer(index);
                    break;

                case 5:
                    miniStatement(index);
                    break;

                case 6:
                    displayDetails(accounts[index]);
                    break;

                case 7:
                    changePin(index);
                    break;

                case 8:
                    if (closeAccount(index))
                        return;
                    break;

                case 9:
                    cout << "Logged Out Successfully!\n";
                    return;

                default:
                    cout << "Invalid Choice!\n";
            }
        }
    }

public:
    // Constructor
    Bank() {
        loadData();
    }

    // Main application
    void start() {
        while (true) {
            cout << "\n====================================\n";
            cout << "         ABC BANK MANAGEMENT\n";
            cout << "====================================\n";

            cout << "1. Create New Account\n";
            cout << "2. Login to Account\n";
            cout << "3. Exit\n";

            cout << "====================================\n";

            int choice = readInt("Enter Choice: ");

            switch (choice) {
                case 1:
                    createAccount();
                    break;

                case 2: {
                    int index = login();

                    if (index != -1)
                        customerMenu(index);

                    break;
                }

                case 3:
                    cout << "\nThank You for Using ABC Bank!\n";
                    return;

                default:
                    cout << "Invalid Choice!\n";
            }
        }
    }
};

// ================= MAIN FUNCTION =================

int main() {
    Bank bank;

    bank.start();

    return 0;
}
