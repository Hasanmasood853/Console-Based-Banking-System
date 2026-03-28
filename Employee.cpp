#include <iomanip>
#include "Account.h"
#include "Customer.h"
#include "Employee.h"
#include "Admin.h"
#include "colors.h"
using namespace std;

Employee::Employee() : employeeName("unknown"), employeeID(0),
employeePass("unknown") {};
Employee::Employee(string name, int id, string pass)
{
    employeeName = name;
    if (id >= 10 && id <= 99)
    {
        employeeID = id;
    }
    else
    {
        cout << RED << "Error: Employee ID must be 2 digits \n"
            << RESET;
        employeeID = 10;
    }
    employeePass = pass;
}

Employee::Employee(const Employee& obj)
{
    employeeName = obj.employeeName;
    employeeID = obj.employeeID;
    employeePass = obj.employeePass;
}

Employee& Employee:: operator=(const Employee& obj)
{
    if (this == &obj)
    {
        return *this;
    }
    employeeName = obj.employeeName;
    employeeID = obj.employeeID;
    employeePass = obj.employeePass;
    return *this;
}
int Employee:: getEmployeeID() const
{
    return employeeID;
}
string Employee::getEmployeePass() const
{
    return employeePass;
}
bool Employee::verifyPassword(string enteredPass)
{
    if (enteredPass == employeePass)
    {
        return true;
    }
    return false;
}
void Employee::addCustomer(Admin* admin, Customer* cust)
{
    admin->adAddCustomer(cust);
}
void Employee::removeCustomer(Admin* admin, int customerID)
{
    admin->adRemoveCustomer(customerID);
}
void Employee::viewCustomers(Admin* admin)
{
    admin->adviewCustomers();
}
bool Employee::custIDExist(Admin* admin, int custID)
{
    return admin->custidExist(custID);
}

Employee::~Employee() {}