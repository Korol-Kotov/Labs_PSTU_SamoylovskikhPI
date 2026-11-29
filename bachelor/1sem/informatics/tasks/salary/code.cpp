#include <iostream>
#include <string>
using namespace std;

// Store employee information
struct Employee {
    string fullName; // Employee's full name
    int workedDays;  // Number of days worked
    double dailyPay; // Payment for one day
    double bonus;    // Additional bonus
};

int main() {
    Employee employee;

    // Enter employee's full name
    cout << "Enter full name: ";
    getline(cin, employee.fullName);

    // Enter number of days worked
    cout << "Enter worked days: ";
    cin >> employee.workedDays;

    // Enter daily payment
    cout << "Enter daily payment: ";
    cin >> employee.dailyPay;

    // Enter employee's bonus
    cout << "Enter bonus: ";
    cin >> employee.bonus;

    // Calculate total salary
    double salary = employee.workedDays * employee.dailyPay + employee.bonus;

    // Display employee information
    cout << "\nEmployee: " << employee.fullName << endl;
    cout << "Total salary: " << salary << endl;

    return 0;
}