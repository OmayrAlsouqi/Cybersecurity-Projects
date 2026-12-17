]# Restaurant Menu Ordering System
A C++ console application for taking food and drink orders across two menus (**Cooler** and **Kitchen**), editing quantities, applying promo codes, and exporting itemized receipts.

## Features
- Loads menu items dynamically from `kitchen_menu.txt` and `cooler_menu.txt` (with automatic fallback to built-in defaults if files are missing)
- Supports switching between **Kitchen** and **Cooler** menus during an order
- Allows editing quantities or removing ordered items (`0` to remove) before checkout
- Allows for entering promo codes (`SAVE10` for 10% off, `SAVE20` for 20% off, or `NONE` to clear)
- Exports a formatted, timestamped receipt (`receipt_YYYYMMDD_HHMMSS.txt`) on checkout

## Build & Run

```bash
g++ -std=c++17 -Wall -Wextra menu.cpp -o menu
./menu
```

## External Menu File Format
Both `kitchen_menu.txt` and `cooler_menu.txt` use a simple comma-separated format (`Item Name, Price`). Blank lines and lines starting with `#` are ignored.

```text
# Kitchen Menu (Name, Price)
Burger, 9.99
Fries, 3.99
Milkshake, 6.99
```

If either file is missing or empty, the program automatically falls back to its built-in default menu items.