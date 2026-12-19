# Expense Tracker (C File Handling)

A menu-driven console expense tracker written in C. It uses standard C file handling to save records between program runs.

## Features
- Add expenses with date, category, note and amount (INR)
- View all saved expenses
- Search expenses by category
- Calculate overall spending
- Monthly summary using `YYYY-MM`
- Delete a transaction by ID
- Persistent storage in `expenses.dat`

## Requirements
- GCC or another C compiler
- Windows, Linux or macOS terminal

## Compile and run

### Linux / macOS
```bash
gcc expense_tracker.c -o expense_tracker
./expense_tracker
```

### Windows (MinGW GCC)
```powershell
gcc expense_tracker.c -o expense_tracker.exe
.\expense_tracker.exe
```

Run the program from the same directory so it can find/create `expenses.dat`.

## Data format
Each line in `expenses.dat` stores:
`id,date,category,note,amount`

Example:
`1,2026-12-19,Food,Lunch,120.00`

The file is created automatically when the first expense is added. Keep a backup of this file if the records matter.

## Concepts demonstrated
- Structures (`struct Expense`)
- Functions and input validation
- File operations: `fopen`, `fgets`, `fprintf`, `fclose`, `remove`, `rename`
- Sequential file processing and temporary-file replacement for deletion

## Limitations
This is an educational single-user console project. Categories and notes cannot contain commas because the simple CSV storage format uses commas as delimiters. It does not encrypt the local data file.
