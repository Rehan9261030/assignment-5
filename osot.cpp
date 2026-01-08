#include <iostream>
#include <vector>
#include <string>
#include <fstream>

using namespace std;

struct Order {
    int orderID;
    string customerName;
    int numItems;
    double pricePerItem;
};

void orderTrackerSystem() {
    vector<Order> orders;
    int totalOrders;

    cout << "\n--- Online Shopping Order Tracker ---" << endl;
    cout << "Enter total number of orders: ";
    cin >> totalOrders;

    for (int i = 0; i < totalOrders; i++) {
        Order ord;
        cout << "\nOrder " << i + 1 << ":" << endl;
        cout << "Order ID: ";
        cin >> ord.orderID;
        cin.ignore();
        cout << "Customer Name: ";
        getline(cin, ord.customerName);

        do {
            cout << "Number of items (Positive): ";
            cin >> ord.numItems;
            cout << "Price per item (Positive): ";
            cin >> ord.pricePerItem;
            if (ord.numItems <= 0 || ord.pricePerItem <= 0) {
                cout << "Invalid input. Please enter positive values." << endl;
            }
        } while (ord.numItems <= 0 || ord.pricePerItem <= 0);

        orders.push_back(ord);
    }

    ofstream outFile("priority_orders.txt");
    if (!outFile) {
        cerr << "Error: Could not open file!" << endl;
        return;
    }

    for (const auto& ord : orders) {
        double totalAmount = ord.numItems * ord.pricePerItem;

        if (totalAmount > 5000) {
            outFile << ord.orderID << " " << ord.customerName << " " << totalAmount << endl;
        }
    }
    outFile.close();

    cout << "\n--- Priority Orders (Total > 5000) ---" << endl;
    ifstream inFile("priority_orders.txt");
    if (!inFile) {
        cerr << "Error reading priority_orders.txt" << endl;
        return;
    }

    int id;
    string name;
    double total;
    while (inFile >> id >> name >> total) {
        cout << "Order ID: " << id << " | Customer: " << name << " | Total: " << total << endl;
    }
    inFile.close();
}

int main() {
    orderTrackerSystem();
    return 0;
}