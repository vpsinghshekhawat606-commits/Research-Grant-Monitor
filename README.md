# Research Grant Fund Utilisation Monitor

## Project Overview

The Research Grant Fund Utilisation Monitor is a C++ based console application developed to manage and monitor research project funds.

This project helps track the amount received for research projects and how the money is spent under different expense heads.

The system takes project details, grant amount, expense head names, limits and actual expenses from the user. It also generates an audit report showing total expenditure, remaining amount and grant utilisation percentage.

## Features

- Enter details of two research projects.
- Enter sanctioned grant amount.
- Add expense heads with their spending limits.
- Record expenses entered by the user.
- Prevent spending above individual expense limits.
- Prevent total spending above the sanctioned grant.
- Generate project expense statements.
- Calculate grant utilisation percentage.
- Generate audit reports.
- Handle invalid expenses using exception handling.

## OOPS Concepts Used

1. **Structure:** Used `ExpenseHead` to store expense name, limit and spent amount.
2. **Classes and Objects:** Used `Grant` and `Project` classes.
3. **Constructors:** Used constructors to initialize grant and project objects.
4. **Constant Data Member:** Used `const double sanctionedAmount` to store the fixed grant amount.
5. **Friend Function:** Used `audit()` to access private data of both classes.
6. **Const Member Functions:** Used `getAmount()`, `getTotal()` and `showStatement()`.
7. **Exception Handling:** Used `try`, `throw` and `catch` to handle invalid expenses and limit violations.
8. **Arrays:** Used an array of structures to store expense heads.

## Technologies Used

- Programming Language: C++
- IDE: Visual Studio Code
- Compiler: GCC (g++)
- Version Control: Git and GitHub

## Project Working

1. The user enters the names of two research projects.
2. The user enters the sanctioned grant amount for each project.
3. The user enters the number of expense heads and their limits.
4. The user enters the actual expenses for each head.
5. The system checks the expense limits and grant amount.
6. The system displays expense statements.
7. The friend function `audit()` generates the final audit report.

## How to Run

Compile the program:

```bash
g++ main.cpp -o main
```

Run the program:

```bash
./main
```

## Sample Output

```text
===== RESEARCH GRANT MONITOR =====

Enter first project name: AI Research
Enter sanctioned grant amount: 100000

Enter number of expense heads: 2

Enter expense head name: Equipment
Enter expense limit: 40000

Enter expense head name: Software
Enter expense limit: 30000

Enter actual expenses:

Equipment spent amount: 25000
Expense recorded successfully!

Software spent amount: 15000
Expense recorded successfully!

========== AUDIT REPORT ==========

Project Name: AI Research
Sanctioned Amount: Rs. 100000
Total Spent: Rs. 40000
Remaining Amount: Rs. 60000
Utilisation: 40.00%
```

## Project Information

- Project ID: P69
- Domain: College Administration
- Project Type: Console Based Application
- Difficulty Level: Medium
- Language: C++

## Author

Virendra Pratap Singh Shekhawat

B.Tech CSE – 3rd Semester
