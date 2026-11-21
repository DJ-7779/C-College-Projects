
#include <iostream>
#include <stdexcept>
#include <string>
using namespace std;

// Base custom exception class
class BankException : public exception
{
protected:
    string message;

public:
    BankException(string msg)
    {
        message = msg;
    }

    const char* what() const noexcept override
    {
        return message.c_str();
    }
};

// Derived exception class
class InsufficientFundsException : public BankException
{
public:
    InsufficientFundsException()
        : BankException("Error: Insufficient balance for withdrawal.")
    {
    }
};

// Another derived exception class
class InvalidAmountException : public BankException
{
public:
    InvalidAmountException()
        : BankException("Error: Amount must be greater than zero.")
    {
    }
};

// Bank Account class
class BankAccount
{
private:
    string name;
    double balance;

public:
    BankAccount(string n, double b)
    {
        name = n;
        balance = b;
    }

    void deposit(double amount)
    {
        if (amount <= 0)
            throw InvalidAmountException();

        balance += amount;
    }

    void withdraw(double amount)
    {
        if (amount <= 0)
            throw InvalidAmountException();

        if (amount > balance)
            throw InsufficientFundsException();

        balance -= amount;
    }

    void display()
    {
        cout << "Account Holder: " << name << endl;
        cout << "Balance: Rs. " << balance << endl;
    }
};

int main()
{
    string name;
    double balance, depositAmount, withdrawAmount;

    cout << "Enter Account Holder Name: ";
    getline(cin, name);

    cout << "Enter Initial Balance: ";
    cin >> balance;

    if (balance < 0)
    {
        cout << "Initial balance cannot be negative." << endl;
        return 0;
    }

    BankAccount account(name, balance);

    cout << "\nInitial Account Details:" << endl;
    account.display();

    cout << "\nEnter Deposit Amount: ";
    cin >> depositAmount;

    cout << "Enter Withdrawal Amount: ";
    cin >> withdrawAmount;

    try
    {
        cout << "\nDepositing Rs. " << depositAmount << "..." << endl;
        account.deposit(depositAmount);

        cout << "Withdrawing Rs. " << withdrawAmount << "..." << endl;
        account.withdraw(withdrawAmount);
    }
    catch (const InsufficientFundsException& e)
    {
        cout << e.what() << endl;
    }
    catch (const InvalidAmountException& e)
    {
        cout << e.what() << endl;
    }
    catch (const BankException& e)
    {
        cout << "Bank Exception: " << e.what() << endl;
    }
    catch (const exception& e)
    {
        cout << "General Exception: " << e.what() << endl;
    }

    cout << "\nFinal Account Details:" << endl;
    account.display();

    return 0;
}
