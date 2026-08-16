# Transaction Manager

A C-based CLI application for managing income and expenses.

## Features

- Add transactions
- Edit transactions
- Delete transactions
- Search transactions by different criteria
- Sort transactions
- Categorize income and expenses
- Persist transactions in a CSV file
- Load transactions from a CSV file when the application starts
- Dynamic memory management

## Technologies & Concepts

- C17
- C Standard Library
- Dynamic memory management with `malloc()`, `realloc()` and `free()`
- Structs and enums
- Pointers
- Function pointers
- `qsort()`
- String handling
- CSV file processing
- Input validation and error handling
- Date and time handling

## Compilation

The project can be compiled using the Microsoft C Compiler:

```text
cl /W4 /std:c17 *.c /Fe:transaction_manager.exe
```

The program can then be started with:

```text
transaction_manager.exe
```

The compilation command should be executed from a Visual Studio Developer Command Prompt or another environment where cl is available.

## Data Storage

Transactions are stored in a CSV file named `transactions.csv`.

The file uses the following format:

```text
betrag;beschreibung;typ;kategorie;zeitpunkt
```

Amounts are stored internally as cents instead of floating-point values to avoid rounding errors when handling monetary values.

The transaction timestamp is stored as a Unix timestamp.

## Project Structure

The project is divided into several modules:

```text
finance-manager/
├── main.c
├── transaction.c
├── transaction.h
├── compare.c
├── compare.h
├── input.c
├── input.h
├── transactions.csv
├── .gitignore
└── README.md
```

## Modules

- `main.c` – Program entry point and main menu
- `transaction.c` – Transaction management and CSV persistence
- `transaction.h` – Transaction-related data structures and function declarations
- `compare.c` – Comparison functions used for sorting
- `compare.h` – Comparison function declarations
- `input.c` – User input and validation
- `input.h` – Input function declarations

## Example

A stored transaction might look like this:

```text
100000;Gehalt;0;0;1786869288
```

Where:

- `100000` = €1,000.00
- `Gehalt` = description
- `0` = income
- `0` = salary category
- `1786869288` = Unix timestamp

## Project Goal

This project was created to gain practical experience with C and to apply fundamental concepts such as dynamic memory management, pointers, structs, function pointers, file handling, input validation and modular program design.

## Future Improvements

Possible future improvements include:

- More robust CSV parsing
- Additional search and filtering options
- Monthly income and expense summaries
- Statistics and reporting
- Improved command-line interface