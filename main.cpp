#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;

// this class holds all info about a single account
class BankAccount {
private:
    int accNumber;
    string holderName;
    string accType;   // savings or current
    double balance;
    string password;

public:
    // default constructor
    BankAccount() {
        accNumber = 0;
        balance = 0.0;
    }

    // parameterized constructor
    BankAccount(int num, string name, string type, double bal, string pass) {
        accNumber = num;
        holderName = name;
        accType = type;
        balance = bal;
        password = pass;
    }

    // getters
    int getAccNumber() { return accNumber; }
    string getName() { return holderName; }
    string getType() { return accType; }
    double getBalance() { return balance; }
    string getPassword() { return password; }

    // setters
    void setBalance(double b) { balance = b; }

    void deposit(double amount) {
        balance += amount;
    }

    bool withdraw(double amount) {
        if (amount > balance) {
            return false;  // not enough money
        }
        balance -= amount;
        return true;
    }

    void displayDetails() {
        cout << "\n----------------------------\n";
        cout << "Account Number : " << accNumber << endl;
        cout << "Account Holder : " << holderName << endl;
        cout << "Account Type   : " << accType << endl;
        cout << fixed << setprecision(2);
        cout << "Balance        : Rs. " << balance << endl;
        cout << "----------------------------\n";
    }

    // write to file
    void writeToFile(ofstream &fout) {
        fout << accNumber << "\n"
             << holderName << "\n"
             << accType << "\n"
             << balance << "\n"
             << password << "\n";
    }

    // read from file
    void readFromFile(ifstream &fin) {
        fin >> accNumber;
        fin.ignore();
        getline(fin, holderName);
        getline(fin, accType);
        fin >> balance;
        fin.ignore();
        getline(fin, password);
    }
};


// ---- utility functions ----

void saveAllAccounts(BankAccount accounts[], int count) {
    ofstream fout("accounts.dat");
    if (!fout) {
        cout << "Error saving data!\n";
        return;
    }
    fout << count << "\n";
    for (int i = 0; i < count; i++) {
        accounts[i].writeToFile(fout);
    }
    fout.close();
}

int loadAllAccounts(BankAccount accounts[]) {
    ifstream fin("accounts.dat");
    if (!fin) {
        return 0;  // file doesn't exist yet, first time running
    }
    int count = 0;
    fin >> count;
    fin.ignore();
    for (int i = 0; i < count; i++) {
        accounts[i].readFromFile(fin);
    }
    fin.close();
    return count;
}

// finds index of account by account number, returns -1 if not found
int findAccount(BankAccount accounts[], int count, int accNum) {
    for (int i = 0; i < count; i++) {
        if (accounts[i].getAccNumber() == accNum)
            return i;
    }
    return -1;
}

bool accNumberExists(BankAccount accounts[], int count, int accNum) {
    return findAccount(accounts, count, accNum) != -1;
}


// ---- menu functions ----

void createAccount(BankAccount accounts[], int &count) {
    if (count >= 100) {
        cout << "Sorry, maximum account limit reached.\n";
        return;
    }

    int accNum;
    string name, type, pass, confirmPass;
    double initialDeposit;

    cout << "\n=== Create New Account ===\n";

    cout << "Enter Account Number: ";
    cin >> accNum;

    if (accNumberExists(accounts, count, accNum)) {
        cout << "Account number already exists! Try a different one.\n";
        return;
    }

    cin.ignore();
    cout << "Enter Full Name: ";
    getline(cin, name);

    cout << "Account Type (Savings/Current): ";
    getline(cin, type);

    cout << "Initial Deposit Amount: Rs. ";
    cin >> initialDeposit;

    if (initialDeposit < 500) {
        cout << "Minimum initial deposit is Rs. 500\n";
        return;
    }

    cin.ignore();
    cout << "Set a Password for this account: ";
    getline(cin, pass);

    cout << "Confirm Password: ";
    getline(cin, confirmPass);

    if (pass != confirmPass) {
        cout << "Passwords do not match! Account not created.\n";
        return;
    }

    BankAccount newAcc(accNum, name, type, initialDeposit, pass);
    accounts[count] = newAcc;
    count++;

    saveAllAccounts(accounts, count);

    cout << "\nAccount created successfully!\n";
    cout << "Your Account Number is: " << accNum << "\n";
}

void depositMoney(BankAccount accounts[], int count) {
    int accNum;
    string pass;
    double amount;

    cout << "\n=== Deposit Money ===\n";
    cout << "Enter Account Number: ";
    cin >> accNum;

    int idx = findAccount(accounts, count, accNum);
    if (idx == -1) {
        cout << "Account not found.\n";
        return;
    }

    cin.ignore();
    cout << "Enter Password: ";
    getline(cin, pass);

    if (pass != accounts[idx].getPassword()) {
        cout << "Wrong password!\n";
        return;
    }

    cout << "Enter Amount to Deposit: Rs. ";
    cin >> amount;

    if (amount <= 0) {
        cout << "Invalid amount.\n";
        return;
    }

    accounts[idx].deposit(amount);
    saveAllAccounts(accounts, count);

    cout << fixed << setprecision(2);
    cout << "Rs. " << amount << " deposited successfully.\n";
    cout << "New Balance: Rs. " << accounts[idx].getBalance() << "\n";
}

void withdrawMoney(BankAccount accounts[], int count) {
    int accNum;
    string pass;
    double amount;

    cout << "\n=== Withdraw Money ===\n";
    cout << "Enter Account Number: ";
    cin >> accNum;

    int idx = findAccount(accounts, count, accNum);
    if (idx == -1) {
        cout << "Account not found.\n";
        return;
    }

    cin.ignore();
    cout << "Enter Password: ";
    getline(cin, pass);

    if (pass != accounts[idx].getPassword()) {
        cout << "Wrong password!\n";
        return;
    }

    cout << "Enter Amount to Withdraw: Rs. ";
    cin >> amount;

    if (amount <= 0) {
        cout << "Invalid amount entered.\n";
        return;
    }

    bool success = accounts[idx].withdraw(amount);
    if (!success) {
        cout << "Insufficient balance! Your current balance is Rs. ";
        cout << fixed << setprecision(2) << accounts[idx].getBalance() << "\n";
        return;
    }

    saveAllAccounts(accounts, count);

    cout << fixed << setprecision(2);
    cout << "Rs. " << amount << " withdrawn successfully.\n";
    cout << "Remaining Balance: Rs. " << accounts[idx].getBalance() << "\n";
}

void checkBalance(BankAccount accounts[], int count) {
    int accNum;
    string pass;

    cout << "\n=== Balance Enquiry ===\n";
    cout << "Enter Account Number: ";
    cin >> accNum;

    int idx = findAccount(accounts, count, accNum);
    if (idx == -1) {
        cout << "Account not found.\n";
        return;
    }

    cin.ignore();
    cout << "Enter Password: ";
    getline(cin, pass);

    if (pass != accounts[idx].getPassword()) {
        cout << "Incorrect password.\n";
        return;
    }

    cout << fixed << setprecision(2);
    cout << "\nCurrent Balance: Rs. " << accounts[idx].getBalance() << "\n";
}

void displayCustomerDetails(BankAccount accounts[], int count) {
    int accNum;
    string pass;

    cout << "\n=== Customer Details ===\n";
    cout << "Enter Account Number: ";
    cin >> accNum;

    int idx = findAccount(accounts, count, accNum);
    if (idx == -1) {
        cout << "Account not found.\n";
        return;
    }

    cin.ignore();
    cout << "Enter Password: ";
    getline(cin, pass);

    if (pass != accounts[idx].getPassword()) {
        cout << "Wrong password!\n";
        return;
    }

    accounts[idx].displayDetails();
}

// admin can view all accounts - needs admin password
void adminViewAll(BankAccount accounts[], int count) {
    string adminPass;
    cout << "\nEnter Admin Password: ";
    cin.ignore();
    getline(cin, adminPass);

    if (adminPass != "admin123") {
        cout << "Access Denied.\n";
        return;
    }

    if (count == 0) {
        cout << "No accounts found.\n";
        return;
    }

    cout << "\n====== All Accounts ======\n";
    for (int i = 0; i < count; i++) {
        accounts[i].displayDetails();
    }
    cout << "Total Accounts: " << count << "\n";
}


// ---- main ----

int main() {
    BankAccount accounts[100];
    int totalAccounts = 0;

    // load existing records from file
    totalAccounts = loadAllAccounts(accounts);

    int choice;

    cout << "\n*************************************\n";
    cout << "  Welcome to Angelina's Bank System  \n";
    cout << "*************************************\n";

    do {
        cout << "\n========= MAIN MENU =========\n";
        cout << "1. Create New Account\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Balance Enquiry\n";
        cout << "5. Display Customer Details\n";
        cout << "6. Admin - View All Accounts\n";
        cout << "7. Exit\n";
        cout << "=============================\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                createAccount(accounts, totalAccounts);
                break;
            case 2:
                depositMoney(accounts, totalAccounts);
                break;
            case 3:
                withdrawMoney(accounts, totalAccounts);
                break;
            case 4:
                checkBalance(accounts, totalAccounts);
                break;
            case 5:
                displayCustomerDetails(accounts, totalAccounts);
                break;
            case 6:
                adminViewAll(accounts, totalAccounts);
                break;
            case 7:
                cout << "\nThank you for using our banking system. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }

    } while (choice != 7);

    return 0;
}
