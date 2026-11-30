#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

// Structure describing a car
struct Car {
    char brand[30];
    int serialNumber;
    char registrationNumber[15];
    int year;
};

// Create a binary file with cars
void createFile(const char* filename) {
    ofstream file(filename, ios::binary);

    if (!file) {
        cout << "Error opening file for writing!\n";
        return;
    }

    int n;
    cout << "Enter number of cars: ";
    cin >> n;

    Car car;

    for (int i = 0; i < n; i++) {
        cout << "\nCar " << i + 1 << ":\n";

        cout << "Brand: ";
        cin >> car.brand;

        cout << "Serial number: ";
        cin >> car.serialNumber;

        cout << "Registration number: ";
        cin >> car.registrationNumber;

        cout << "Year: ";
        cin >> car.year;

        file.write((char*)&car, sizeof(Car));

        if (!file) {
            cout << "Error writing to file!\n";
            file.close();
            return;
        }
    }

    file.close();
}

// Print all cars from the binary file
void printFile(const char* filename) {
    ifstream file(filename, ios::binary);

    if (!file) {
        cout << "Error opening file for reading!\n";
        return;
    }

    Car car;
    int index = 1;

    cout << "\n--- Cars in file ---\n";

    while (file.read((char*)&car, sizeof(Car))) {
        cout << "\nCar " << index++ << ":\n";
        cout << "Brand: " << car.brand << endl;
        cout << "Serial number: " << car.serialNumber << endl;
        cout << "Registration number: "
             << car.registrationNumber << endl;
        cout << "Year: " << car.year << endl;
    }

    if (!file.eof()) {
        cout << "Error reading file!\n";
    }

    file.close();
}

// Delete the first three cars
void deleteFirstThree(const char* filename) {
    ifstream file(filename, ios::binary);

    if (!file) {
        cout << "Error opening file for reading!\n";
        return;
    }

    ofstream temp("temp.dat", ios::binary);

    if (!temp) {
        cout << "Error creating temporary file!\n";
        file.close();
        return;
    }

    Car car;
    int count = 0;

    // Skip the first three cars
    while (file.read((char*)&car, sizeof(Car))) {
        count++;

        if (count > 3) {
            temp.write((char*)&car, sizeof(Car));

            if (!temp) {
                cout << "Error writing to temporary file!\n";
                file.close();
                temp.close();
                return;
            }
        }
    }

    if (!file.eof()) {
        cout << "Error reading file!\n";
    }

    file.close();
    temp.close();

    if (count < 3) {
        cout << "Warning: File contained fewer than three cars.\n";
    }

    // Replace the original file
    if (remove(filename) != 0) {
        cout << "Error deleting original file!\n";
        return;
    }

    if (rename("temp.dat", filename) != 0) {
        cout << "Error renaming temporary file!\n";
        return;
    }

    cout << "First three cars deleted successfully!\n";
}

// Find a car by its registration number
int findCar(const char* filename, const char* registration) {
    ifstream file(filename, ios::binary);

    if (!file) {
        cout << "Error opening file for searching!\n";
        return -1;
    }

    Car car;
    int index = 0;

    while (file.read((char*)&car, sizeof(Car))) {
        if (strcmp(car.registrationNumber, registration) == 0) {
            file.close();
            return index;
        }

        index++;
    }

    if (!file.eof()) {
        cout << "Error reading file!\n";
    }

    file.close();
    return -1;
}

// Add a new car after the specified car
void addCar(const char* filename, const char* registration) {
    // Find the position of the specified car
    int position = findCar(filename, registration);

    if (position == -1) {
        cout << "Car with this registration number not found!\n";
        return;
    }

    ifstream file(filename, ios::binary);

    if (!file) {
        cout << "Error opening file for reading!\n";
        return;
    }

    ofstream temp("temp.dat", ios::binary);

    if (!temp) {
        cout << "Error creating temporary file!\n";
        file.close();
        return;
    }

    Car car;
    Car newCar;
    int index = 0;

    cout << "\nEnter new car information:\n";

    cout << "Brand: ";
    cin >> newCar.brand;

    cout << "Serial number: ";
    cin >> newCar.serialNumber;

    cout << "Registration number: ";
    cin >> newCar.registrationNumber;

    cout << "Year: ";
    cin >> newCar.year;

    // Copy cars and insert the new car after the selected one
    while (file.read((char*)&car, sizeof(Car))) {
        temp.write((char*)&car, sizeof(Car));

        if (!temp) {
            cout << "Error writing to temporary file!\n";
            file.close();
            temp.close();
            return;
        }

        if (index == position) {
            temp.write((char*)&newCar, sizeof(Car));

            if (!temp) {
                cout << "Error writing new car!\n";
                file.close();
                temp.close();
                return;
            }
        }

        index++;
    }

    if (!file.eof()) {
        cout << "Error reading file!\n";
        file.close();
        temp.close();
        return;
    }

    file.close();
    temp.close();

    // Replace the original file
    if (remove(filename) != 0) {
        cout << "Error deleting original file!\n";
        return;
    }

    if (rename("temp.dat", filename) != 0) {
        cout << "Error renaming temporary file!\n";
        return;
    }

    cout << "New car added successfully!\n";
}

int main() {
    const char* filename = "cars.dat";

    // Create the initial file
    createFile(filename);

    // Display the original file
    cout << "\nOriginal file:";
    printFile(filename);

    // Delete the first three elements
    deleteFirstThree(filename);

    cout << "\nFile after deletion:";
    printFile(filename);

    // Search for a car by registration number
    char registration[15];

    cout << "\nEnter registration number of the car "
         << "after which to insert a new car: ";
    cin >> registration;

    // Insert a new car after the selected element
    addCar(filename, registration);

    // Display the final file
    cout << "\nFinal file:";
    printFile(filename);

    return 0;
}