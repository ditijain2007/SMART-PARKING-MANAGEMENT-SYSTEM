#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int totalSlots = 20;
int parkedVehicles = 0;
int totalCollection = 0;

void vehicleEntry() {
    string name, vehicleNo, type;
    int hours, charge = 0;

    if (parkedVehicles >= totalSlots) {
        cout << "\nParking Full!\n";
        return;
    }

    cin.ignore();
    cout << "\nEnter customer name: ";
    getline(cin, name);

    cout << "Enter vehicle number: ";
    getline(cin, vehicleNo);

    cout << "Enter vehicle type (Bike/Car): ";
    getline(cin, type);

    cout << "Enter parking hours: ";
    cin >> hours;

    if (type == "Bike" || type == "bike")
        charge = hours * 20;
    else if (type == "Car" || type == "car")
        charge = hours * 50;
    else
        charge = hours * 30;

    parkedVehicles++;
    totalCollection += charge;

    ofstream file("parking_records_.txt", ios::app);
    file << name << "|" << vehicleNo << "|" << type << "|" << hours << "|" << charge << endl;
    file.close();

    cout << "\nVehicle parked successfully!";
    cout << "\nParking Charge: Rs. " << charge << endl;
    cout << "Available Slots: " << totalSlots - parkedVehicles << endl;
}

void viewRecords() {
    ifstream file("parking_records_.txt");
    string name, vehicleNo, type, hours, charge;

    cout << "\n===== PARKING RECORDS =====\n";

    while (getline(file, name, '|')) {
        getline(file, vehicleNo, '|');
        getline(file, type, '|');
        getline(file, hours, '|');
        getline(file, charge);

        cout << "\nCustomer Name: " << name;
        cout << "\nVehicle Number: " << vehicleNo;
        cout << "\nVehicle Type: " << type;
        cout << "\nHours: " << hours;
        cout << "\nCharge: Rs. " << charge;
        cout << "\n---------------------------";
    }

    file.close();
}

void showStatus() {
    cout << "\n===== PARKING STATUS =====\n";
    cout << "Total Slots: " << totalSlots << endl;
    cout << "Parked Vehicles: " << parkedVehicles << endl;
    cout << "Available Slots: " << totalSlots - parkedVehicles << endl;
    cout << "Total Collection: Rs. " << totalCollection << endl;
}

void searchVehicle() {
    ifstream file("parking_records_.txt");
    string name, vehicleNo, type, hours, charge;
    string searchNo;
    bool found = false;

    cin.ignore();
    cout << "\nEnter vehicle number to search: ";
    getline(cin, searchNo);

    while (getline(file, name, '|')) {
        getline(file, vehicleNo, '|');
        getline(file, type, '|');
        getline(file, hours, '|');
        getline(file, charge);

        if (vehicleNo == searchNo) {
            cout << "\nVehicle Found!";
            cout << "\nCustomer Name: " << name;
            cout << "\nVehicle Number: " << vehicleNo;
            cout << "\nVehicle Type: " << type;
            cout << "\nHours: " << hours;
            cout << "\nCharge: Rs. " << charge << endl;
            found = true;
        }
    }

    if (!found)
        cout << "\nVehicle not found.\n";

    file.close();
}

int main() {
    int choice;

    do {
        cout << "\n\n===== SMART PARKING MANAGEMENT SYSTEM =====\n";
        cout << "1. Vehicle Entry\n";
        cout << "2. View Parking Records\n";
        cout << "3. Search Vehicle\n";
        cout << "4. Show Parking Status\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                vehicleEntry();
                break;
            case 2:
                viewRecords();
                break;
            case 3:
                searchVehicle();
                break;
            case 4:
                showStatus();
                break;
            case 5:
                cout << "\nThank you for using Smart Parking System!\n";
                break;
            default:
                cout << "\nInvalid choice. Try again.\n";
        }

    } while (choice != 5);

    return 0;
}