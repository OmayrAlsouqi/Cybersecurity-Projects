# Omayr's Grocery Store Simulator

A C++ console application simulating a multi-aisle grocery store with live stock tracking, aisle navigation, shopping cart management, item returns, and timestamped receipt export.

## Features
- Loads store inventory dynamically from an `inventory.txt` file(with automatic fallback to built-in defaults if the file is missing)
- Tracks real-time carts and inventories across aisles
- Supports switching between aisles and viewing a formatted store map
- Exports a formatted, timestamped receipt (`grocery_receipt_YYYYMMDD_HHMMSS.txt`) on checkout

## Build & Run

```bash
g++ -std=c++17 -Wall -Wextra grocery_store.cpp -o grocery_store
./grocery_store
```

## External Inventory File Format

`inventory.txt` uses a comma-separated format (`Item Name, Price, AisleNumber, Stock`). Valid aisle numbers are `1` (Produce), `2` (Meats), and `3` (Dairy). Blank lines and lines starting with `#` are ignored.

```text
# Store Inventory (Name, Price, AisleNumber, Stock)
Apples, 1.99, 1, 10
Chicken, 7.99, 2, 10
Milk, 3.99, 3, 10
```

If `inventory.txt` is missing or empty, the program automatically falls back to its built-in default inventory.