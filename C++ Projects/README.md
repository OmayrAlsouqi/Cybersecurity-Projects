# C++ Console Projects
A collection of C++ console applications. Both projects use only the C++ standard library and require no external dependencies or package managers.

## Projects Overview

| Project | Description | Key Concepts |
| ----- | ----- | ----- |
| [`restaurant_menu/`](./restaurant_menu) | Dual-menu ordering system (Table & Cooler) with order editing, promo code discounts, and timestamped receipt export. | `std::vector`, file parsing with fallback, promo logic, `std::chrono` receipt export |
| [`grocery_store/`](./grocery_store) | Multi-aisle grocery store simulator with live stock/cart tracking, aisle navigation, item returns, and receipt export. | `std::vector`, state management, dynamic aisle filtering, file I/O |

## Build Requirements

- A C++-compatible compiler (such as `g++`, `clang++`, or `VS Code`)

### General Compile & Run

Navigate to the project folder you want to run and compile with:

```bash
g++ -std=c++17 -Wall -Wextra <source_file>.cpp -o <output_name>
./<output_name>
```