#include <iostream>
#include <string>
#include <cstdlib>
#include "Admin.h" // This links all your other classes

using namespace std;

// ANSI Color Codes (Put these in "colors.h" and use #include "colors.h" if you prefer)
#define RESET "\033[0m"
#define RED "\033[31m"    // Errors
#define GREEN "\033[32m"  // Success messages
#define YELLOW "\033[33m" // Warnings / Prompts / Menus
#define BLUE "\033[34m"   // Headers / Titles
#define CYAN "\033[36m"   // Info / Tables

int main()
{
    Admin myAdmin("Hassan", 001, 5, "admin1234", 5);
    myAdmin.initializeData();
    int menuChoice;
    do
    {
        system("cls"); // Clear screen for main menu
        cout << "\n====================================\n";
        cout << "       WELCOME TO BANKING SYSTEM      \n";
        cout << "====================================\n";
        cout << YELLOW << "Choose your role:\n1. Admin\t\t2. Employee\n3. Customer\t\t4. Exit\nEnter your choice: " << RESET;
        cin >> menuChoice;
        while (cin.fail() || menuChoice < 1 || menuChoice > 4)
        {
            cin.clear();
            cin.ignore(100, '\n');
            cout << RED << "Invalid input! Enter again: " << RESET;
            cin >> menuChoice;
        }
        switch (menuChoice)
        {
        case 1:
        {
            system("cls");
            cout <<  "\n======== Login to Admin Panel ========\n";
            int loginID;
            string loginPass;
            do
            {
                cout << YELLOW << "Enter your credentials to login:\n";
                cout << "ID: " << RESET;
                cin >> loginID;
                while (cin.fail())
                {
                    cin.clear();
                    cin.ignore(100, '\n');
                    cout << RED << "Invalid input! Enter again: " << RESET;
                    cin >> loginID;
                }
                cout << YELLOW << "Password: " << RESET;
                cin.ignore();
                getline(cin, loginPass);
                while (loginPass.empty())
                {
                    cout << RED << "Password can't be empty! Please enter: " << RESET;
                    getline(cin, loginPass);
                }
                if (!myAdmin.login(loginID, loginPass))
                {
                    cout << RED << "\nInvalid credentials! Enter again!\n\n"
                        << RESET;
                }
            } while (!myAdmin.login(loginID, loginPass));

            int adminChoice;
            do
            {
                system("cls");
                cout << "\n==== Welcome to Admin (Manager) Panel ====\n";
                cout << YELLOW << "Select option to perform:\n1. Add Employee\t\t2. Remove Employee\n3. View Bank Statistics\t4. Logout\nEnter your choice: " << RESET;
                cin >> adminChoice;
                while (cin.fail() || adminChoice < 1 || adminChoice > 4)
                {
                    cin.clear();
                    cin.ignore(100, '\n');
                    cout << RED << "Invalid input! Enter again: " << RESET;
                    cin >> adminChoice;
                }
                switch (adminChoice)
                {
                case 1:
                {
                    system("cls");
                    string empName, empPass;
                    int empID;
                    cout << YELLOW << "Enter employee name: " << RESET;
                    cin.ignore();
                    getline(cin, empName);
                    while (empName.empty())
                    {
                        cout << RED << "Name cannot be empty! Please enter again: " << RESET;
                        getline(cin, empName);
                    }
                    cout << YELLOW << "Enter employee ID (Max 2 digits, 10-99): " << RESET;
                    cin >> empID;
                    while (cin.fail() || empID < 10 || empID > 99)
                    {
                        cin.clear();
                        cin.ignore(100, '\n');
                        cout << RED << "Invalid input! ID must be 10-99. Enter again: " << RESET;
                        cin >> empID;
                    }
                    cout << YELLOW << "Set employee Password: " << RESET;
                    cin.ignore();
                    getline(cin, empPass);
                    while (empPass.empty())
                    {
                        cout << RED << "Password cannot be empty! Please enter again: " << RESET;
                        getline(cin, empPass);
                    }
                    if (myAdmin.empidExist(empID))
                    {
                        cout << RED << "Can't add employee, ID already exists\n"
                            << RESET;
                    }
                    else
                    {
                        Employee newEmp(empName, empID, empPass);
                        myAdmin.addEmployee(newEmp);
                    }
                    system("pause");
                    break;
                }
                case 2:
                {
                    system("cls");
                    if (myAdmin.getEmployeeNo() == 0)
                    {
                        cout << RED << "Error: Employees = 0. Please Add first\n"
                            << RESET;
                        system("pause");
                        break;
                    }
                    int removeID;
                    cout << YELLOW << "Enter employee id to remove: " << RESET;
                    cin >> removeID;
                    while (cin.fail())
                    {
                        cin.clear();
                        cin.ignore(100, '\n');
                        cout << RED << "Invalid input! Try again: " << RESET;
                        cin >> removeID;
                    }
                    myAdmin.removeEmployee(removeID);
                    system("pause");
                    break;
                }
                case 3:
                {
                    system("cls");
                    myAdmin.viewBankStatistics();
                    system("pause");
                    break;
                }
                case 4:
                {
                    cout << GREEN << "\nLogging out...\n"
                        << RESET;
                    system("pause");
                    break;
                }
                }
            } while (adminChoice != 4);
            break;
        }
        case 2:
        {
            system("cls");
            if (myAdmin.getEmployeeNo() == 0)
            {
                cout << RED << "No employee available please add employee first\n"
                    << RESET;
                system("pause");
                break;
            }
            int loginID;
            string loginPass;
            cout << BLUE << "\n==== Login to Employee Panel ====\n"
                << RESET;
            cout << YELLOW << "Enter your Employee ID to login: " << RESET;
            cin >> loginID;
            while (cin.fail())
            {
                cin.clear();
                cin.ignore(100, '\n');
                cout << RED << "Invalid Input! Enter again: " << RESET;
                cin >> loginID;
            }
            cout << YELLOW << "Enter password: " << RESET;
            cin.ignore();
            getline(cin, loginPass);
            while (loginPass.empty())
            {
                cout << RED << "Password can't be empty! Please enter: " << RESET;
                getline(cin, loginPass);
            }
            Employee* currentEmp = myAdmin.getEmployee(loginID, loginPass);

            if (currentEmp != nullptr)
            {
                int employeeChoice;
                do
                {
                    system("cls");
                    cout<< "\n==== Welcome to Employee Panel ====\n";
                    cout << YELLOW << "Select option to perform:\n1. Add Customer\t\t2. Close Customer Account\n3. View Customer Details\t4. Logout\nEnter your choice: " << RESET;
                    cin >> employeeChoice;
                    while (cin.fail() || employeeChoice < 1 || employeeChoice > 4)
                    {
                        cin.clear();
                        cin.ignore(100, '\n');
                        cout << RED << "Invalid input! Enter again: " << RESET;
                        cin >> employeeChoice;
                    }
                    switch (employeeChoice)
                    {
                    case 1:
                    {
                        system("cls");
                        string custName, custPassword;
                        int custID;
                        cout << YELLOW << "Enter customer Name to add: " << RESET;
                        cin.ignore();
                        getline(cin, custName);
                        while (custName.empty())
                        {
                            cout << RED << "Name cannot be empty! Please enter again: " << RESET;
                            getline(cin, custName);
                        }
                        cout << YELLOW << "Enter customer ID to add (Max 4 digits): " << RESET;
                        cin >> custID;
                        while (cin.fail() || custID < 1000 || custID > 9999)
                        {
                            cin.clear();
                            cin.ignore(100, '\n');
                            cout << RED << "Invalid input! Enter 4 digits (1000 - 9999): " << RESET;
                            cin >> custID;
                        }
                        cout << YELLOW << "Set customer password: " << RESET;
                        cin.ignore();
                        getline(cin, custPassword);
                        while (custPassword.empty())
                        {
                            cout << RED << "Password can't be empty! Please enter: " << RESET;
                            getline(cin, custPassword);
                        }
                        if (currentEmp->custIDExist(&myAdmin, custID))
                        {
                            cout << RED << "Can't add Customer! ID already exists\n"
                                << RESET;
                        }
                        else
                        {
                            Customer newCust(custName, custID, custPassword);
                            currentEmp->addCustomer(&myAdmin, &newCust);
                        }
                        system("pause");
                        break;
                    }
                    case 2:
                    {
                        system("cls");
                        if (myAdmin.getCustomersNo() == 0)
                        {
                            cout << RED << "\nError: No Customer found! Please add customers first\n"
                                << RESET;
                            system("pause");
                            break;
                        }
                        int removeID;
                        cout << YELLOW << "Enter customer id to remove: " << RESET;
                        cin >> removeID;
                        while (cin.fail())
                        {
                            cin.clear();
                            cin.ignore(100, '\n');
                            cout << RED << "Invalid input! Enter again: " << RESET;
                            cin >> removeID;
                        }
                        currentEmp->removeCustomer(&myAdmin, removeID);
                        system("pause");
                        break;
                    }
                    case 3:
                    {
                        system("cls");
                        currentEmp->viewCustomers(&myAdmin);
                        system("pause");
                        break;
                    }
                    case 4:
                    {
                        cout << GREEN << "\nLogging out...\n"
                            << RESET;
                        system("pause");
                        break;
                    }
                    }
                } while (employeeChoice != 4);
            }
            else
            {
                cout <<  "\nInvalid Employee ID or Password!\n";
                system("pause");
            }
            break;
        }
        case 3:
        {
            system("cls");
            cout <<  "\n==== Login to Customer Panel ====\n";
            int loginID;
            string loginPass;
            cout << YELLOW << "Enter your details to login to your account:\n";
            cout << "Enter id: " << RESET;
            cin >> loginID;
            while (cin.fail())
            {
                cin.clear();
                cin.ignore(100, '\n');
                cout << RED << "Invalid input! Enter again: " << RESET;
                cin >> loginID;
            }
            cout << YELLOW << "Enter password: " << RESET;
            cin.ignore();
            getline(cin, loginPass);
            while (loginPass.empty())
            {
                cout << RED << "Password can't be empty! Please enter: " << RESET;
                getline(cin, loginPass);
            }
            Customer* currCustomer = myAdmin.getCustomer(loginID, loginPass);
            if (currCustomer != nullptr)
            {
                int customerChoice;
                do
                {
                    system("cls");
                    cout <<  "\n===== Welcome to Customer Panel =====\n";
                    cout << YELLOW << "1. View Account Details\t2. Deposit Cash\n3. Withdraw Cash\t4. Change Password\n5. Generate account receipt\t6. Log out\nEnter your choice: " << RESET;
                    cin >> customerChoice;
                    while (cin.fail() || customerChoice < 1 || customerChoice > 6)
                    {
                        cin.clear();
                        cin.ignore(100, '\n');
                        cout << RED << "Invalid Input! Enter again: " << RESET;
                        cin >> customerChoice;
                    }
                    switch (customerChoice)
                    {
                    case 1:
                    {
                        system("cls");
                        currCustomer->viewMyDetails();
                        system("pause");
                        break;
                    }
                    case 2:
                    {
                        system("cls");
                        cout << endl
                            << *currCustomer;
                        double deposit;
                        cout << YELLOW << "Enter amount to deposit: " << RESET;
                        cin >> deposit;
                        while (cin.fail() || deposit < 0)
                        {
                            cin.clear();
                            cin.ignore(100, '\n');
                            cout << RED << "Invalid input! Enter again: " << RESET;
                            cin >> deposit;
                        }
                        currCustomer->depositCash(deposit).viewMyDetails();
                        system("pause");
                        break;
                    }
                    case 3:
                    {
                        system("cls");
                        cout << endl
                            << *currCustomer;
                        double withdraw;
                        cout << YELLOW << "Enter amount to withdraw: " << RESET;
                        cin >> withdraw;
                        while (cin.fail() || withdraw < 0)
                        {
                            cin.clear();
                            cin.ignore(100, '\n');
                            cout << RED << "Invalid input! Enter again: " << RESET;
                            cin >> withdraw;
                        }
                        currCustomer->withdrawCash(withdraw).viewMyDetails();
                        system("pause");
                        break;
                    }
                    case 4:
                    {
                        system("cls");
                        cout << endl
                            << *currCustomer;
                        currCustomer->changePassword();
                        system("pause");
                        break;
                    }
                    case 5:
                    {
                        system("cls");
                        currCustomer->generateReceipt();
                        system("pause");
                        break;
                    }
                    case 6:
                    {
                        cout << GREEN << "\nLogging out...\n"
                            << RESET;
                        system("pause");
                        break;
                    }
                    }

                } while (customerChoice != 6);
            }
            else
            {
                cout << RED << "\nInvalid Credentials!\n"
                    << RESET;
                system("pause");
            }
            break;
        }
        case 4:
            cout << GREEN << "\nExit Successful.......\n" << RESET;
            break;
        }
    } while (menuChoice != 4);

    return 0;
}