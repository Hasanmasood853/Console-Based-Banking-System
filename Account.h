#pragma once

class Account {
    int accountNumber;
    double balance;
    static int totalAccounts;
public:
    Account();
    Account(int accNum, double bal);
    Account(const Account& obj);
    Account& operator=(const Account& obj);
    ~Account();

    int getAccountNum() const;
    double getAccountBal() const;
    void setBalance(double b);
    static int getTotalAccounts();
};
