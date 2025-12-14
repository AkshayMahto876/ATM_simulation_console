#include <iostream>
#include <string>
#include <limits> // For input validation

using namespace std;

class ATM {
private:
    double balance;
    string pin;

public:
    ATM() : balance(1000.0), pin("1234") {} // Default balance and PIN

    bool login() {
        string enteredPin;
        cout << "Enter PIN: ";
        cin >> enteredPin;
        if (enteredPin == pin) {
            cout << "Login successful!\n";
            return true;
        } else {
            cout << "Invalid PIN. Try again.\n";
            return false;
        }
    }

    void checkBalance() {
        cout << "Your current balance is: $" << balance << endl;
    }

    void withdraw() {
        double amount;
        cout << "Enter amount to withdraw: $";
        cin >> amount;
        if (cin.fail() || amount <= 0) {
            cout << "Invalid amount. Please enter a positive number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }
        if (amount > balance) {
            cout << "Insufficient funds.\n";
        } else {
            balance -= amount;
            cout << "Withdrawal successful. New balance: $" << balance << endl;
        }
    }

    void deposit() {
        double amount;
        cout << "Enter amount to deposit: $";
        cin >> amount;
        if (cin.fail() || amount <= 0) {
            cout << "Invalid amount. Please enter a positive number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }
        balance += amount;
        cout << "Deposit successful. New balance: $" << balance << endl;
    }

    void changePin() {
        string oldPin, newPin;
        cout << "Enter current PIN: ";
        cin >> oldPin;
        if (oldPin != pin) {
            cout << "Incorrect PIN.\n";
            return;
        }
        cout << "Enter new PIN (4 digits): ";
        cin >> newPin;
        if (newPin.length() != 4 || !allDigits(newPin)) {
            cout << "PIN must be exactly 4 digits.\n";
            return;
        }
        pin = newPin;
        cout << "PIN changed successfully.\n";
    }

private:
    bool allDigits(const string& str) {
        for (char c : str) {
            if (!isdigit(c)) return false;
        }
        return true;
    }
};

int main() {
    ATM atm;
    int choice;

    cout << "Welcome to the ATM Simulation!\n";

    // Login loop
    while (!atm.login()) {}

    // Main menu loop
    do {
        cout << "\nATM Menu:\n";
        cout << "1. Check Balance\n";
        cout << "2. Withdraw Money\n";
        cout << "3. Deposit Money\n";
        cout << "4. Change PIN\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (cin.fail()) {
            cout << "Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1:
                atm.checkBalance();
                break;
            case 2:
                atm.withdraw();
                break;
            case 3:
                atm.deposit();
                break;
            case 4:
                atm.changePin();
                break;
            case 5:
                cout << "Thank you for using the ATM. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Please select 1-5.\n";
        }
    } while (choice != 5);

    return 0;
}