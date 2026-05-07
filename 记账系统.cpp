#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <ctime>
#include <sstream>
using namespace std;

class Record {
public:
    int id;
    string date;
    string type;
    string category;
    double amount;
    string note;
    
    Record(int i, string d, string t, string c, double a, string n) {
        id = i;
        date = d;
        type = t;
        category = c;
        amount = a;
        note = n;
    }
};

vector<Record> records;
int nextId = 1;

string getCurrentDate() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    char buf[11];
    sprintf(buf, "%04d-%02d-%02d", 1900 + ltm->tm_year, 1 + ltm->tm_mon, ltm->tm_mday);
    return string(buf);
}

void addRecord() {
    string date, type, category, note;
    double amount;
    
    cout << "Use today's date? (y/n): ";
    char useToday;
    cin >> useToday;
    if (useToday == 'y' || useToday == 'Y') {
        date = getCurrentDate();
    } else {
        cout << "Enter date (YYYY-MM-DD): ";
        cin >> date;
    }
    
    cout << "Type (income/expense): ";
    cin >> type;
    
    cout << "Category (food/transport/salary/shopping/other): ";
    cin >> category;
    
    cout << "Amount: ";
    cin >> amount;
    
    if (amount <= 0) {
        cout << "Amount must be positive!" << endl;
        return;
    }
    
    cout << "Note (optional): ";
    cin.ignore();
    getline(cin, note);
    
    records.push_back(Record(nextId++, date, type, category, amount, note));
    cout << "Record added successfully!" << endl;
}

void viewRecords() {
    if (records.empty()) {
        cout << "No records found." << endl;
        return;
    }
    
    cout << "\n" << string(100, '=') << endl;
    cout << setw(5) << "ID" << setw(12) << "Date" << setw(12) << "Type" << setw(15) << "Category" 
         << setw(12) << "Amount" << setw(30) << "Note" << endl;
    cout << string(100, '-') << endl;
    
    for (auto& r : records) {
        cout << setw(5) << r.id << setw(12) << r.date << setw(12) << r.type 
             << setw(15) << r.category << setw(12) << r.amount << setw(30) << r.note.substr(0, 25) << endl;
    }
    cout << string(100, '=') << endl;
}

void viewByCategory() {
    if (records.empty()) {
        cout << "No records found." << endl;
        return;
    }
    
    string category;
    cout << "Enter category (food/transport/salary/shopping/other): ";
    cin >> category;
    
    double total = 0;
    cout << "\n" << string(80, '=') << endl;
    cout << setw(5) << "ID" << setw(12) << "Date" << setw(12) << "Type" << setw(12) << "Amount" << setw(30) << "Note" << endl;
    cout << string(80, '-') << endl;
    
    for (auto& r : records) {
        if (r.category == category) {
            cout << setw(5) << r.id << setw(12) << r.date << setw(12) << r.type 
                 << setw(12) << r.amount << setw(30) << r.note.substr(0, 25) << endl;
            total += r.amount;
        }
    }
    cout << string(80, '=') << endl;
    cout << "Total for " << category << ": " << total << endl;
}

void viewByMonth() {
    if (records.empty()) {
        cout << "No records found." << endl;
        return;
    }
    
    string yearMonth;
    cout << "Enter year-month (YYYY-MM): ";
    cin >> yearMonth;
    
    double income = 0, expense = 0;
    cout << "\n" << string(80, '=') << endl;
    cout << setw(5) << "ID" << setw(12) << "Date" << setw(12) << "Category" << setw(12) << "Amount" << setw(30) << "Note" << endl;
    cout << string(80, '-') << endl;
    
    for (auto& r : records) {
        if (r.date.substr(0, 7) == yearMonth) {
            cout << setw(5) << r.id << setw(12) << r.date << setw(12) << r.category 
                 << setw(12) << r.amount << setw(30) << r.note.substr(0, 25) << endl;
            if (r.type == "income") income += r.amount;
            else expense += r.amount;
        }
    }
    cout << string(80, '=') << endl;
    cout << "Income: " << income << " | Expense: " << expense << " | Balance: " << income - expense << endl;
}

void showStatistics() {
    if (records.empty()) {
        cout << "No records found." << endl;
        return;
    }
    
    double totalIncome = 0, totalExpense = 0;
    
    for (auto& r : records) {
        if (r.type == "income") totalIncome += r.amount;
        else totalExpense += r.amount;
    }
    
    cout << "\n========== FINANCIAL STATISTICS ==========" << endl;
    cout << "Total Income:  " << totalIncome << endl;
    cout << "Total Expense: " << totalExpense << endl;
    cout << "Net Balance:   " << totalIncome - totalExpense << endl;
    cout << "=========================================" << endl;
}

void deleteRecord() {
    int id;
    cout << "Enter record ID to delete: ";
    cin >> id;
    
    for (auto it = records.begin(); it != records.end(); ++it) {
        if (it->id == id) {
            records.erase(it);
            cout << "Record deleted!" << endl;
            return;
        }
    }
    cout << "Record not found!" << endl;
}

void editRecord() {
    int id;
    cout << "Enter record ID to edit: ";
    cin >> id;
    
    for (auto& r : records) {
        if (r.id == id) {
            string date, category, note;
            double amount;
            
            cout << "Current date: " << r.date << " (Enter new or press Enter to keep): ";
            cin.ignore();
            getline(cin, date);
            if (!date.empty()) r.date = date;
            
            cout << "Current category: " << r.category << " (food/transport/salary/shopping/other): ";
            getline(cin, category);
            if (!category.empty()) r.category = category;
            
            cout << "Current amount: " << r.amount << " (Enter new): ";
            string amountStr;
            getline(cin, amountStr);
            if (!amountStr.empty()) {
                amount = stod(amountStr);
                if (amount > 0) r.amount = amount;
            }
            
            cout << "Current note: " << r.note << " (Enter new or press Enter to keep): ";
            getline(cin, note);
            if (!note.empty()) r.note = note;
            
            cout << "Record updated!" << endl;
            return;
        }
    }
    cout << "Record not found!" << endl;
}

void saveData() {
    ofstream file("accounting.txt");
    file << nextId << endl;
    file << records.size() << endl;
    for (auto& r : records) {
        file << r.id << endl;
        file << r.date << endl;
        file << r.type << endl;
        file << r.category << endl;
        file << r.amount << endl;
        file << r.note << endl;
    }
    file.close();
    cout << "Data saved!" << endl;
}

void loadData() {
    ifstream file("accounting.txt");
    if (!file) {
        cout << "No saved data found." << endl;
        return;
    }
    
    records.clear();
    file >> nextId;
    int n;
    file >> n;
    for (int i = 0; i < n; i++) {
        int id;
        string date, type, category, note;
        double amount;
        file >> id >> date >> type >> category >> amount;
        file.ignore();
        getline(file, note);
        records.push_back(Record(id, date, type, category, amount, note));
    }
    file.close();
    cout << "Data loaded! " << records.size() << " records found." << endl;
}

int main() {
    loadData();
    int choice;
    
    while (true) {
        cout << "\n========== ACCOUNTING SYSTEM ==========" << endl;
        cout << "1. Add Record" << endl;
        cout << "2. View All Records" << endl;
        cout << "3. View by Category" << endl;
        cout << "4. View by Month" << endl;
        cout << "5. Statistics" << endl;
        cout << "6. Edit Record" << endl;
        cout << "7. Delete Record" << endl;
        cout << "8. Save Data" << endl;
        cout << "0. Exit" << endl;
        cout << "Choice: ";
        cin >> choice;
        
        switch (choice) {
            case 1: addRecord(); break;
            case 2: viewRecords(); break;
            case 3: viewByCategory(); break;
            case 4: viewByMonth(); break;
            case 5: showStatistics(); break;
            case 6: editRecord(); break;
            case 7: deleteRecord(); break;
            case 8: saveData(); break;
            case 0:
                saveData();
                cout << "Goodbye!" << endl;
                return 0;
            default:
                cout << "Invalid choice!" << endl;
        }
    }
}