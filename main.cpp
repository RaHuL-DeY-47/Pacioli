#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <limits>
#include <array>

// THIS IS PACIOLI, A PERSONAL FINANCE MANAGER

struct Transaction{
    std::string date;
    char type;
    double amount;
    int sector;            
};
const std::string FILE_NAME = "transactions.txt";
const std::array<std::string, 5> sectors = {
    "Health",
    "Food",
    "Clothing",
    "Education",
    "Others"
};
std::vector<Transaction> transactions;
void loadTransactions();
void saveTransactions();
std::string getDate();
double getAmount();
void addIncome();
void addExpense();
void showBalance();
void showHistory();
void monthlyReport();
void exportCSV();
void showMenu();
void customDateReport();
int main(){
    loadTransactions();
    int choice;
    std::cout << "============================\n";
    std::cout << "          PACIOLI\n";
    std::cout << "============================\n";
    std::cout << "welcome to Pacioli!";
    std::cout << "\n";
    do{
        showMenu();
        std::cout << "\nEnter choice: ";
        if (!(std::cin >> choice)){
            std::cout << "Invalid input!\n";
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
            continue;
        }
        switch(choice){
            case 1:
                showBalance();
                break;
            case 2:
                addIncome();
                break;
            case 3:
                addExpense();
                break;
            case 4:
                showHistory();
                break;
            case 5:
                monthlyReport();
                break;
            case 6:
                exportCSV();
                break;
            case 7:
                customDateReport();
                break;
            case 8:
                std::cout << "\nThank you for using!\n";
                std::cout << "© RAHUL DEY 2026\n";
                break;
            default:
                std::cout << "Invalid choice!\n";
        }
    } while (choice != 8);
    return 0;
}
void showMenu() {
    std::cout << "\n========== MENU ==========\n";
    std::cout << "1. Show Balance\n";
    std::cout << "2. Add Income\n";
    std::cout << "3. Add Expense\n";
    std::cout << "4. Transaction History\n";
    std::cout << "5. Monthly Report\n";
    std::cout << "6. Export Monthly CSV\n";
    std::cout << "7. Custom Date Report\n";
    std::cout << "8. Exit\n";
    std::cout << "==========================\n";
}
void loadTransactions(){
    std::ifstream file(FILE_NAME);
    if (!file.is_open()) {
        return;
    }
    Transaction transaction;
    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string date;
        char type;
        double amount;
        int sector;
        if (std::getline(ss, date, '|') &&
            (ss >> type) &&
            (ss.ignore(1, '|'), ss >> amount) &&
            (ss.ignore(1, '|'), ss >> sector)){
            if (amount > 0 && (type == 'I' || type == 'E')){
                transaction.date = date;
                transaction.type = type;
                transaction.amount = amount;
                transaction.sector = sector;
                transactions.push_back(transaction);
            }
        }
    }
    file.close();
    std::cout << "\nLoaded " << transactions.size()
              << " previous transactions.\n";
}
void saveTransactions() {
    std::ofstream file(FILE_NAME);
    if (!file.is_open()) {
        std::cout << "Error saving transactions!\n";
        return;
    }
    for (const Transaction& t : transactions) {
        file << t.date << "|"
             << t.type << "|"
             << std::fixed << std::setprecision(2)
             << t.amount << "|"
             << t.sector << "\n";
    }
    file.close();
}
std::string getDate(){
    std::string date;
    while (true){
        std::cout << "Enter date (YYYY-MM-DD): ";
        std::cin >> date;
        if (date.size() == 10 &&
            date[4] == '-' &&
            date[7] == '-') {
            bool valid = true;
            for (int i = 0; i < 10; i++) {
                if (i == 4 || i == 7) {
                    continue;
                }
                if (date[i] < '0' || date[i] > '9') {
                    valid = false;
                    break;
                }
            }
            if (valid) {
                return date;
            }
        }
        std::cout << "Invalid date format! Try again.\n";
    }
}

double getAmount(){
    double amount;
    while (true){
        std::cout << "Enter amount: ";
        if (std::cin >> amount && amount > 0) {
            return amount;
        }
        std::cout << "Invalid amount!\n";
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );
    }
}
void addIncome() {
    Transaction t;
    t.date = getDate();
    t.type = 'I';
    t.amount = getAmount();
    t.sector = 0;
    transactions.push_back(t);
    saveTransactions();
    std::cout << "\nIncome saved successfully!\n";
}
void addExpense(){
    Transaction t;
    t.date = getDate();
    t.type = 'E';
    t.amount = getAmount();
    std::cout << "\nSelect expense sector:\n";
    for (int i = 0; i < 5; i++) {
        std::cout << i + 1 << ". "
                  << sectors[i] << "\n";
    }
    int choice;
    while (true){
        std::cout << "Enter sector: ";
        if (std::cin >> choice &&
            choice >= 1 && choice <= 5) {
            break;
        }
        std::cout << "Invalid sector!\n";
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );
    }
    double balance = 0;
    for (const Transaction& old : transactions) {
        if (old.type == 'I') {
            balance += old.amount;
        }
        else {
            balance -= old.amount;
        }
    }
    if (t.amount > balance) {
        std::cout << "\nInsufficient funds!\n";
        return;
    }
    t.sector = choice;
    transactions.push_back(t);
    saveTransactions();
    std::cout << "\nExpense saved successfully!\n";
}
void showBalance(){
    double balance = 0;
    for (const Transaction& t : transactions) {

        if (t.type == 'I') {
            balance += t.amount;
        }
        else {
            balance -= t.amount;
        }
    }
    std::cout << std::fixed << std::setprecision(2);

    std::cout << "\nCurrent Balance: " << balance << "\n";
}
void showHistory(){
    std::cout << "\n========== TRANSACTION HISTORY ==========\n";
    if (transactions.empty()){
        std::cout << "No transactions found.\n";
        return;
    }
    std::cout << std::fixed << std::setprecision(2);
    for (std::size_t i = 0; i < transactions.size(); i++){
        const Transaction& t = transactions[i];
        std::cout << "\nTransaction #" << i + 1 << "\n";
        std::cout << "Date: " << t.date << "\n";
        std::cout << "Type: "
                  << (t.type == 'I' ? "Income" : "Expense")
                  << "\n";
        std::cout << "Amount: " << t.amount << "\n";
        if (t.type == 'E') {
            std::cout << "Sector: "
                      << sectors[t.sector - 1] << "\n";
        }
    }
}
void monthlyReport() {
    std::string month;
    std::cout << "\nEnter month (YYYY-MM): ";
    std::cin >> month;
    if (month.size() != 7 ||
        month[4] != '-') {
        std::cout << "Invalid month format!\n";
        return;
    }
    double income = 0;
    double totalExpenses = 0;
    std::array<double, 5> sectorExpenses = {};
    for (const Transaction& t : transactions) {
        if (t.date.substr(0, 7) != month) {
            continue;
        }
        if (t.type == 'I') {

            income += t.amount;
        }
        else {

            totalExpenses += t.amount;

            sectorExpenses[t.sector - 1] += t.amount;
        }
    }
    std::cout << "\n================================\n";
    std::cout << "       MONTHLY REPORT\n";
    std::cout << "       " << month << "\n";
    std::cout << "================================\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Total Income:   " << income << "\n";
    std::cout << "Total Expenses: " << totalExpenses << "\n";
    std::cout << "Net Difference: " << income - totalExpenses << "\n";
    std::cout << "\n------ SECTOR BREAKDOWN ------\n";
    for (int i = 0; i < 5; i++) {
        double percentage = 0;
        if (totalExpenses > 0) {
            percentage =
                (sectorExpenses[i] / totalExpenses) * 100;
        }
        std::cout << std::left << std::setw(12)
                  << sectors[i];
        std::cout << std::right << std::setw(10)
                  << sectorExpenses[i];
        std::cout << "  "
                  << percentage << "%\n";
    }
    std::cout << "================================\n";
}
void exportCSV(){
    std::string month;
    std::cout << "\nEnter month to export (YYYY-MM): ";
    std::cin >> month;
    if (month.size() != 7 ||
        month[4] != '-') {
        std::cout << "Invalid month format!\n";
        return;
    }
    std::string filename = "Report_" + month + ".csv";
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cout << "Could not create CSV file!\n";
        return;
    }
    file << "Date,Type,Amount,Sector\n";
    double income = 0;
    double expenses = 0;
    for (const Transaction& t : transactions) {
        if (t.date.substr(0, 7) != month) {
            continue;
        }
        std::string type =
            (t.type == 'I') ? "Income" : "Expense";
        std::string sector = "N/A";
        if (t.type == 'E') {
            sector = sectors[t.sector - 1];
        }
        file << t.date << ","
             << type << ","
             << std::fixed << std::setprecision(2)
             << t.amount << ","
             << sector << "\n";
        if (t.type == 'I') {
            income += t.amount;
        }
        else {
            expenses += t.amount;
        }
    }
    file << "\nTotal Income," << income << "\n";
    file << "Total Expenses," << expenses << "\n";
    file << "Net Difference," << income - expenses << "\n";
    file.close();
    std::cout << "\nCSV exported successfully!\n";
    std::cout << "Filename: " << filename << "\n";
}
void customDateReport(){
    std::string startDate;
    std::string endDate;
    std::cout << "\nEnter start date (YYYY-MM-DD): ";
    std::cin >> startDate;
    std::cout << "Enter end date (YYYY-MM-DD): ";
    std::cin >> endDate;
    if (startDate.size() != 10 ||
        endDate.size() != 10 ||
        startDate[4] != '-' ||
        endDate[4] != '-') {
        std::cout << "Invalid date format!\n";
        return;
    }
    if (startDate > endDate) {
        std::cout << "Start date cannot be after end date!\n";
        return;
    }
    double income = 0;
    double totalExpenses = 0;
    std::array<double, 5> sectorExpenses = {};
    int transactionCount = 0;
    for (const Transaction& t : transactions) {
        if (t.date < startDate || t.date > endDate) {
            continue;
        }
        transactionCount++;
        if (t.type == 'I') {
            income += t.amount;
        }
        else if (t.type == 'E' &&
                 t.sector >= 1 &&
                 t.sector <= 5) {
            totalExpenses += t.amount;
            sectorExpenses[t.sector - 1] += t.amount;
        }
    }
    std::cout << "\n================================\n";
    std::cout << "       CUSTOM EXPENSE REPORT\n";
    std::cout << "================================\n";
    std::cout << "From: " << startDate << "\n";
    std::cout << "To:   " << endDate << "\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\nTransactions: " << transactionCount;
    std::cout << "\nTotal Income: " << income;
    std::cout << "\nTotal Expenses: " << totalExpenses;
    std::cout << "\nNet Difference: "
              << income - totalExpenses << "\n";
    std::cout << "\n------ SECTOR BREAKDOWN ------\n";
    for (int i = 0; i < 5; i++) {
        double percentage = 0;
        if (totalExpenses > 0) {
            percentage =
                (sectorExpenses[i] / totalExpenses) * 100;
        }
        std::cout << std::left << std::setw(12)
                  << sectors[i];
        std::cout << std::right << std::setw(10)
                  << sectorExpenses[i];
        std::cout << "  "
                  << percentage << "%\n";
    }
    std::cout << "================================\n";
}