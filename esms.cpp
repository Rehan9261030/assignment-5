#include <iostream>
#include <vector>
#include <string>
#include <fstream>

using namespace std;


struct Employee {
    int id;
    string name;
    double monthlySalary;
};

void employeeManagementSystem() {
    
    vector<Employee> employees;
    int numEmployees;
    double threshold;

    cout << "--- Employee Salary Management System ---" << endl;
    
  
    cout << "Enter the number of employees: ";
    cin >> numEmployees;

    for (int i = 0; i < numEmployees; i++) {
        Employee emp;
        cout << "\nEnter details for Employee " << i + 1 << ":" << endl;
        cout << "ID: ";
        cin >> emp.id;
        cin.ignore();
        cout << "Name: ";
        getline(cin, emp.name);
        cout << "Monthly Salary: ";
        cin >> emp.monthlySalary;
        
        employees.push_back(emp);
    }

    cout << "\nEnter yearly salary threshold to filter: ";
    cin >> threshold;

    ofstream outFile("high_salary.txt");
    if (!outFile) {
        cerr << "Error: Could not create file!" << endl;
        return;
    }

    for (const auto& emp : employees) {
      
        double yearlySalary = emp.monthlySalary * 12;
        
        if (yearlySalary > threshold) {
            outFile << emp.id << " " << emp.name << " " << yearlySalary << endl;
        }
    }
    outFile.close();

   
    cout << "\n--- Employees with Yearly Salary > " << threshold << " ---" << endl;
    ifstream inFile("high_salary.txt");
    if (!inFile) { 
        cerr << "Error: Could not open file for reading!" << endl;
        return;
    }

    int id;
    string name;
    double yearly;
    bool found = false;

    while (inFile >> id >> name >> yearly) {
        cout << "ID: " << id << " | Name: " << name << " | Yearly Salary: " << yearly << endl;
        found = true;
    }
    
    if (!found) cout << "No employees met the threshold." << endl;
    inFile.close();
}