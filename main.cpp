
#include<iostream>
#include<string>
using namespace std;

struct ExpenseHead
{
    string name;
    double limit;
    double spent;
};

int main()
{
    ExpenseHead e1;
    ExpenseHead e2;

    e1.name = "Equipment";
    e1.limit = 40000;
    e1.spent = 30000;

    e2.name = "Software";
    e2.limit = 25000;
    e2.spent = 15000;

    cout << "Research Grant Expense Details" << endl;

    cout << "\nExpense Name: " << e1.name << endl;
    cout << "Expense Limit: " << e1.limit << endl;
    cout << "Amount Spent: " << e1.spent << endl;

    cout << "\nExpense Name: " << e2.name << endl;
    cout << "Expense Limit: " << e2.limit << endl;
    cout << "Amount Spent: " << e2.spent << endl;

    return 0;
}
