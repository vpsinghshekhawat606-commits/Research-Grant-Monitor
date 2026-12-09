
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

struct ExpenseHead
{
    string name;
    double limit;
    double spent;
};

class Project;

class Grant
{
private:
    const double sanctionedAmount;

public:
    Grant(double amount) : sanctionedAmount(amount)
    {
    }

    double getAmount() const
    {
        return sanctionedAmount;
    }

    friend void audit(Grant &, Project &);
};

class Project
{
private:
    string projectName;
    ExpenseHead expenses[10];
    int count;

public:
    Project(string name)
    {
        projectName = name;
        count = 0;
    }

    void inputDetails(Grant &g)
    {
        cout << "\nEnter number of expense heads (1-10): ";
        cin >> count;

        while (count < 1 || count > 10)
        {
            cout << "Enter a number between 1 and 10: ";
            cin >> count;
        }

        cin.ignore();

        for (int i = 0; i < count; i++)
        {
            cout << "\nEnter expense head name: ";
            getline(cin, expenses[i].name);

            cout << "Enter expense limit: ";
            cin >> expenses[i].limit;

            while (expenses[i].limit <= 0)
            {
                cout << "Enter a valid limit: ";
                cin >> expenses[i].limit;
            }

            expenses[i].spent = 0;

            cin.ignore();
        }

        // Recording expenses

        cout << "\nEnter actual expenses:\n";

        for (int i = 0; i < count; i++)
        {
            double amount;

            while (true)
            {
                cout << expenses[i].name << " spent amount: ";
                cin >> amount;

                try
                {
                    recordExpense(i, amount, g);
                    break;
                }
                catch (int error)
                {
                    if (error == 1)
                        cout << "Invalid amount!\n";

                    else if (error == 2)
                        cout << "Expense head limit exceeded!\n";

                    else
                        cout << "Grant amount exceeded!\n";

                    cout << "Please enter again.\n";
                }
            }
        }
    }

    void recordExpense(int index, double amount, Grant &g)
    {
        if (amount <= 0)
            throw 1;

        if (expenses[index].spent + amount > expenses[index].limit)
            throw 2;

        if (getTotal() + amount > g.getAmount())
            throw 3;

        expenses[index].spent += amount;

        cout << "Expense recorded successfully!\n";
    }

    double getTotal() const
    {
        double total = 0;

        for (int i = 0; i < count; i++)
        {
            total += expenses[i].spent;
        }

        return total;
    }

    void showStatement() const
    {
        cout << "\n========== PROJECT STATEMENT ==========\n";

        cout << "Project Name: " << projectName << endl;

        cout << left << setw(18) << "Expense Head"
             << setw(15) << "Limit"
             << setw(15) << "Spent" << endl;

        for (int i = 0; i < count; i++)
        {
            cout << left << setw(18) << expenses[i].name
                 << setw(15) << expenses[i].limit
                 << setw(15) << expenses[i].spent << endl;
        }

        cout << "\nTotal Spent: Rs. " << getTotal() << endl;
    }

    friend void audit(Grant &, Project &);
};

void audit(Grant &g, Project &p)
{
    double total = p.getTotal();

    double remaining = g.sanctionedAmount - total;

    double percentage = (total / g.sanctionedAmount) * 100;

    cout << "\n========== AUDIT REPORT ==========\n";

    cout << "Project Name: " << p.projectName << endl;

    cout << "Sanctioned Amount: Rs. "
         << g.sanctionedAmount << endl;

    cout << "Total Spent: Rs. " << total << endl;

    cout << "Remaining Amount: Rs. " << remaining << endl;

    cout << fixed << setprecision(2);

    cout << "Utilisation: " << percentage << "%\n";

    cout << "\nExpense Head Status:\n";

    for (int i = 0; i < p.count; i++)
    {
        cout << p.expenses[i].name << " : ";

        if (p.expenses[i].spent > p.expenses[i].limit)
            cout << "Overspending";
        else
            cout << "Within Limit";

        cout << endl;
    }

    cout << "==================================\n";
}

int main()
{
    string name1, name2;
    double amount1, amount2;

    cout << "===== RESEARCH GRANT MONITOR =====\n";

  

    cout << "\nEnter first project name: ";
    getline(cin, name1);

    cout << "Enter sanctioned grant amount: ";
    cin >> amount1;

    while (amount1 <= 0)
    {
        cout << "Enter valid grant amount: ";
        cin >> amount1;
    }

    Grant g1(amount1);
    Project p1(name1);

    p1.inputDetails(g1);

   

    cout << "\nEnter second project name: ";

    getline(cin >> ws, name2);

    cout << "Enter sanctioned grant amount: ";
    cin >> amount2;

    while (amount2 <= 0)
    {
        cout << "Enter valid grant amount: ";
        cin >> amount2;
    }

    Grant g2(amount2);
    Project p2(name2);

    p2.inputDetails(g2);

   
    p1.showStatement();
    p2.showStatement();

  

    audit(g1, p1);
    audit(g2, p2);

    return 0;
}
