# Case Monitoring and Record Management System

A C++17 console-based application designed to manage missing-person and found-person records, monitor case information, and identify potential matches using a weighted similarity scoring system.

## About the Project

The Case Monitoring and Record Management System provides an organized approach to maintaining missing-person and found-person records. It allows users to add, view, search, update, and manage case information through a menu-driven interface.

The system uses object-oriented programming concepts and Standard Template Library (STL) containers to organize records and perform potential match identification.

## Features

- **Person Record Management:** Maintain missing-person and found-person details.
- **Case Management:** Create, view, search, and update case information.
- **Potential Match Identification:** Compare missing-person and found-person records using weighted similarity scoring.
- **Match Alerts:** Generate alerts for potential matches that meet the defined similarity threshold.
- **Case Status Tracking:** Maintain case statuses, including pending verification.
- **Record Persistence:** Store records using file handling.
- **Case Statistics:** View summarized case information.

## Matching Mechanism

The system uses a weighted similarity scoring approach to compare selected attributes of missing-person and found-person records.

| Attribute            |   Weight |
| -------------------- | -------: |
| Age                  |      20% |
| Gender               |      15% |
| Height               |      15% |
| Complexion           |      10% |
| Hair Colour          |      10% |
| Identification Marks |      20% |
| Clothing             |      10% |
| **Total**            | **100%** |

Potential match alerts are generated when the similarity score reaches **50% or above**. These alerts are marked as **Pending Verification** and require further verification.

## Technologies Used

- C++17
- Object-Oriented Programming
- Standard Template Library (STL)
- File Handling

## Concepts Implemented

- Classes and Objects
- Inheritance
- Polymorphism
- Encapsulation
- Abstraction
- Friend Functions
- Virtual Functions
- Vectors, Lists, Sets and Maps
- File Input/Output Operations

## Project Structure

```text
case-monitoring-record-management-system/
│
├── src/
│   └── main.cpp
│
├── data/
│   └── .gitkeep
│
├── screenshots/
│
├── docs/
│
├── README.md
├── .gitignore
└── LICENSE
```


## How to Run

### Prerequisites

- A C++ compiler supporting C++17.
- GCC or MinGW recommended.

### Compilation

```bash
g++ -std=c++17 src/main.cpp -o case_monitoring
```

### Execution

**Windows:**

```bash
case_monitoring.exe
```

**Linux/macOS:**

```bash
./case_monitoring
```

## Project Objective

The primary objective of this project is to demonstrate the practical implementation of C++ programming concepts in developing a structured record management application.

## Disclaimer

This project is an academic implementation. Similarity scores indicate potential matches only and do not establish a confirmed identity. All alerts require independent verification.

## Author

**Shamithasri K**

First Year – Computer Science and Business Systems (CSBS)

Sri Eshwar Engineering College

