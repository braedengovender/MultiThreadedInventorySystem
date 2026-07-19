# Multi-Threaded Inventory & Order Processing System

![C++](https://img.shields.io/badge/C%2B%2B-Language-00599C?logo=cplusplus&logoColor=white)
![STL](https://img.shields.io/badge/STL-Containers-FF6F00)
![Multi-Threading](https://img.shields.io/badge/Multi--Threading-std::thread-success)
![Code::Blocks](https://img.shields.io/badge/IDE-Code::Blocks-41AD48)

This project was developed as part of the **COMP315: Advanced Programming** module at the University of KwaZulu-Natal.

The application is a console-based inventory and order processing system that simulates a real world warehouse where multiple customer orders are processed concurrently. The project demonstrates modern C++ programming concepts including object oriented programming, thread synchronization, smart pointers, STL containers and file persistence.

The project was developed by **Code Crusaders**, a seven member development team, using C++ and the producer-consumer threading model.

---

## Features

### Inventory Management
- Add products
- Remove products
- Search for products
- Display all products
- Sort products by final price
- Sort products by quantity in stock
- Automatic product ID assignment
- Inventory saved to a text file

### Product Types
- Taxable Products
- Discounted Products
- Taxable & Discounted Products
- Polymorphic product hierarchy

### Order Processing
- Producer-consumer architecture
- 2 Producer threads
- 5 Worker threads
- Random order generation
- Concurrent order processing
- Successful and failed order tracking

### Thread Safety
- Mutex protected inventory
- Thread-safe order queue
- Condition variable synchronization
- Atomic stock updates
- Clean worker thread shutdown

### Modern C++ Features
- Smart pointers (`std::unique_ptr`)
- STL Containers
- Lambda expressions
- RAII
- Virtual functions
- Inheritance & Polymorphism

---

## Technologies

- C++
- Code::Blocks
- Standard Template Library (STL)
- `std::thread`
- `std::mutex`
- `std::condition_variable`
- GitHub

---

## Project Status

This project was completed in Semester 1 2026 as part of the University of KwaZulu-Natal's COMP315 Advanced Programming module. It achieved a final project mark of **90.80%**. The repository is being shared as part of our software development portfolio's.

---

## Installation

1. Clone this repository.

2. Open the project folder.

3. Open the `.cbp` project file using **Code::Blocks**.

4. Build and run the project.

> **Note:** This project was developed and tested using Code::Blocks. The repository includes the Code::Blocks project files (`.cbp`) required to build and run the application. Build output folders (`bin` and `obj`) are excluded from the repository because they are generated automatically during compilation.

---

## Authors (Code Crusaders)

- Bongekile Dlamini
- Sheolin Chetty
- Abiel Govender
- Braeden Govender
- Rashiven Govender
- Antoinette Naidoo
- Sriman Persadh
