#include <iostream>
#include <fstream>
#include <algorithm>
#include <cstdio>   // for remove, rename

using namespace std;

class Expense {
public:
    string name, category, date;
    float amount;
};

class ExpenseTracker {
public:

    string toLower(string str) {
        transform(str.begin(), str.end(), str.begin(), ::tolower);
        return str;
    }

    void addExpense() {
        Expense e;

        cout << "Enter Expense Name: ";
        cin >> e.name;

        cout << "Enter Category (Food/Travel/etc): ";
        cin >> e.category;

        cout << "Enter Date (DD-MM-YYYY): ";
        cin >> e.date;

        cout << "Enter Amount: ";
        cin >> e.amount;

        if (e.amount <= 0) {
            cout << "Invalid amount!\n";
            return;
        }

        ofstream file("data.txt", ios::app);
        file << e.name << " " << e.category << " " << e.amount << " " << e.date << endl;
        file.close();

        cout << "Expense Added!\n";
    }

    void viewExpenses() {
        ifstream file("data.txt");
        Expense e;

        cout << "\n---- All Expenses ----\n";
        while (file >> e.name >> e.category >> e.amount >> e.date) {
            cout << e.name << " | " << e.category << " | " << e.amount << " | " << e.date << endl;
        }
        file.close();
    }

    void totalExpense() {
        ifstream file("data.txt");
        Expense e;
        float total = 0;

        while (file >> e.name >> e.category >> e.amount >> e.date) {
            total += e.amount;
        }
        file.close();

        cout << "Total: " << total << endl;
    }

    void categoryWise() {
        ifstream file("data.txt");
        Expense e;

        float food = 0, travel = 0, other = 0;

        while (file >> e.name >> e.category >> e.amount >> e.date) {
            string cat = toLower(e.category);

            if (cat == "food")
                food += e.amount;
            else if (cat == "travel")
                travel += e.amount;
            else
                other += e.amount;
        }
        file.close();

        cout << "\nCategory Summary:\n";
        cout << "Food: " << food << endl;
        cout << "Travel: " << travel << endl;
        cout << "Other: " << other << endl;
    }

    void deleteExpense() {
        ifstream file("data.txt");
        ofstream temp("temp.txt");

        Expense e;
        string name;
        bool found = false;

        cout << "Enter name to delete: ";
        cin >> name;

        while (file >> e.name >> e.category >> e.amount >> e.date) {
            if (e.name != name)
                temp << e.name << " " << e.category << " " << e.amount << " " << e.date << endl;
            else
                found = true;
        }

        file.close();
        temp.close();

        remove("data.txt");
        rename("temp.txt", "data.txt");

        if (found)
            cout << "Deleted successfully!\n";
        else
            cout << "Not found!\n";
    }

    void updateExpense() {
        ifstream file("data.txt");
        ofstream temp("temp.txt");

        Expense e;
        string name;
        bool found = false;

        cout << "Enter name to update: ";
        cin >> name;

        while (file >> e.name >> e.category >> e.amount >> e.date) {
            if (e.name == name) {
                found = true;

                cout << "Enter new category: ";
                cin >> e.category;

                cout << "Enter new amount: ";
                cin >> e.amount;

                cout << "Enter new date: ";
                cin >> e.date;
            }

            temp << e.name << " " << e.category << " " << e.amount << " " << e.date << endl;
        }

        file.close();
        temp.close();

        remove("data.txt");
        rename("temp.txt", "data.txt");

        if (found)
            cout << "Updated successfully!\n";
        else
            cout << "Not found!\n";
    }
};

int main() {
    ExpenseTracker et;
    int choice;

    while (true) {
        cout << "\n===== EXPENSE TRACKER =====\n";
        cout << "1. Add Expense\n";
        cout << "2. View Expenses\n";
        cout << "3. Total Spending\n";
        cout << "4. Category Summary\n";
        cout << "5. Delete Expense\n";
        cout << "6. Update Expense\n";
        cout << "7. Exit\n";
        cout << "Enter choice: ";

        cin >> choice;

        switch (choice) {
        case 1: et.addExpense(); break;
        case 2: et.viewExpenses(); break;
        case 3: et.totalExpense(); break;
        case 4: et.categoryWise(); break;
        case 5: et.deleteExpense(); break;
        case 6: et.updateExpense(); break;
        case 7: return 0;
        default: cout << "Invalid choice!\n";
        }
    }
}
