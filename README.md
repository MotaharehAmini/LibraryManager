# 📚 Library Management System (C++)

## Overview
This project is a Library Management System implemented in C++ using Object-Oriented Programming (OOP) principles such as:

- Encapsulation  
- Inheritance  
- Polymorphism  
- Abstraction  
- Singleton Design Pattern  
- Smart pointers (`std::unique_ptr`)

The system manages different types of library items: **Book**, **Magazine**, and **DVD**.

---

## Class Structure

### 🔹 LibraryItem (Abstract Base Class)
Attributes:
- title (string)
- author (string)
- publicationYear (int)
- itemID (int, unique)

Pure virtual function:
```cpp
virtual void printDetails() const = 0;
```

### 🔹 Derived Classes
- **Book** → genre, numPages  
- **Magazine** → issueNumber, month  
- **DVD** → duration, director  

Each class overrides `printDetails()`.

---

## Library Features

- Add new item (Book, Magazine, DVD)
- Remove item by ID
- Display all items
- Search by title
- Exit program

The program reads:
1. Number of commands (n)
2. Then n command lines

---

## Example Command

```
add Book Golestan Saadi 1285 1 literature 100
remove 1
display
```

---

## Compilation

```bash
g++ -std=c++17 main.cpp -o library
./library
```

---
