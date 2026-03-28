#include "Customer.h"
#include "colors.h"
#include <iomanip>
#include <fstream>

using namespace std;

Customer::Customer() : customerName("unknown"), customerID(0), myAccount(nullptr), customerPass("cust1234") {};
Customer::Customer(string customerName, int customerID, string customerPass)
{
	this->customerName = customerName;
	if (customerID >= 1000 && customerID <= 9999)
	{
		this->customerID = customerID;
	}
	else
	{
		cout << RED << "Error: Customer ID must be 4 digits (1000 - 9999). Setting to default (1000).\n"
			<< RESET;
		this->customerID = 1000;
	}
	this->customerPass = customerPass;
	myAccount = new Account;
}
Customer::Customer(const Customer& obj)
{
	customerName = obj.customerName;
	customerID = obj.customerID;
	customerPass = obj.customerPass;
	myAccount = new Account;
}
Customer& Customer ::operator=(const Customer& obj)
{
	if (this == &obj)
	{
		return *this;
	}
	delete myAccount;
	customerName = obj.customerName;
	customerID = obj.customerID;
	customerPass = obj.customerPass;
	if (obj.myAccount != nullptr)
	{
		myAccount = new Account(*(obj.myAccount));
	}
	else
	{
		myAccount = nullptr;
	}
	return *this;
}
Customer::~Customer()
{
	delete myAccount;
}
void Customer::setAccount(Account* acc)
{
	delete myAccount;
	myAccount = acc;
}

Account* Customer::getAccount()
{
	return myAccount;
}
int Customer::getCustomerID() const
{
	return customerID;
}
string Customer::getCustomerPass() const
{
	return customerPass;
}

string Customer::getCustomerName() const
{
	return customerName;
}
bool Customer:: verifyPassword(string enteredPass)
{
	if (enteredPass == customerPass)
	{
		return true;
	}
	return false;
}
void Customer::viewMyDetails()
{
	cout << CYAN << "\n==========================================================================\n";
	cout << "                           ACCOUNT DETAILS                           \n";
	cout << "==========================================================================\n";

	cout << left
		<< setw(15) << "ID"
		<< setw(20) << "Name"
		<< setw(18) << "Account No."
		<< setw(15) << "Balance" << endl;
	cout << "--------------------------------------------------------------------------\n";

	cout << left << setw(15) << customerID
		<< setw(20) << customerName
		<< setw(18) << myAccount->getAccountNum()
		<< "$" << fixed << setprecision(2) << myAccount->getAccountBal() << endl;
	cout << "==========================================================================\n"
		<< RESET;
}

Customer& Customer::depositCash(double amount)
{
	double newBalance = myAccount->getAccountBal() + amount;
	myAccount->setBalance(newBalance);
	cout << GREEN << "\n$ " << amount << " deposited successfully\n"
		<< RESET;
	return *this;
}


Customer& Customer::withdrawCash(double amount)
{
	if (amount <= myAccount->getAccountBal())
	{
		double newBalance = myAccount->getAccountBal() - amount;
		myAccount->setBalance(newBalance);
		cout << GREEN << "\n$ " << amount << " withdrawn successfully\n";
		cout << "Remaining Balance $ " << myAccount->getAccountBal() << RESET << endl;
	}
	else
	{
		cout << RED << "\nInsufficient Balance!\n"
			<< RESET;
	}
	return *this;
}

void Customer::changePassword()
{
	string newPass, confirmPass;
	cin.ignore(100, '\n');

	do
	{
		cout << YELLOW << "Enter new Password: " << RESET;
		getline(cin, newPass);
		while (newPass.empty())
		{
			cout << RED << "Password can't be empty! Please enter: " << RESET;
			getline(cin, newPass);
		}

		cout << YELLOW << "Confirm new Password: " << RESET;
		getline(cin, confirmPass);
		while (confirmPass.empty())
		{
			cout << RED << "Password can't be empty! Please enter: " << RESET;
			getline(cin, confirmPass);
		}

		if (newPass != confirmPass)
		{
			cout << RED << "Error: Password & Confirm Password are not the same. Try again.\n\n"
				<< RESET;
		}

	} while (newPass != confirmPass);

	customerPass = newPass;
	cout << GREEN << "\nPassword successfully updated!\n"
		<< RESET;
}

void Customer::generateReceipt()
{
	ofstream out("receipt.txt", ios::trunc);
	if (out.is_open())
	{
		out << "\n==========================================================================\n";
		out << "                           ACCOUNT DETAILS                           \n";
		out << "==========================================================================\n";

		out << left
			<< setw(15) << "ID"
			<< setw(20) << "Name"
			<< setw(18) << "Account No."
			<< setw(15) << "Balance" << endl;
		out << "--------------------------------------------------------------------------\n";

		out << left << setw(15) << customerID
			<< setw(20) << customerName
			<< setw(18) << myAccount->getAccountNum()
			<< "$" << fixed << setprecision(2) << myAccount->getAccountBal() << endl;
		out << "==========================================================================\n";
		out.close();
		cout << GREEN << "Report Successfully Generated to receipt.txt.....\n"
			<< RESET;
	}
	else
	{
		cout << RED << "Unable to access file\n"
			<< RESET;
	}
}
//Friend Function
ostream &operator<<(ostream &os, const Customer &cust)
{
	os << CYAN << "ID: " << cust.customerID << " | Name: " << cust.customerName << RESET << endl;
	return os;
}
// ...