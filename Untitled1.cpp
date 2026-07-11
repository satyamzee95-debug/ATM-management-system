#include <iostream>
using namespace std;

int main() {
    int choice;
    double balance = 1000.0; // Starting default balance
    double amount;

    do {
        cout << "\n========== ATM MENU ==========" << endl;
        cout << "1. Check Balance" << endl;
        cout << "2. Deposit Money" << endl;
        cout << "3. Withdraw Money" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice (1-4): ";
        cin >> choice;

        switch(choice) {
            case 1:
                cout << "Your current balance is: $" << balance << endl;
                break;
            case 2:
                cout << "Enter deposit amount: $";
                cin >> amount;
                if(amount > 0) {
                    balance += amount;
                    cout << "$" << amount << " successfully deposited." << endl;
                } else {
                    cout << "Invalid deposit amount." << endl;
                }
                break;
            case 3:
                cout << "Enter withdrawal amount: $";
                cin >> amount;
                if(amount > balance) {
                    cout << "Insufficient funds! Current balance: $" << balance << endl;
                } else if(amount <= 0) {
                    cout << "Invalid withdrawal amount." << endl;
                } else {
                    balance -= amount;
                    cout << "$" << amount << " successfully withdrawn." << endl;
                }
                break;
            case 4:
                cout << "Thank you for using our ATM. Goodbye!" << endl;
                break;
            default:
                cout << "Invalid choice! Please select an option between 1 and 4." << endl;
        }
    } while(choice != 4);

    return 0;
}
