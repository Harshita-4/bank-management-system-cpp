#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

// Base account class
class Account {
protected:
    int accNum;
    string holderName;
    double balance;

public:
    Account(int id, string name, double initialBalance) {
        accNum = id;
        holderName = name;
        balance = initialBalance;
    }

    // Getters
    int getAccNum() const { return accNum; }
    string getHolderName() const { return holderName; }
    double getBalance() const { return balance; }

    void deposit(double amount) {
        if (amount <= 0) {
            cout << "\n[!] Amount must be greater than zero.\n";
            return;
        }
        balance += amount;
        cout << "\nSuccessfully deposited Rs. " << amount << "\n";
    }

    // Virtual so Savings class can override it later
    virtual bool withdraw(double amount) {
        if (amount <= 0) {
            cout << "\n[!] Invalid amount.\n";
            return false;
        }
        if (balance < amount) {
            cout << "\n[!] Insufficient funds.\n";
            return false;
        }
        balance -= amount;
        cout << "\nSuccessfully withdrew Rs. " << amount << "\n";
        return true;
    }

    virtual void display() const {
        cout << "Acc No    : " << accNum << "\n";
        cout << "Name      : " << holderName << "\n";
        cout << "Balance   : Rs. " << fixed << setprecision(2) << balance << "\n";
    }

    virtual string getType() const { return "Standard"; }
};

// Savings account with a minimum balance rule
class SavingsAccount : public Account {
private:
    double minBalance = 1000.0; // Hardcoded limit

public:
    SavingsAccount(int id, string name, double initialBalance) 
        : Account(id, name, initialBalance) {}

    bool withdraw(double amount) override {
        // Check if withdrawal drops balance below minimum required
        if (balance - amount < minBalance) {
            cout << "\n[!] Transaction denied. Must maintain minimum balance of Rs. " << minBalance << "\n";
            return false;
        }
        return Account::withdraw(amount); // Reuse base logic if check passes
    }

    void display() const override {
        Account::display();
        cout << "Type      : Savings (Min Bal: Rs. " << minBalance << ")\n";
    }

    string getType() const override { return "Savings"; }
};

// Main controller class to manage accounts
class BankSystem {
private:
    vector<Account*> accounts;
    string dataFile = "records.txt";

    // Helper to find index by account number
    int findAccount(int id) {
        for (size_t i = 0; i < accounts.size(); i++) {
            if (accounts[i]->getAccNum() == id) {
                return i; // Found
            }
        }
        return -1; // Not found
    }

public:
    // Destructor to prevent memory leaks
    ~BankSystem() {
        for (auto acc : accounts) {
            delete acc;
        }
    }

    void createAccount() {
        int id;
        string name;
        double initialDeposit;

        cout << "\nEnter a 4-digit Account Number: ";
        cin >> id;

        if (findAccount(id) != -1) {
            cout << "\n[!] Error: This account number already exists.\n";
            return;
        }

        cin.ignore(); // Clear buffer newline
        cout << "Enter Account Holder Name: ";
        getline(cin, name);

        cout << "Enter Initial Deposit (Min Rs. 1000): ";
        cin >> initialDeposit;

        if (initialDeposit < 1000) {
            cout << "\n[!] Error: Minimum Rs. 1000 required to open an account.\n";
            return;
        }

        accounts.push_back(new SavingsAccount(id, name, initialDeposit));
        cout << "\nAccount created successfully!\n";
        saveToFile();
    }

    void depositMoney() {
        int id;
        double amount;
        cout << "\nEnter Account Number: ";
        cin >> id;

        int idx = findAccount(id);
        if (idx == -1) {
            cout << "\n[!] Account not found.\n";
            return;
        }

        cout << "Enter Amount to Deposit: ";
        cin >> amount;
        accounts[idx]->deposit(amount);
        saveToFile();
    }

    void withdrawMoney() {
        int id;
        double amount;
        cout << "\nEnter Account Number: ";
        cin >> id;

        int idx = findAccount(id);
        if (idx == -1) {
            cout << "\n[!] Account not found.\n";
            return;
        }

        cout << "Enter Amount to Withdraw: ";
        cin >> amount;
        accounts[idx]->withdraw(amount);
        saveToFile();
    }

    void showBalance() {
        int id;
        cout << "\nEnter Account Number: ";
        cin >> id;

        int idx = findAccount(id);
        if (idx == -1) {
            cout << "\n[!] Account not found.\n";
            return;
        }

        cout << "\n--- Account Summary ---\n";
        accounts[idx]->display();
        cout << "-----------------------\n";
    }

    // Save state to file
    void saveToFile() {
        ofstream out(dataFile, ios::trunc);
        if (!out) return;

        for (auto acc : accounts) {
            out << acc->getAccNum() << ","
                << acc->getHolderName() << ","
                << acc->getBalance() << ","
                << acc->getType() << "\n";
        }
        out.close();
    }

    // Load data back on startup
    void loadFromFile() {
        ifstream in(dataFile);
        if (!in) return; // File doesn't exist yet, skip

        string line;
        while (getline(in, line)) {
            // Manual CSV split using find
            size_t p1 = line.find(',');
            size_t p2 = line.find(',', p1 + 1);
            size_t p3 = line.find(',', p2 + 1);

            if (p1 == string::npos || p2 == string::npos || p3 == string::npos) continue;

            int id = stoi(line.substr(0, p1));
            string name = line.substr(p1 + 1, p2 - p1 - 1);
            double bal = stod(line.substr(p2 + 1, p3 - p2 - 1));
            string type = line.substr(p3 + 1);

            if (type == "Savings") {
                accounts.push_back(new SavingsAccount(id, name, bal));
            } else {
                accounts.push_back(new Account(id, name, bal));
            }
        }
        in.close();
    }
};

int main() {
    BankSystem bank;
    bank.loadFromFile(); // Restore data if it exists

    int choice;
    while (true) {
        cout << "\n===== BANK MANAGEMENT SYSTEM =====\n";
        cout << "1. Open New Account\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Balance Inquiry\n";
        cout << "5. Exit\n";
        cout << "==================================\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 5) {
            cout << "\nExiting system. Goodbye!\n";
            break;
        }

        switch (choice) {
            case 1: bank.createAccount(); break;
            case 2: bank.depositMoney(); break;
            case 3: bank.withdrawMoney(); break;
            case 4: bank.showBalance(); break;
            default: cout << "\nInvalid choice. Try again.\n";
        }
    }
    return 0;
}