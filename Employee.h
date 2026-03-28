#pragma once
#include <string>
using namespace std;
class Admin;
class Customer;

class Employee {
	string employeeName;
	int employeeID;
	string employeePass;
public:
    Employee();
    Employee(string name, int id, string pass);
    Employee(const Employee& obj);
	Employee& operator=(const Employee& obj);
	int getEmployeeID()const;
	string getEmployeePass() const;
	bool verifyPassword(string enteredPass);
	void addCustomer(Admin* admin, Customer* cust);
	void removeCustomer(Admin* admin, int customerID);
	void viewCustomers(Admin* admin);
	bool custIDExist(Admin* admin, int custID);
	~Employee();
};
