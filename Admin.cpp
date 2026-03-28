#include "Admin.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <cstdlib>
#include "colors.h"

using namespace std;

Admin::Admin() : adminName(""), adminID(0), bankStaff(nullptr), managedCustomers(nullptr),
employeeCapacity(0), currentEmployee(0), customerCapacity(0), currentCustomers(0),
adminPassword("admin1234") {
}

Admin::Admin(string n, int id, int empCapacity, string pass, int custCapacity)
{
	adminName = n;
	adminID = id;

	employeeCapacity = empCapacity;
	currentEmployee = 0;
	bankStaff = new Employee[employeeCapacity];

	customerCapacity = custCapacity;
	currentCustomers = 0;
	managedCustomers = new Customer[customerCapacity];

	adminPassword = pass;
}

void Admin::addEmployee(const Employee& emp)
{
	if (currentEmployee == employeeCapacity)
	{
		employeeCapacity = (employeeCapacity == 0) ? 5 : employeeCapacity * 2;
		Employee* temp = new Employee[employeeCapacity];
		for (int i = 0; i < currentEmployee; i++)
		{
			temp[i] = bankStaff[i];
		}
		delete[] bankStaff;
		bankStaff = temp;
	}
	bankStaff[currentEmployee++] = emp;
	cout << GREEN << "Employee added successfully\n"
		<< RESET;
}

void Admin::removeEmployee(int empID)
{
	int foundIdx = -1;
	for (int i = 0; i < currentEmployee; i++)
	{
		if (empID == bankStaff[i].getEmployeeID())
		{
			foundIdx = i;
			break;
		}
	}
	if (foundIdx != -1)
	{
		for (int i = foundIdx; i < currentEmployee - 1; i++)
		{
			bankStaff[i] = bankStaff[i + 1];
		}
		currentEmployee--;
		cout << GREEN << "Employee removed Successfully\n"
			<< RESET;
	}
	else
	{
		cout << RED << "No employee found against this id: " << empID << RESET << endl;
	}
}

Employee* Admin::getEmployee(int empID, string empPass)
{
	for (int i = 0; i < currentEmployee; i++)
	{
		if (bankStaff[i].getEmployeeID() == empID && bankStaff[i].getEmployeePass() == empPass)
		{
			return &bankStaff[i];
		}
	}
	return nullptr;
}

Customer* Admin::getCustomer(int custID, string custPass)
{
	for (int i = 0; i < currentCustomers; i++)
	{
		if (managedCustomers[i].getCustomerID() == custID && managedCustomers[i].getCustomerPass() == custPass)
		{
			return &managedCustomers[i];
		}
	}
	return nullptr;
}

bool Admin::empidExist(int empID)
{
	for (int i = 0; i < currentEmployee; i++)
	{
		if (bankStaff[i].getEmployeeID() == empID)
		{
			return true;
		}
	}
	return false;
}

bool Admin::custidExist(int customerID)
{
	for (int i = 0; i < currentCustomers; i++)
	{
		if (managedCustomers[i].getCustomerID() == customerID)
		{
			return true;
		}
	}
	return false;
}

void Admin::adAddCustomer(Customer* cust)
{
	if (currentCustomers == customerCapacity)
	{
		customerCapacity = (customerCapacity == 0) ? 5 : customerCapacity * 2;
		Customer* temp = new Customer[customerCapacity];
		for (int i = 0; i < currentCustomers; i++)
		{
			*(temp + i) = *(managedCustomers + i);
		}
		delete[] managedCustomers;
		managedCustomers = temp;
	}
	managedCustomers[currentCustomers++] = *cust;
	cout << GREEN << "Customer added Successfully\n"
		<< RESET;

	cout << CYAN << "Now add Account info of customer\n"
		<< RESET;
	int accountNum;
	double accBal;
	cout << YELLOW << "Enter account number to add: " << RESET;
	cin >> accountNum;
	while (cin.fail() || accountNum < 1000 || accountNum > 9999)
	{
		cin.clear();
		cin.ignore(100, '\n');
		cout << RED << "Invalid Input! Enter again: " << RESET;
		cin >> accountNum;
	}
	cout << YELLOW << "Enter account initial balance: " << RESET;
	cin >> accBal;
	while (cin.fail() || accBal < 0)
	{
		cin.clear();
		cin.ignore(100, '\n');
		cout << RED << "Invalid input!Enter again: " << RESET;
		cin >> accBal;
	}
	Account* newAcc = new Account(accountNum, accBal);
	managedCustomers[currentCustomers - 1].setAccount(newAcc);
	cout << GREEN << "\nAccount created Successfully\n"
		<< RESET;
}

void Admin::adRemoveCustomer(int customerID)
{
	int foundIdx = -1;
	for (int i = 0; i < currentCustomers; i++)
	{
		if (managedCustomers[i].getCustomerID() == customerID)
		{
			foundIdx = i;
			break;
		}
	}
	if (foundIdx != -1)
	{
		for (int i = foundIdx; i < currentCustomers - 1; i++)
		{
			managedCustomers[i] = managedCustomers[i + 1];
		}
		currentCustomers--;
		cout << GREEN << "Customer removed Successfully! Account closed\n"
			<< RESET;
	}
	else
	{
		cout << RED << "No customer found against this id: " << customerID << RESET << endl;
	}
}

void Admin::adviewCustomers()
{
	if (currentCustomers == 0)
	{
		cout << RED << "\nNo customers to display.\n"
			<< RESET;
		return;
	}

	cout << CYAN << "\n==========================================================================\n";
	cout << "                           ALL CUSTOMER DETAILS                           \n";
	cout << "==========================================================================\n";

	cout << left << setw(8) << "S.No"
		<< setw(15) << "Customer ID"
		<< setw(20) << "Customer Name"
		<< setw(18) << "Account No."
		<< setw(15) << "Balance" << endl;
	cout << "--------------------------------------------------------------------------\n";

	for (int i = 0; i < currentCustomers; i++)
	{
		cout << left << setw(8) << (i + 1)
			<< setw(15) << managedCustomers[i].getCustomerID()
			<< setw(20) << managedCustomers[i].getCustomerName()
			<< setw(18) << managedCustomers[i].getAccount()->getAccountNum()
			<< "$" << fixed << setprecision(2) << managedCustomers[i].getAccount()->getAccountBal() << endl;
	}
	cout << "==========================================================================\n"
		<< RESET;
}

int Admin::getCustomersNo() const
{
	return currentCustomers;
}

int Admin::getEmployeeNo() const
{
	return currentEmployee;
}

bool Admin::login(int enteredID, string enteredPass)
{
	if (enteredID == adminID && adminPassword == enteredPass)
	{
		return true;
	}
	return false;
}

void Admin::initializeData()
{
	Employee emp1("Hassan", 33, "12341");
	Employee emp2("Husnain", 22, "12342");
	addEmployee(emp1);
	addEmployee(emp2);
	system("cls"); // Clear the initial setup messages

	Customer cust1("Ali", 1001, "1231");
	cust1.setAccount(new Account(1457, 20000));

	Customer cust2("Hasan", 1002, "1232");
	cust2.setAccount(new Account(3124, 100000));

	Customer cust3("Ahmed", 1003, "1233");
	cust3.setAccount(new Account(1932, 200000));

	managedCustomers[currentCustomers++] = cust1;
	managedCustomers[currentCustomers++] = cust2;
	managedCustomers[currentCustomers++] = cust3;
}

void Admin::viewBankStatistics()
{
	int outputChoice;
	cout << YELLOW << "Do you want to print report or see on console:\n1.Print on console\t2.Generate Report\n";
	cout << "Enter your choice: " << RESET;
	cin >> outputChoice;
	while (cin.fail() || outputChoice < 1 || outputChoice > 2)
	{
		cin.clear();
		cin.ignore(100, '\n');
		cout << RED << "Invalid input! Enter again: " << RESET;
		cin >> outputChoice;
	}
	if (outputChoice == 1)
	{
		printToStream(cout, true);
	}
	else if (outputChoice == 2)
	{
		ofstream outFile("BankStats.txt", ios::trunc);
		if (outFile.is_open())
		{
			printToStream(outFile, false);
			outFile.close();
			cout << GREEN << "\nReport successfully saved to BankStats.txt\n"
				<< RESET;
		}
		else
		{
			cout << RED << "Error opening file.\n"
				<< RESET;
		}
	}
}
void Admin::printToStream(ostream& os, bool useColors)
{
	if (currentCustomers == 0 && currentEmployee == 0)
	{
		if (useColors) os << RED;
		os << "Bank is completely empty!\n";
		if (useColors) os << RESET;
		return;
	}

	double totalMoney = 0.0;
	for (int i = 0; i < currentCustomers; i++)
	{
		totalMoney += managedCustomers[i].getAccount()->getAccountBal();
	}

	int highestBalIdx = 0;
	if (currentCustomers > 0)
	{
		for (int i = 1; i < currentCustomers; i++)
		{
			if (managedCustomers[i].getAccount()->getAccountBal() > managedCustomers[highestBalIdx].getAccount()->getAccountBal())
			{
				highestBalIdx = i;
			}
		}
	}

	if (useColors) os << CYAN;
	os << "\n========================================\n";
	os << "            BANK STATISTICS             \n";
	os << "========================================\n";
	os << "Total active employees : " << currentEmployee << endl;
	os << "Total active customers : " << currentCustomers << endl;
	os << "Total cash in vault    : $" << fixed << setprecision(2) << totalMoney << endl;
	os << "Total Accounts created : " << Account::getTotalAccounts() << endl;

	if (currentCustomers > 0)
	{
		os << "\n\t--- Top Client ---\n";
		os << "\tName    : " << managedCustomers[highestBalIdx].getCustomerName() << endl;
		os << "\tBalance : $" << managedCustomers[highestBalIdx].getAccount()->getAccountBal() << endl;
	}
	os << "========================================\n";
	if (useColors) os << RESET;
}

Admin::~Admin()
{
	delete[] bankStaff;
	delete[] managedCustomers;
}
// ...