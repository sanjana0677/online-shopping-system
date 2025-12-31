#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>

using namespace std;

/* ===================== PRODUCT CLASS ===================== */

class Product {
public:
    int id;
    string name;
    double price;
    int stock;

    Product() {}
    Product(int i, string n, double p, int s) {
        id = i;
        name = n;
        price = p;
        stock = s;
    }
};

/* ===================== USER CLASS ===================== */

class User {
public:
    string username;
    string password;

    User() {}
    User(string u, string p) {
        username = u;
        password = p;
    }
};

/* ===================== SHOPPING CART ===================== */
/* map removed, using vector<pair<int,int>> */

class Cart {
    vector<pair<int, int>> items; // productID, quantity

public:
    void addItem(int pid, int qty) {
        for (int i = 0; i < items.size(); i++) {
            if (items[i].first == pid) {
                items[i].second += qty;
                return;
            }
        }
        items.push_back(make_pair(pid, qty));
    }

    void removeItem(int pid) {
        for (int i = 0; i < items.size(); i++) {
            if (items[i].first == pid) {
                items.erase(items.begin() + i);
                return;
            }
        }
    }

    bool isEmpty() const {
        return items.empty();
    }

    vector<pair<int, int>>& getItems() {
        return items;
    }

    void clear() {
        items.clear();
    }
};

/* ===================== STORE CLASS ===================== */

class Store {
    vector<Product> products;
    Cart cart;

public:
    Store() {
        loadProducts();
    }

    /* ---------- FILE HANDLING ---------- */
    void loadProducts() {
        ifstream file("products.txt");
        if (!file) {
            products.push_back(Product(1, "Laptop", 55000, 10));
            products.push_back(Product(2, "Smartphone", 25000, 15));
            products.push_back(Product(3, "Headphones", 3000, 20));
            saveProducts();
            return;
        }

        Product p;
        while (file >> p.id >> p.name >> p.price >> p.stock) {
            products.push_back(p);
        }
        file.close();
    }

    void saveProducts() {
        ofstream file("products.txt");
        for (int i = 0; i < products.size(); i++) {
            file << products[i].id << " "
                 << products[i].name << " "
                 << products[i].price << " "
                 << products[i].stock << endl;
        }
        file.close();
    }

    /* ---------- DISPLAY ---------- */
    void showProducts() {
        cout << "\n===== PRODUCT CATALOG =====\n";
        cout << left << setw(5) << "ID"
             << setw(15) << "Name"
             << setw(10) << "Price"
             << setw(10) << "Stock" << endl;

        for (int i = 0; i < products.size(); i++) {
            cout << setw(5) << products[i].id
                 << setw(15) << products[i].name
                 << setw(10) << products[i].price
                 << setw(10) << products[i].stock << endl;
        }
    }

    /* ---------- CART OPERATIONS ---------- */
    void addToCart() {
        int pid, qty;
        showProducts();

        cout << "\nEnter Product ID: ";
        cin >> pid;
        cout << "Enter Quantity: ";
        cin >> qty;

        for (int i = 0; i < products.size(); i++) {
            if (products[i].id == pid && products[i].stock >= qty) {
                cart.addItem(pid, qty);
                cout << "[+] Added to cart\n";
                return;
            }
        }
        cout << "[!] Invalid product or insufficient stock\n";
    }

    void viewCart() {
        if (cart.isEmpty()) {
            cout << "\nCart is empty\n";
            return;
        }

        double total = 0;
        cout << "\n===== YOUR CART =====\n";

        vector<pair<int, int>>& items = cart.getItems();

        for (int i = 0; i < items.size(); i++) {
            for (int j = 0; j < products.size(); j++) {
                if (products[j].id == items[i].first) {
                    double cost = products[j].price * items[i].second;
                    cout << products[j].name << " x "
                         << items[i].second << " = " << cost << endl;
                    total += cost;
                }
            }
        }
        cout << "Total Amount: " << total << endl;
    }

    /* ---------- ORDER ---------- */
    void placeOrder() {
        if (cart.isEmpty()) {
            cout << "\n[!] Cart is empty\n";
            return;
        }

        double total = 0;
        vector<pair<int, int>>& items = cart.getItems();

        for (int i = 0; i < items.size(); i++) {
            for (int j = 0; j < products.size(); j++) {
                if (products[j].id == items[i].first) {
                    products[j].stock -= items[i].second;
                    total += products[j].price * items[i].second;
                }
            }
        }

        saveProducts();
        cart.clear();

        cout << "\n===== ORDER PLACED SUCCESSFULLY =====\n";
        cout << "Total Amount Paid: " << total << endl;
    }
};

/* ===================== AUTHENTICATION ===================== */

bool login() {
    string u, p;
    cout << "\nUsername: ";
    cin >> u;
    cout << "Password: ";
    cin >> p;

    ifstream file("users.txt");
    string fu, fp;

    while (file >> fu >> fp) {
        if (fu == u && fp == p) {
            return true;
        }
    }
    return false;
}

void registerUser() {
    string u, p;
    cout << "\nChoose Username: ";
    cin >> u;
    cout << "Choose Password: ";
    cin >> p;

    ofstream file("users.txt", ios::app);
    file << u << " " << p << endl;
    file.close();

    cout << "[+] Registration successful\n";
}

/* ===================== MAIN ===================== */

int main() {
    Store store;
    int choice;

    while (true) {
        cout << "\n===== ONLINE SHOPPING SYSTEM =====\n";
        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "0. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1) {
            registerUser();
        }
        else if (choice == 2) {
            if (!login()) {
                cout << "[!] Login failed\n";
                continue;
            }

            int c;
            while (true) {
                cout << "\n===== USER MENU =====\n";
                cout << "1. View Products\n";
                cout << "2. Add to Cart\n";
                cout << "3. View Cart\n";
                cout << "4. Place Order\n";
                cout << "0. Logout\n";
                cout << "Choice: ";
                cin >> c;

                if (c == 1) store.showProducts();
                else if (c == 2) store.addToCart();
                else if (c == 3) store.viewCart();
                else if (c == 4) store.placeOrder();
                else if (c == 0) break;
                else cout << "[!] Invalid choice\n";
            }
        }
        else if (choice == 0) {
            cout << "Thank you for shopping!\n";
            break;
        }
        else {
            cout << "[!] Invalid choice\n";
        }
    }

    return 0;
}
