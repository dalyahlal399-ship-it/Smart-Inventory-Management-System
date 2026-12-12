# Smart Inventory Management System

**University:** Innovation University  
**Course:** Data Structures  
**Language:** C++ (C++17)

## Team Members
1. Dalia Helal Abdelhamed — 25030499
2. Yasmeen Mahmoud Yousry — 25030471
3. Yumna Osama Hussin — 25030276
4. Rasha Ayman Mohamed — 25030221

## Project Overview
A console-based inventory application that stores products by ID and supports adding, deleting, displaying, undoing, and redoing successful changes.

## Data Structures
- `std::map<int, Product>`: stores products by unique ID in sorted key order.
- `std::stack<Action>` for Undo: stores successful actions that can be reversed.
- `std::stack<Action>` for Redo: stores actions that were undone and can be replayed.

## Requirements
- A C++17 compiler such as g++.
- Windows users may use MinGW-w64; Linux/macOS users may use g++ or clang++.

## How to Compile and Run
```bash
g++ -std=c++17 -Wall -Wextra -pedantic Source_Code/SmartInventory.cpp -o SmartInventory
./SmartInventory
```
On Windows:
```bash
g++ -std=c++17 -Wall -Wextra -pedantic Source_Code/SmartInventory.cpp -o SmartInventory.exe
SmartInventory.exe
```

## Complexity Summary
- Add / Delete / Search in `std::map`: O(log n)
- Display all products: O(n)
- Stack push / pop: O(1)
- Undo / Redo: O(log n) overall because each operation also updates the map.

## Notes
This project is an educational demonstration. The current version uses a predefined sequence in `main()` to demonstrate the required operations. The terminal-output images in `Screenshots/` were generated from the compiled program's actual output.
