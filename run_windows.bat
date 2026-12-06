@echo off
echo Compiling Daily Expense Tracker...
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp -o daily_expense_tracker.exe
if errorlevel 1 (
  echo Compilation failed. Check that g++ is installed and added to PATH.
  pause
  exit /b 1
)
daily_expense_tracker.exe
pause
