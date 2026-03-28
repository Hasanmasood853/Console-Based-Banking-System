#pragma once
#include <string>
#include <iostream>
#include "Account.h"

using namespace std;

class Customer {
	string customerName;
	int customerID;
	string customerPass;
	Account* myAccount;
public:
	Customer();
	Customer(string customerName, int customerID, string customerPass);
	Customer(const Customer& obj);
	Customer& operator=(const Customer& obj);
	~Customer();
	void setAccount(Account* acc);
	Account* getAccount();
	int getCustomerID() const;
	string getCustomerPass() const;
	string getCustomerName() const;
	bool verifyPassword(string enteredPass);
	friend ostream& operator<<(ostream& os, const Customer& cust);
	void viewMyDetails();
	Customer& depositCash(double amount);
	Customer& withdrawCash(double amount);
	void changePassword();
	void generateReceipt();
};