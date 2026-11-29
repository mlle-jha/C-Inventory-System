# C Advanced Concepts: Inventory Management System

A terminal-based inventory system designed as a practical demonstration for a paper on intermediate and advanced C programming.

## Features
- Add, display, search, update, and delete products
- Store product records in a dynamically allocated linked list
- Save and load records from a text file
- Use structures, enumerations, pointers, pointer-to-pointer parameters, and dynamic memory allocation
- Separate declarations and implementations across header and source files
- Validate user input and check file and memory operations
- Provide comparator functions to demonstrate function pointers and callbacks

## Folder structure

```text
C_Advanced_Inventory_System/
├── include/
│   ├── inventory.h
│   └── storage.h
├── src/
│   ├── main.c
│   ├── inventory.c
│   └── storage.c
├── Makefile
└── README.md
```

## Compile with GCC (Windows PowerShell)

Open PowerShell in this folder and run:

```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude src/main.c src/inventory.c src/storage.c -o inventory.exe
.\inventory.exe
```

You can also use the same GCC command in the VS Code terminal. If GCC is installed and added to PATH, no additional extension is required to compile.

## Compile on Linux or macOS

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude src/main.c src/inventory.c src/storage.c -o inventory
./inventory
```

## Data file

The program creates `inventory.txt` in the current working directory when the first save occurs. Each record is stored as:

```text
ID|Name|Quantity|Price|CategoryNumber
```

The file is plain text so it can be opened and inspected.

## Concepts demonstrated

| Paper topic | Where it appears |
|---|---|
| Structures and enumerations | `Product`, `Node`, `Category` in `inventory.h` |
| Self-referential structures | `struct Node` contains `struct Node *next` |
| Pointers and pointer-to-pointer | List operations use `Node *` and `Node **` |
| Dynamic memory management | `malloc()` and `free()` |
| Linked lists | Inventory records are stored as linked nodes |
| File handling | `fopen()`, `fgets()`, `fprintf()`, `fclose()` in `storage.c` |
| Function pointers / callbacks | `ProductComparator` and comparator functions |
| Modular programming | Separate `.h` and `.c` files |
| Compilation and linking | GCC compiles and links the three source files |
| Error handling | Input validation, allocation checks, file checks, `perror()` |

## Suggested demonstration sequence

1. Add two or three products.
2. Display the inventory.
3. Search for a product using its ID.
4. Update its quantity or price.
5. Delete one product.
6. Save and exit.
7. Run the program again to demonstrate that records are loaded from the file.

## Scope note

This program demonstrates the concepts that naturally fit an inventory application. Topics such as operating-system calls, memory-mapped I/O, WebAssembly, runtime compilation, and multithreading are better demonstrated through separate focused examples rather than forcing them into this small terminal system.
