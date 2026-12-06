#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <limits>

using namespace std;

// One expense contains a date, category, description and amount.
struct Expense {
    string date;
    string category;
    string description;
    double amount;
};

const string FILE_NAME = "expenses.txt";

void loadExpenses(vector<Expense>& expenses) {
    ifstream file(FILE_NAME);
    string line;

    while (getline(file, line)) {
        stringstream data(line);
        Expense expense;
        string amount;

        if (getline(data, expense.date, '|') &&
            getline(data, expense.category, '|') &&
            getline(data, expense.description, '|') &&
            getline(data, amount, '|')) {
            stringstream(amount) >> expense.amount;
            expenses.push_back(expense);
        }
    }
}

void saveExpenses(const vector<Expense>& expenses) {
    ofstream file(FILE_NAME);

    for (const Expense& expense : expenses) {
        file << expense.date << '|'
             << expense.category << '|'
             << expense.description << '|'
             << fixed << setprecision(2) << expense.amount << '\n';
    }
}

void addExpense(vector<Expense>& expenses) {
    Expense expense;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\nEnter date (for example, 2026-12-05): ";
    getline(cin, expense.date);

    cout << "Enter category (Food, Travel, Study, etc.): ";
    getline(cin, expense.category);

    cout << "Enter description: ";
    getline(cin, expense.description);

    cout << "Enter amount: ";
    if (!(cin >> expense.amount)) {
        cout << "Invalid amount. Expense was not added.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    if (expense.amount <= 0) {
        cout << "Amount must be greater than zero. Expense was not added.\n";
        return;
    }

    expenses.push_back(expense);
    saveExpenses(expenses);
    cout << "Expense saved successfully.\n";
}

void viewExpenses(const vector<Expense>& expenses) {
    if (expenses.empty()) {
        cout << "\nNo expenses recorded yet.\n";
        return;
    }

    cout << "\n---------------- EXPENSE HISTORY ----------------\n";
    for (size_t i = 0; i < expenses.size(); i++) {
        cout << "Expense " << i + 1 << '\n';
        cout << "Date: " << expenses[i].date << '\n';
        cout << "Category: " << expenses[i].category << '\n';
        cout << "Description: " << expenses[i].description << '\n';
        cout << "Amount: " << fixed << setprecision(2)
             << expenses[i].amount << "\n\n";
    }
}

void showTotal(const vector<Expense>& expenses) {
    double total = 0;

    for (const Expense& expense : expenses) {
        total += expense.amount;
    }

    cout << "\nTotal spending: " << fixed << setprecision(2)
         << total << '\n';
}

void showCategorySummary(const vector<Expense>& expenses) {
    if (expenses.empty()) {
        cout << "\nNo expenses available for a summary.\n";
        return;
    }

    cout << "\n----------- CATEGORY-WISE SUMMARY -----------\n";

    for (size_t i = 0; i < expenses.size(); i++) {
        bool categoryAlreadyShown = false;

        // Skip a category if it appeared earlier in the list.
        for (size_t j = 0; j < i; j++) {
            if (expenses[i].category == expenses[j].category) {
                categoryAlreadyShown = true;
                break;
            }
        }

        if (!categoryAlreadyShown) {
            double categoryTotal = 0;

            for (const Expense& expense : expenses) {
                if (expense.category == expenses[i].category) {
                    categoryTotal += expense.amount;
                }
            }

            cout << expenses[i].category << ": "
                 << fixed << setprecision(2) << categoryTotal << '\n';
        }
    }
}

void showLargestExpense(const vector<Expense>& expenses) {
    if (expenses.empty()) {
        cout << "\nNo expenses recorded yet.\n";
        return;
    }

    size_t largestIndex = 0;

    for (size_t i = 1; i < expenses.size(); i++) {
        if (expenses[i].amount > expenses[largestIndex].amount) {
            largestIndex = i;
        }
    }

    cout << "\nLargest expense\n";
    cout << "Description: " << expenses[largestIndex].description << '\n';
    cout << "Category: " << expenses[largestIndex].category << '\n';
    cout << "Amount: " << fixed << setprecision(2)
         << expenses[largestIndex].amount << '\n';
}

int main() {
    vector<Expense> expenses;
    loadExpenses(expenses);

    int choice;
    do {
        cout << "\n===== DAILY EXPENSE TRACKER =====\n";
        cout << "1. Add an expense\n";
        cout << "2. View all expenses\n";
        cout << "3. View total spending\n";
        cout << "4. View category-wise summary\n";
        cout << "5. Find largest expense\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "Please enter a valid menu number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1:
                addExpense(expenses);
                break;
            case 2:
                viewExpenses(expenses);
                break;
            case 3:
                showTotal(expenses);
                break;
            case 4:
                showCategorySummary(expenses);
                break;
            case 5:
                showLargestExpense(expenses);
                break;
            case 6:
                cout << "Thank you for using Daily Expense Tracker.\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 6);

    return 0;
}
