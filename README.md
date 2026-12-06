# Daily Expense Tracker (C++)

A small menu-driven C++ console application for recording everyday expenses and reviewing spending.

## Features
- Add an expense with a date, category, description and amount.
- View all recorded expenses.
- Calculate total spending.
- Calculate a category-wise spending summary.
- Find the largest recorded expense.
- Save records in `expenses.txt` so they remain available after the program closes.
- Reject amounts that are zero, negative or not numeric.

## Requirements
- A C++ compiler such as g++ (C++11 or later).
- No third-party libraries are required.

## Compile and run
Open a terminal in this folder and run:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp -o daily_expense_tracker
./daily_expense_tracker
```

On Windows with MinGW, run `daily_expense_tracker.exe` after compiling.

## Data file
The program creates `expenses.txt` in the folder from which it is run. Each line stores one expense. Keep the `|` character out of the date, category and description because it separates saved fields.

## Suggested test
1. Add `2026-12-05`, category `Food`, description `Lunch`, amount `150`.
2. Add `2026-12-05`, category `Travel`, description `Bus fare`, amount `40`.
3. View total spending. It should be `190.00`.
4. Open the category-wise summary and find the largest expense.
5. Exit and run the program again to check that the records remain available.
## Development note
This is a beginner-level learning project. Its initial implementation was prepared with AI assistance; review, test, and extend it as you learn.
