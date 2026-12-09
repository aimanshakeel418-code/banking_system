#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>
#include <limits>
using namespace std;
class Customer
{
public:
    int id;
    string name, phone;
};
class Account
{
public:
    int number, customerId;
    double balance;
};
class Transaction
{
public:
    string details;
};
vector<Customer> customers;
vector<Account> accounts;
vector<Transaction> transactions;
int nextCustomerId = 1;
int nextAccountNumber = 1001;
int findAccount(int number)
{
    for (int i = 0; i < accounts.size(); i++)
    {
        if (accounts[i].number == number)
            return i;
    }
    return -1;
}
void addTransaction(string details)
{
    Transaction t;
    t.details = details;
    transactions.push_back(t);
}
void saveData()
{
    ofstream cf("customers.txt");
    for (Customer c : customers)
        cf << c.id << "|" << c.name << "|" << c.phone << endl;
    ofstream af("accounts.txt");
    af << fixed << setprecision(2);
    for (Account a : accounts)
        af << a.number << "|" << a.customerId << "|" << a.balance << endl;
    ofstream tf("transactions.txt");
    for (Transaction t : transactions)
        tf << t.details << endl;
}
void loadData()
{
    string line;
    ifstream cf("customers.txt");
    while (getline(cf, line))
    {
        size_t x = line.find('|');
        size_t y = line.find('|', x + 1);
        if (x == string::npos || y == string::npos)
            continue;
        Customer c;
        c.id = stoi(line.substr(0, x));
        c.name = line.substr(x + 1, y - x - 1);
        c.phone = line.substr(y + 1);
        customers.push_back(c);
        if (c.id >= nextCustomerId)
            nextCustomerId = c.id + 1;
    }
    ifstream af("accounts.txt");
    while (getline(af, line))
    {
        size_t x = line.find('|');
        size_t y = line.find('|', x + 1);
        if (x == string::npos || y == string::npos)
            continue;
        Account a;
        a.number = stoi(line.substr(0, x));
        a.customerId = stoi(line.substr(x + 1, y - x - 1));
        a.balance = stod(line.substr(y + 1));
        accounts.push_back(a);
        if (a.number >= nextAccountNumber)
            nextAccountNumber = a.number + 1;
    }
    ifstream tf("transactions.txt");
    while (getline(tf, line))
    {
        Transaction t;
        t.details = line;
        transactions.push_back(t);
    }
}
void createAccount()
{
    Customer c;
    Account a;
    c.id = nextCustomerId++;
    cout << "Enter customer name: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, c.name);
    cout << "Enter phone number: ";
    cin >> c.phone;
    cout << "Enter opening balance: ";
    cin >> a.balance;
    if (a.balance < 0)
    {
        cout << "Balance cannot be negative!\n";
        return;
    }
    a.number = nextAccountNumber++;
    a.customerId = c.id;
    customers.push_back(c);
    accounts.push_back(a);
    addTransaction("Account created: " + to_string(a.number));
    saveData();
    cout << "\nAccount created successfully!\n";
    cout << "Customer ID: " << c.id << endl;
    cout << "Account Number: " << a.number << endl;
}
void viewAccount()
{
    int number;
    cout << "Enter account number: ";
    cin >> number;
    int index = findAccount(number);
    if (index == -1)
    {
        cout << "Account not found!\n";
        return;
    }
    Account a = accounts[index];
    cout << fixed << setprecision(2);
    cout << "\nAccount Number: " << a.number << endl;
    cout << "Balance: " << a.balance << endl;
    for (Customer c : customers)
    {
        if (c.id == a.customerId)
        {
            cout << "Customer Name: " << c.name << endl;
            cout << "Phone: " << c.phone << endl;
            break;
        }
    }
}
void deposit()
{
    int number;
    double amount;
    cout << "Enter account number: ";
    cin >> number;
    int index = findAccount(number);
    if (index == -1)
    {
        cout << "Account not found!\n";
        return;
    }
    cout << "Enter deposit amount: ";
    cin >> amount;
    if (amount <= 0)
    {
        cout << "Amount must be positive!\n";
        return;
    }
    accounts[index].balance += amount;
    addTransaction("Deposit " + to_string(amount) + " to account " + to_string(number));
    saveData();
    cout << fixed << setprecision(2);
    cout << "Deposit successful!\n";
    cout << "New balance: " << accounts[index].balance << endl;
}
void withdraw()
{
    int number;
    double amount;
    cout << "Enter account number: ";
    cin >> number;
    int index = findAccount(number);
    if (index == -1)
    {
        cout << "Account not found!\n";
        return;
    }
    cout << "Enter withdrawal amount: ";
    cin >> amount;
    if (amount <= 0)
    {
        cout << "Amount must be positive!\n";
    }
    else if (amount > accounts[index].balance)
    {
        cout << "Insufficient balance!\n";
    }
    else
    {
        accounts[index].balance -= amount;
        addTransaction("Withdrawal " + to_string(amount) + " from account " + to_string(number));
        saveData();
        cout << fixed << setprecision(2);
        cout << "Withdrawal successful!\n";
        cout << "Remaining balance: " << accounts[index].balance << endl;
    }
}
void transferMoney()
{
    int sender, receiver;
    double amount;
    cout << "Enter sender account number: ";
    cin >> sender;
    cout << "Enter receiver account number: ";
    cin >> receiver;
    int s = findAccount(sender);
    int r = findAccount(receiver);
    if (s == -1 || r == -1)
    {
        cout << "Account not found!\n";
        return;
    }
    if (s == r)
    {
        cout << "Use two different accounts!\n";
        return;
    }
    cout << "Enter transfer amount: ";
    cin >> amount;
    if (amount <= 0)
    {
        cout << "Amount must be positive!\n";
    }
    else if (amount > accounts[s].balance)
    {
        cout << "Insufficient balance!\n";
    }
    else
    {
        accounts[s].balance -= amount;
        accounts[r].balance += amount;
        addTransaction("Transfer " + to_string(amount) + " from " + to_string(sender) + " to " + to_string(receiver));
        saveData();
        cout << "Transfer successful!\n";
    }
}
void transactionHistory()
{
    cout << "\n===== Recent Transactions =====\n";
    if (transactions.empty())
    {
        cout << "No transactions available.\n";
        return;
    }
    int start = transactions.size() - 5;
    if (start < 0)
        start = 0;
    for (int i = start; i < transactions.size(); i++)
        cout << transactions[i].details << endl;
}
int main()
{
    loadData();
    int choice;
    do
    {
        cout << "\n===== BANKING SYSTEM =====\n";
        cout << "1. Create Customer / Account\n";
        cout << "2. View Account Details\n";
        cout << "3. Deposit Money\n";
        cout << "4. Withdraw Money\n";
        cout << "5. Transfer Money\n";
        cout << "6. Transaction History\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        switch (choice)
        {
            case 1:
                createAccount();
                break;
            case 2:
                viewAccount();
                break;
            case 3:
                deposit();
                break;
            case 4:
                withdraw();
                break;
            case 5:
                transferMoney();
                break;
            case 6:
                transactionHistory();
                break;
            case 0:
                saveData();
                cout << "Data saved. Thank you!\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    }
    while (choice != 0);
    return 0;
}