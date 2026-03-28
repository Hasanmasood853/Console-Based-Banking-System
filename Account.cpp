#include "Account.h"
#include "colors.h"
#include <iostream>

using namespace std;

// Paste Account definitions here
Account::Account() : accountNumber(1000), balance(1.0) {
	totalAccounts++;
}
Account::Account(int accNum, double bal)
{
	if (accNum >= 1000 && accNum <= 9999)
	{
		accountNumber = accNum;
	}
	else
	{
		cout << RED << "Error: Account number must be 4 digits (1000 - 9999). Setting to default (1000).\n"
			<< RESET;
		accountNumber = 1000;
	}

	if (bal > 0)
	{
		balance = bal;
	}
	else
	{
		cout << RED << "Error: Balance must be greater than 0. Setting to default (1.0).\n"
			<< RESET;
		balance = 1.0;
	}
	totalAccounts++;
}
Account::Account(const Account& obj)
{
	accountNumber = obj.accountNumber;
	balance = obj.balance;
}
Account& Account::operator=(const Account& obj)
{
	if (this == &obj)
	{
		return *this;
	}

	accountNumber = obj.accountNumber;
	balance = obj.balance;

	return *this;
}

Account::~Account() {}
int Account::getAccountNum() const
{
	return accountNumber;
}
double Account::getAccountBal() const
{
	return balance;
}
void Account::setBalance(double b)
{
	balance = b;
}
int Account::getTotalAccounts()
{
	return totalAccounts;
}
int Account::totalAccounts = 0;