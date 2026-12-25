# Bank Management System (C++)

A console-based Bank Management System written in C++ (`ABC BANK MANAGEMENT`) with persistent file storage for customer accounts and transaction history.

## Features

- **Account Creation** — Automatically generates unique sequential account numbers starting from `100001` with customer details, a 4-digit PIN, and an opening deposit.
- **Customer Login** — Authenticates users by account number and 4-digit PIN.
- **Balance Inquiry** — Displays the available balance formatted in `Rs.` to two decimal places.
- **Deposit & Withdrawal** — Updates account balance with validation against invalid amounts, insufficient funds, and maximum balance limits.
- **Money Transfer** — Transfers funds between valid accounts (blocking self-transfers and insufficient balances) and logs both sender and receiver transactions.
- **Mini Statement** — Shows up to the 10 most recent transactions for the logged-in account.
- **Account Details** — Displays account number, customer name, phone number, address, and balance.
- **Change PIN** — Updates the account's 4-digit PIN after verifying the current PIN.
- **Close Account** — Deletes the account after confirming the PIN (requires a zero balance).
- **Persistent Storage & Rollback** — Saves data to local text files and rolls back in-memory changes if writing fails.

## Build & Run

Requires a C++ compiler supporting C++11 or later (e.g., `g++` or `clang++`).

```bash
g++ -std=c++11 bank.cpp -o bank
./bank
```

## Menus

### Main Menu
1. Create New Account
2. Login to Account
3. Exit

### Customer Dashboard
1. Check Balance
2. Deposit Money
3. Withdraw Money
4. Transfer Money
5. Mini Statement
6. Account Details
7. Change PIN
8. Close Account
9. Logout

## Data Storage

The application automatically reads from and writes to two pipe-delimited (`|`) files in the working directory:

- **`accounts.txt`**
  ```
  accountNumber|name|phone|address|pin|balance
  ```
- **`transactions.txt`**
  ```
  accountNumber|type|amount|description
  ```

Both files and the compiled `bank` binary are excluded from version control via `.gitignore`.

## Validation Rules

- **PIN**: Must be exactly 4 numeric digits (`0`–`9`).
- **Amounts**: Must be positive finite numbers up to `1,000,000,000,000` (1 trillion).
- **Text fields** (name, phone, address): Cannot be blank/whitespace-only and cannot contain `|`.
- **Account closure**: Balance must be `0` and the current PIN must be confirmed.

## Project Structure

```
.
├── bank.cpp      # Application source code (Account, Transaction, Bank classes)
├── .gitignore    # Excludes compiled binary, runtime data files, and .DS_Store
└── README.md     # Project documentation
```

## Note

PINs and account details are stored in plain text inside `accounts.txt`. This project is intended for learning and demonstration purposes rather than real financial data.
