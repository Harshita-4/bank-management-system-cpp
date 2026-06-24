# C++ Bank Management System

A simple, console-based banking application written in modern C++. I built this project to get hands-on experience with Object-Oriented Programming (OOP) design patterns and working with basic file-based data persistence. 

Instead of losing all data every time the program exits, it saves everything as a comma-separated format into a local text file and parses it back automatically on startup.

---

## Concepts Demonstrated

* Encapsulation: Class variables like balance and accNum are protected, meaning they can't be modified accidentally from outside the class logic. Changes only happen through verified methods like deposit() and withdraw().
* Inheritance and Polymorphism: Created a base Account class and extended it to a SavingsAccount class. Used virtual functions to override withdrawal logic, ensuring that savings accounts automatically enforce a strict minimum balance check at runtime.
* File I/O Streams: Used ifstream and ofstream to create a lightweight, flat-file database handler (records.txt).

---

## Key Features

* Persistent Storage: Accounts and updated balances are written to a flat-file database on disk, so user data survives program restarts.
* Account Type Logic: Restricts account initialization if the initial deposit falls below the minimum criteria (Rs. 1000).
* Defensive Input Coding: Uses guard clauses to catch bad input values (like negative numbers or non-existent account IDs) before they break the application state.

---

## Project Structure

* main.cpp - Contains the entire source code (Classes, Engine controller, and CLI loop).
* records.txt - Automatically generated flat-file acting as the storage database.

---

## How to Compile and Run

Make sure you have a C++ compiler (like g++) installed. Open your terminal inside the project directory and run:

```bash
# Compile the source code
g++ main.cpp -o bank_system

# Run the executable
./bank_system
