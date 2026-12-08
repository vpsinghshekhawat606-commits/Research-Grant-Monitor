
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

class Grant
{
private:
    const double sanctionedAmount;

public:
    Grant(double amount):sanctionedAmount(amount)
    {
       
    }

    double getAmount() const
    {
        return sanctionedAmount;
    }

    friend void audit(Grant &, class Project &);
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

    void addExpense(string name, double limit)
    {
        if (count >= 10)
        {
            cout << "Expense limit reached!" << endl;
            return;
        }

        expenses[count].name = name;
        expenses[count].limit = limit;
        expenses[count].spent = 0;

        count++;

        cout << name << " added successfully!" << endl;
    }

    void recordExpense(string name, double amount, Grant &g)
    {
        try
        {
            if (amount <= 0)
            {
                throw amount;
            }

            for (int i = 0; i < count; i++)
            {
                if (expenses[i].name == name)
                {
                    if (expenses[i].spent + amount >
                        expenses[i].limit)
                    {
                        throw 1;
                    }

                    if (getTotal() + amount >
                        g.getAmount())
                    {
                        throw 2;
                    }

                    expenses[i].spent += amount;

                    cout << "Expense recorded successfully!"
                         << endl;

                    return;
                }
            }

            cout << "Expense head not found!" << endl;
        }
        catch (double)
        {
            cout << "Invalid expense amount!" << endl;
        }
        catch (int error)
        {
            if (error == 1)
            {
                cout << "Expense head limit exceeded!" << endl;
            }
            else
            {
                cout << "Grant amount exceeded!" << endl;
            }
        }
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
        cout << "\nProject Name: " << projectName << endl;

        cout << "\nExpense Details\n";

        cout << left << setw(15) << "Name"
             << setw(15) << "Limit"
             << setw(15) << "Spent" << endl;

        for (int i = 0; i < count; i++)
        {
            cout << left << setw(15) << expenses[i].name
                 << setw(15) << expenses[i].limit
                 << setw(15) << expenses[i].spent
                 << endl;
        }

        cout << "\nTotal Amount Spent: "
             << getTotal() << endl;
    }

    friend void audit(Grant &, Project &);
};

void audit(Grant &g, Project &p)
{
    double total = p.getTotal();

    double remaining = g.sanctionedAmount - total;

    double percentage =
        (total / g.sanctionedAmount) * 100;

    cout << "\n========== AUDIT REPORT ==========" << endl;

    cout << "Project Name: " << p.projectName << endl;

    cout << "Sanctioned Amount: "
         << g.sanctionedAmount << endl;

    cout << "Total Spent: " << total << endl;

    cout << "Remaining Amount: " << remaining << endl;

    cout << fixed << setprecision(2);

    cout << "Utilisation: " << percentage << "%" << endl;

    cout << "\nExpense Head Status:\n";

    for (int i = 0; i < p.count; i++)
    {
        cout << p.expenses[i].name << " : ";

        if (p.expenses[i].spent > p.expenses[i].limit)
        {
            cout << "Overspending";
        }
        else
        {
            cout << "Within Limit";
        }

        cout << endl;
    }

    cout << "==================================" << endl;
}

int main()
{
    Grant g1(100000);
    Grant g2(150000);

    Project p1("AI Research");
    Project p2("Smart Agriculture");

    p1.addExpense("Equipment", 40000);
    p1.addExpense("Software", 25000);
    p1.addExpense("Travel", 15000);
    p1.addExpense("Other", 20000);

   
    p2.addExpense("Equipment", 60000);
    p2.addExpense("Software", 35000);
    p2.addExpense("Travel", 25000);
    p2.addExpense("Other", 30000);

    
    p1.recordExpense("Equipment", 30000, g1);
    p1.recordExpense("Software", 15000, g1);
    p1.recordExpense("Travel", 5000, g1);
    p1.recordExpense("Other", 10000, g1);

    
    p2.recordExpense("Equipment", 45000, g2);
    p2.recordExpense("Software", 20000, g2);
    p2.recordExpense("Travel", 10000, g2);
    p2.recordExpense("Other", 15000, g2);

    p1.showStatement();
    p2.showStatement();

   
    audit(g1, p1);
    audit(g2, p2);

    return 0;
}
