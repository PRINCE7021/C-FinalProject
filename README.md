# Electricity Billing System (C++)

[![C++](https://img.shields.io/badge/C++-17-00599C?style=flat-square&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![CLI](https://img.shields.io/badge/Interface-CLI-2ea44f?style=flat-square)](#)

A menu-driven **Electricity Billing System** written in C++ that calculates consumer electricity charges across progressive tariff slabs, validates all CLI inputs safely, and outputs formatted billing summaries in INR (`Rs`).

- **Repository:** [https://github.com/PRINCE7021/C-FinalProject](https://github.com/PRINCE7021/C-FinalProject)

---

## Features

- **Progressive Tiered Tariff Calculation** (`calculateElectricityBill`)
  - Computes bills accurately across four consumption slabs using `double` arithmetic to prevent 32-bit integer overflow or scientific-notation output on large unit counts.
- **Strict Input Validation & EOF Safety** (`readValidatedInteger`)
  - Reads full input lines via `std::getline` and validates integers with `std::stoll`, preventing infinite loops on non-numeric input (`abc`, `12abc`), rejecting negative units or non-positive consumer numbers, catching numeric overflow, and exiting cleanly on `EOF`.
- **Formatted Billing Receipt**
  - Displays Consumer Number, Units Consumed, and Total Bill Amount formatted to two decimal places (`Rs X.XX`).

---

## Tariff Slab Structure

| Consumption Slab | Rate per Unit | Marginal Calculation |
| :--- | :---: | :--- |
| `0 – 100` units | `Rs 5.00` | `units × 5` |
| `101 – 200` units | `Rs 7.00` | `(100 × 5) + ((units - 100) × 7)` |
| `201 – 300` units | `Rs 10.00` | `(100 × 5) + (100 × 7) + ((units - 200) × 10)` |
| Above `300` units | `Rs 12.00` | `(100 × 5) + (100 × 7) + (100 × 10) + ((units - 300) × 12)` |

**Example:** For `250` units: `500 + 700 + (50 × 10) = Rs 1700.00`.

---

## Project Structure

```text
C-FinalProject/
├── documentation/
│   ├── C++ FINAL PROJECT.pptx   # Project presentation slides
│   └── C++ REPORT.pdf           # Academic case study report
├── .gitignore                   # Ignores compiled binaries and OS metadata
├── main.cpp                     # Electricity Billing System source code
└── README.md
```

---

## Build & Run

Requires a C++17-compatible compiler (`g++` or `clang++`).

```bash
# 1. Clone the repository
git clone https://github.com/PRINCE7021/C-FinalProject.git
cd C-FinalProject

# 2. Compile with warnings enabled
g++ -std=c++17 -Wall -Wextra -O2 main.cpp -o main

# 3. Run the application
./main
```

### Sample Session

```text
===== Electricity Billing System =====
1. Generate Bill
2. Exit
Enter your choice: 1

Enter Consumer Number: 1042
Enter Units Consumed: 250

Consumer Number: 1042
Units Consumed: 250
Total Bill Amount: Rs 1700.00

===== Electricity Billing System =====
1. Generate Bill
2. Exit
Enter your choice: 2

Exiting Program...
```

---

## Documentation

- Report: [`documentation/C++ REPORT.pdf`](documentation/C%2B%2B%20REPORT.pdf)
- Presentation: [`documentation/C++ FINAL PROJECT.pptx`](documentation/C%2B%2B%20FINAL%20PROJECT.pptx)

---

## Author

**Prince Singh** — [@PRINCE7021](https://github.com/PRINCE7021)
