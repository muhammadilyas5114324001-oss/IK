#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Account {
private:
    int accountNo;
    string name;
    float balance;

public:
    void createAccount() {
        cout << "\nEnter Account Number: ";
        cin >> accountNo;

        cin.ignore();

        cout << "Enter Customer Name: ";
        getline(cin, name);

        cout << "Enter Initial Balance: ";
        cin >> balance;

        saveToFile();

        cout << "\n✅ Account Created Successfully!\n";
    }

    void showAccount() {
        cout << "\n========== ACCOUNT DETAILS ==========";
        cout << "\nAccount Number : " << accountNo;
        cout << "\nCustomer Name  : " << name;
        cout << "\nBalance        : Rs. " << balance;
        cout << "\n=====================================\n";
    }

    void deposit() {
        float amount;

        cout << "\nEnter Deposit Amount: ";
        cin >> amount;

        if(amount <= 0) {
            cout << "Invalid Amount!\n";
            return;
        }

        balance += amount;

        cout << "\n✅ Deposit Successful!";
        cout << "\nUpdated Balance: Rs. " << balance << endl;
    }

    void withdraw() {
        float amount;

        cout << "\nEnter Withdraw Amount: ";
        cin >> amount;

        if(amount > balance) {
            cout << "\n❌ Insufficient Balance!\n";
        }
        else {
            balance -= amount;

            cout << "\n✅ Withdrawal Successful!";
            cout << "\nRemaining Balance: Rs. " << balance << endl;
        }
    }

    void saveToFile() {
        ofstream file("accounts.txt", ios::app);

        file << accountNo << endl;
        file << name << endl;
        file << balance << endl;

        file.close();
    }

    void readFromFile() {
        ifstream file("accounts.txt");

        if(!file) {
            cout << "\nNo Account Records Found!\n";
            return;
        }

        cout << "\n======= ALL ACCOUNTS =======\n";

        while(file >> accountNo) {
            file.ignore();
            getline(file, name);
            file >> balance;

            cout << "\nAccount No : " << accountNo;
            cout << "\nName       : " << name;
            cout << "\nBalance    : Rs. " << balance;
            cout << "\n----------------------------\n";
        }

        file.close();
    }
};


class Bank {
private:
    Account acc;

public:
    void login() {
        string username;
        string password;

        cout << "\n========== BANK LOGIN ==========";

        cout << "\nUsername: ";
        cin >> username;

        cout << "Password: ";
        cin >> password;

        if(username == "admin" && password == "1234") {
            cout << "\n✅ Login Successful!\n";
            menu();
        }
        else {
            cout << "\n❌ Invalid Username or Password!\n";
        }
    }

    void menu() {
        int choice;

        while(true) {
            cout << "\n\n=========== BANK MANAGEMENT SYSTEM ===========\n";
            cout << "1. Create Account\n";
            cout << "2. Show Current Account\n";
            cout << "3. Deposit Money\n";
            cout << "4. Withdraw Money\n";
            cout << "5. Show All Saved Accounts\n";
            cout << "6. Exit\n";
            cout << "==============================================\n";

            cout << "Enter Choice: ";
            cin >> choice;

            switch(choice) {

            case 1:
                acc.createAccount();
                break;

            case 2:
                acc.showAccount();
                break;

            case 3:
                acc.deposit();
                break;

            case 4:
                acc.withdraw();
                break;

            case 5:
                acc.readFromFile();
                break;

            case 6:
                cout << "\nThank You for Using Bank System!\n";
                return;

            default:
                cout << "\n❌ Invalid Choice! Try Again.\n";
            }
        }
    }
};


int main() {

    Bank bank;

    cout << "\n====================================";
    cout << "\n   WELCOME TO BANK MANAGEMENT SYSTEM";
    cout << "\n====================================\n";

    bank.login();

    return 0;
}
