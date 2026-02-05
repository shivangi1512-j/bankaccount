#include <iostream>
using namespace std;

class BankAccount
{
protected:
    int AccountNumber;
    string AccountHolderName;

private:
    double Balance;

public:
    void setdetails(int accNo, string name, double balance)
    {
        AccountNumber = accNo;
        AccountHolderName = name;
        Balance = balance;
    }

    void deposit(double amount)
    {
        Balance += amount;
        cout << "Amount Deposited Successfully.\n";
    }

    virtual void withdraw(double amount)
    {
        if (amount <= Balance)
        {
            Balance -= amount;
            cout << "Withdrawal Successful.\n";
        }
        else
        {
            cout << "Your account does not have enough balance.\n";
        }
    }

    double getBalance() const
    {
        return Balance;
    }

    virtual void calculateInterest()
    {
        cout << "No interest for base account.\n";
    }

    void DisplayAccountInfo()
    {
        cout << "Account Number: " << AccountNumber << endl;
        cout << "Account Holder Name: " << AccountHolderName << endl;
        cout << "Balance: " << Balance << endl;
    }
};

// -------------- SAVINGS ACCOUNT --------------
class SavingsAccount : public BankAccount
{
private:
    double interestRate;

public:
    SavingsAccount(int accNo, string name, double balance, double rate)
        : BankAccount()
    {
        setdetails(accNo, name, balance);
        interestRate = rate;
    }

    virtual void calculateInterest()
    {
        double interest = getBalance() * interestRate / 100;
        cout << "Savings Account Interest: " << interest << endl;
    }
};

// -------------- CHECKING ACCOUNT --------------
class CheckingAccount : public BankAccount
{
private:
    double overdraftLimit;

public:
    CheckingAccount(int accNo, string name, double balance, double limit)
        : BankAccount()
    {
        setdetails(accNo, name, balance);
        overdraftLimit = limit;
    }

    void withdraw(double amount)
    {
        if (amount <= getBalance() + overdraftLimit)
        {
            cout << "Withdrawal Successful (Overdraft Allowed).\n";
        }
        else
        {
            cout << "Overdraft Limit Exceeded.\n";
        }
    }
};

// -------------- FIXED DEPOSIT ACCOUNT --------------
class FixedDepositAccount : public BankAccount
{
private:
    int term;

public:
    FixedDepositAccount(int accNo, string name, double balance, int t)
        : BankAccount()
    {
        setdetails(accNo, name, balance);
        term = t;
    }

    void calculateInterest()
    {
        double interestRate = 6.5;
        double interest = getBalance() * interestRate * term / 1200;
        cout << "Fixed Deposit Interest: " << interest << endl;
    }
};

// -------------- MAIN FUNCTION --------------
int main()
{
    int choice;
    BankAccount *account = nullptr;

    do
    {
        cout << "\n------ BANK ACCOUNT MENU ------";
        cout << "\n1. Savings Account";
        cout << "\n2. Checking Account";
        cout << "\n3. Fixed Deposit Account";
        cout << "\n4. Exit";
        cout << "\nEnter Choice: ";
        cin >> choice;

        if (choice == 4)
            break;

        int accNo;
        string name;
        double balance;

        cout << "Enter Account Number: ";
        cin >> accNo;
        cout << "Enter Account Holder Name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter Balance: ";
        cin >> balance;

        if (choice == 1)
        {
            double rate;
            cout << "Enter Interest Rate: ";
            cin >> rate;
            account = new SavingsAccount(accNo, name, balance, rate);
        }
        else if (choice == 2)
        {
            double limit;
            cout << "Enter Overdraft Limit: ";
            cin >> limit;
            account = new CheckingAccount(accNo, name, balance, limit);
        }
        else if (choice == 3)
        {
            int term;
            cout << "Enter Term (Months): ";
            cin >> term;
            account = new FixedDepositAccount(accNo, name, balance, term);
        }

        int option;
        do
        {
            cout << "\n------- Account Operations -------";
            cout << "\n1. Deposit";
            cout << "\n2. Withdraw";
            cout << "\n3. Calculate Interest";
            cout << "\n4. Display Account Info";
            cout << "\n5. Back";
            cout << "\nEnter Option: ";
            cin >> option;

            double Account;

            switch (option)
            {
            case 1:
                cout << "Enter Amount: ";
                cin >> Account;
                account->deposit(Account);
                break;

            case 2:
                cout << "Enter Amount: ";
                cin >> Account;
                account->withdraw(Account);
                break;

            case 3:
                account->calculateInterest();
                break;

            case 4:
                account->DisplayAccountInfo();
                break;

            case 5:
                cout << "Back" << endl;
                break;

            default:
                cout << "Invalid Option" << endl;
                break;
            }

        } while (option != 5);

        delete account;
        account = nullptr;

    } while (true);

    cout << "\nThank You For Using Bank System!" << endl;
}