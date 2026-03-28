#pragma once
#include <string>
#include "Employee.h"
#include "Customer.h"

using namespace std;

class Admin {
	string adminName;
	int adminID;
	string adminPassword;
	Employee* bankStaff;
	int employeeCapacity;
	int currentEmployee;
	Customer* managedCustomers;
	int customerCapacity;
	int currentCustomers;
public:
	Admin();
	Admin(string n, int id, int empCapacity, string pass, int custCapacity);
	void addEmployee(const Employee& emp);
	void removeEmployee(int empID);
	Employee* getEmployee(int empID, string empPass);
	Customer* getCustomer(int custID, string custPass);
	bool empidExist(int empID);
	bool custidExist(int customerID);
	void adAddCustomer(Customer* cust);
	void adRemoveCustomer(int customerID);
	void adviewCustomers();
	int getCustomersNo() const;
	int getEmployeeNo() const;
	bool login(int enteredID, string enteredPass);
	void initializeData();
	void viewBankStatistics();
	void printToStream(ostream& os, bool useColors);
	~Admin();
};