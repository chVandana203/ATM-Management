// Simple C++ ATM Simulation Without Database
#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Transaction {
    string type;
    double amount;
};

class ATM {
private:
    int user_id;
    int pin;
    double balance;
    vector<Transaction> transactions;

public:
    ATM(int id, int pin_code) {
        user_id = id;
        pin = pin_code;
        balance = 5000.0; // Default balance
    }

    bool login(int id, int pin_code) {
        return (user_id == id && pin == pin_code);
    }

    void checkBalance() {
        cout << "Current Balance: Rs. " << balance << endl;
    }

    void deposit(double amount) {
        balance += amount;
        transactions.push_back({"Deposit", amount});
        cout << "Rs. " << amount << " deposited successfully.\n";
    }

    void withdraw(double amount) {
        if (amount <= balance) {
            balance -= amount;
            transactions.push_back({"Withdraw", amount});
            cout << "Rs. " << amount << " withdrawn successfully.\n";
        } else {
            cout << "Insufficient balance.\n";
        }
    }

    void showTransactions() {
        cout << "Transaction History:\n";
        for (const auto& txn : transactions) {
            cout << txn.type << " - Rs. " << txn.amount << endl;
        }
    }
};

int main() {
    ATM atm(1001, 1234);
    int id, pin;
    cout << "Enter User ID: ";
    cin >> id;
    cout << "Enter PIN: ";
    cin >> pin;

    if (!atm.login(id, pin)) {
        cout << "Invalid credentials.\n";
        return 0;
    }

    int choice;
    double amount;
    do {
        cout << "\n1. Check Balance\n2. Deposit\n3. Withdraw\n4. Transaction History\n5. Exit\nEnter choice: ";
        cin >> choice;
        switch (choice) {
            case 1:
                atm.checkBalance();
                break;
            case 2:
                cout << "Enter amount to deposit: ";
                cin >> amount;
                atm.deposit(amount);
                break;
            case 3:
                cout << "Enter amount to withdraw: ";
                cin >> amount;
                atm.withdraw(amount);
                break;
            case 4:
                atm.showTransactions();
                break;
            case 5:
                cout << "Thank you for using the ATM.\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }
    } while (choice != 5);

    return 0;
}
