# Bank & User Management System (Modular Architecture)

A robust and secure command-line interface (CLI) application built with **C++**. This project demonstrates advanced programming concepts, including modular software architecture, complex file handling, and a sophisticated permission system using Bitwise operators.

## 🚀 Key Features

### 1. User Management System
* **Secure Login:** Authentication system to protect bank data.
* **Role-Based Access Control (RBAC):** Advanced permissions managed via **Bitwise Operators**, allowing granular control over what each user can access.
* **Full CRUD:** Ability to List, Add, Delete, and Update system users.
* **Admin Protection:** Built-in safeguards to prevent accidental deletion of the main Admin account.

### 2. Bank Client Management
* **Client Database:** Comprehensive management of client records (Account Number, PIN, Name, Phone, Balance).
* **Transaction Engine:** Support for Deposits, Withdrawals, and Total Balances reporting.
* **Data Integrity:** Prevents duplicate account numbers and ensures valid data entry.

### 3. Technical Architecture
* **Modular Design:** The project is organized into independent libraries (`Users.h/cpp`, `BankSystem.h/cpp`), making it scalable and easy to maintain.
* **Persistence:** Data is stored and retrieved from flat files (`.txt`), acting as a lightweight database.
* **Memory Optimization:** Efficient use of C++ Vectors and passing objects by reference to minimize memory overhead.

## 🛠️ Technologies Used
* **Language:** C++
* **Paradigm:** Modular Programming
* **Data Structures:** Vectors, Structs, Enums
* **File I/O:** fstream library
* **Formatting:** iomanip for professional table rendering

## 📂 Project Structure
* `main.cpp`: The entry point of the application.
* `Users.h / Users.cpp`: Handles everything related to user authentication and permissions.
* `BankSystem.h / BankSystem.cpp`: Contains the core logic for client management and bank transactions.
* `Users.txt / Clients.txt`: The persistent storage files.

## 💡 What I Learned
Through this project, I significantly deepened my understanding of:
* **Circular Dependencies:** How to resolve complex header inclusions in C++.
* **Bitwise Logic:** Implementing a professional permission system using bit masking.
* **Software Design:** The importance of separating concerns (UI vs. Logic).
* **Data Persistence:** Managing real-time updates between RAM and physical storage.


## 👨‍💻 Author
**Mohammad Ataya**
* [LinkedIn](https://www.linkedin.com/in/mohammad-ataya-77a9ba258/)
