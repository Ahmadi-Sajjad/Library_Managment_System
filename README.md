# Advanced Library Management System (LMS)

A comprehensive Library Management System (LMS) developed in **C++** with a modular and object-oriented approach. This project provides a powerful and user-friendly tool for the complete management of a modern library's resources, users, and processes. The project is designed with a Layered Architecture to ensure the highest level of scalability, maintainability, and testability.

---

## 🚀 Key Features

### 📚 Comprehensive Book & Resource Management
- **Object-Oriented Structure:** Using inheritance and polymorphism, different types of resources (textbooks, magazines, and reference books) are managed with unique attributes.
- **Full CRUD Operations:** Ability to add, edit, delete, and perform advanced searches for books by title, author, or category.
- **Sorting:** Allows sorting the book list based on various criteria.

### 👥 User and Permission Management
- **Two User Roles:** The system includes two primary roles:
  - **Regular Users:** With the ability to borrow, return, reserve books, and view their history.
  - **Librarians:** With full access to manage books, users, fines, and system reports.
- **Authentication:** A secure login and registration system for users.

### 🔄 Smart Circulation System (Borrowing & Returning)
- **Intelligent Rules:** Automatically checks the necessary conditions for borrowing a book (availability, user's borrowing limit, unpaid fines).
- **Fine Calculation:** Automatically calculates late fees based on the book type and the delay duration.
- **Notifications:** Informs users when a reserved book has been returned.

### ⏳ FIFO-Based Reservation System
- **Waiting Queue:** Users can reserve books that are currently borrowed and be placed in a waiting queue.
- **Reservation Management:** Allows users to cancel their reservations and automatically notifies the next person in the queue.
- **Configurable Rules:** The maximum queue capacity and user response time are adjustable.

### 📊 Reporting & Statistical Analysis
- The system can generate analytical reports to help better manage the library, including:
  - **Popular Books** based on the number of borrows.
  - **Active Users** and users with the most fines.
  - **System Performance Analysis** (such as average loan duration).

### ⚙️ Data & Configuration Management
- **CSV Support:** Capable of reading initial data from CSV files and saving the final system state back to them.
- **Configuration File (INI/TOML):** Core system parameters like the maximum number of borrowed items, fine rates, and file paths can be configured via an external file.

---

## ✨ Implemented Advanced Features

- **Logging System:** An advanced logging system using the Singleton pattern to record important system events (like user logins, errors, operations) at different levels (DEBUG, INFO, ERROR).
- **Advanced Exception Handling:** Utilizes a custom exception hierarchy to manage errors gracefully without crashing the application and providing user-friendly messages.
- **Graphical User Interface (GUI):** A modern UI built with the **Qt** framework, supporting both **Dark Mode** and **Light Mode**.

---

## 🛠️ Architecture & Technologies Used
- **Language:** C++ (utilizing modern features)
- **Design Principles:** Object-Oriented Programming (OOP), Layered Architecture, Dependency Injection, and Design Patterns like Singleton.
- **Libraries:** Standard Template Library (STL) for data structures, and the Qt framework for the graphical user interface.
- **Data Management:** CSV file support (with the ability to extend for a database like SQLite).