# CLI Bank Management System (C)

A terminal-based Bank Management System written in C featuring user authentication, dynamic memory allocation, and binary file persistence. Built to practice core C programming concepts without external libraries.

## Features
- **User Authentication:** Signup and Login system stored in `users.dat` with duplicate email checks.
- **Password Validation:** Enforces strong passwords (minimum 8 characters, at least 1 digit, and 1 special character).
- **Bank Account Management:** Create multiple bank accounts linked to a logged-in user's email in `accounts.dat`.
- **Core Transactions:** Deposit funds, withdraw money with balance validation, and view real-time account balances.
- **Dynamic Memory Allocation:** Loads and resizes account records at runtime using `malloc`, `realloc`, and `free`.

## Concepts Used
- Structures (`struct`) & Pointers
- Dynamic Memory Allocation (`malloc`, `realloc`, `free`)
- Binary File I/O (`fopen`, `fread`, `fwrite`, `fclose`)
- String Manipulation & Character Validation (`string.h`, `ctype.h`)

## Project Structure
```text
cli-bank-management-c/
├── main.c          # Complete source code
├── .gitignore      # Excludes compiled binaries and local .dat files
└── README.md       # Project documentation
```

## How to Compile & Run

### Linux / macOS / Git Bash
```bash
gcc -Wall -Wextra main.c -o bank
./bank
```

### Windows (Command Prompt / PowerShell)
```cmd
gcc -Wall -Wextra main.c -o bank.exe
bank.exe
```

## Usage Flow
1. Launch the program and select **Signup** to create a profile (Name, Email, Strong Password).
2. Select **Login** using your registered email and password.
3. From the dashboard, open a bank account, deposit or withdraw funds, and check your balances.
