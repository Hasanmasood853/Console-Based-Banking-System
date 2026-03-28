# Banking Management System

A professional, console-based banking management system built in C++. This project demonstrates Object-Oriented Programming (OOP) principles, multi-file architecture, and standard file I/O operations.

## 🚀 Features

### Admin Panel
* Secure login with predefined credentials.
* Add, remove, and manage bank employees.
* View total active employees and customers.
* Generate and export comprehensive bank statistics to a text file.

### Employee Panel
* Secure login using employee ID and password.
* Register new customers and assign initial account balances.
* Close customer accounts and remove them from the system.
* View a formatted directory of all active customers.

### Customer Panel
* Secure login via customer ID and password.
* View real-time account details and balance.
* Deposit and withdraw cash with built-in balance validation.
* Update account passwords securely.
* Generate and export a personal account receipt to a text file.

## 🛠️ Technologies & Concepts Used
* **Language:** C++
* **Architecture:** Multi-file structure (.h and .cpp)
* **OOP Concepts:** Classes, Encapsulation, Dynamic Memory Allocation, Friend Functions, Operator Overloading.
* **Other:** File I/O (`<fstream>`), ANSI Escape Codes for console styling.

## 📁 Project Structure
* `main.cpp`: Application entry point and main menu loop.
* `Admin.h` / `Admin.cpp`: Administrator logic and data management.
* `Employee.h` / `Employee.cpp`: Employee operations and customer handling.
* `Customer.h` / `Customer.cpp`: Customer actions and transaction processing.
* `Account.h` / `Account.cpp`: Core financial account structure.

## 💻 How to Run

**Using Visual Studio:**
1. Open the project solution.
2. Press `Ctrl + Shift + B` to build the project.
3. Press `Ctrl + F5` to run the application.

**Default Admin Credentials:**
* **ID:** `1`
* **Password:** `admin1234`
