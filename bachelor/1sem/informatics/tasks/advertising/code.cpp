#include <iostream>
using namespace std;

// Store advertising information
struct Advertising {
    int views;           // Number of ad impressions
    double clickPercent; // Percentage of clicks
    double clickIncome;  // Average income per click
};

int main() {
    Advertising ad;

    // Enter advertising data
    cout << "Enter number of impressions: ";
    cin >> ad.views;

    cout << "Enter click percentage: ";
    cin >> ad.clickPercent;

    cout << "Enter average income per click: ";
    cin >> ad.clickIncome;

    // Calculate total advertising income
    double income = ad.views * (ad.clickPercent / 100.0) * ad.clickIncome;

    // Display the result
    cout << "Total income: " << income << endl;

    return 0;
}