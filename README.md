# 🏦 Bank Management System (CLI)

A console-based banking application written in **C**, with user signup and login, one bank account per user, and file-based storage.

I built it to practise core C: structs, pointers, dynamic memory and file handling.

![Language](https://img.shields.io/badge/language-C-blue)
![Platform](https://img.shields.io/badge/platform-Windows-lightgrey)

## ✨ Features

- **Signup** with email and password validation and a duplicate email check
- **Login** with a limit of 3 password attempts
- **Automatic account creation** on first login
- **Dashboard**: view details, deposit, withdraw and log out
- **Persistent storage** in plain text files
- **Dynamic memory**: the account list grows with `realloc`

## 🚀 Getting Started

### Requirements

- Windows (the program uses `windows.h`)
- GCC, for example through [MinGW-w64](https://www.mingw-w64.org/)

### Build and run

```bash
gcc -Wall -Wextra main.c -o bank.exe
.\bank.exe
```

## 🖥️ Usage

```text
 ===== Bank Management Application =====

1. Login
2. Signup
3. Exit

Select an option:
```

**Password rules:** at least 8 characters, with 1 digit and 1 special character. Spaces and `|` are not allowed.

## 🗂️ Data Format

The program creates these files in the folder you run it from.

| File | Format |
|---|---|
| `users.txt` | `name\|email\|password` |
| `accounts.txt` | `acc_no\|name\|email\|balance` |

## 🧠 What I Practised

- Modelling data with `struct` and `typedef`
- Allocating, resizing and freeing heap memory
- Reading and writing files with `fgets`, `sscanf` and `fprintf`
- Validating user input

## ⚠️ Limitations

This is a learning project, **not for real banking use**.

- Passwords are stored in plain text, so never enter a real one
- Money is stored as `double`, which can cause rounding errors
- Windows only

## 🛣️ Roadmap

- [ ] Hash passwords
- [ ] Transfer money between accounts
- [ ] Transaction history
- [ ] Store money as integer paisa
- [ ] Cross-platform support