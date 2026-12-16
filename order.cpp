
#include "order.h"
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <ctime>

// Tao don hang moi
int createOrder(vector<Order>& orders,
                const vector<Table>& tables,
                const vector<int>& selected) {
    Order order;

    order.id = (int)orders.size() + 1;
    order.paid = false;

    for (int index : selected) {
        order.tableIds.push_back(tables[index].id);
    }

    orders.push_back(order);

    return order.id;
}

// Tim don hang chua thanh toan
int findOrder(const vector<Order>& orders, int id) {
    for (int i = 0; i < (int)orders.size(); i++) {
        if (orders[i].id == id && !orders[i].paid) {
            return i;
        }
    }

    return -1;
}

// Hien thi danh sach don hang
void showOrders(const vector<Order>& orders) {
    cout << "\n========== DON HANG ==========\n";

    bool found = false;

    for (const Order& order : orders) {
        if (order.paid) continue;

        found = true;

        cout << "Ma don: " << order.id << " | Ban: ";

        for (int id : order.tableIds) {
            cout << id << " ";
        }

        cout << "| Tong tien: "
             << calculateTotal(order)
             << " VND\n";
    }

    if (!found) {
        cout << "Khong co don hang dang phuc vu!\n";
    }
}

// Them mon vao don hang
bool addFood(Order& order,
             const vector<Food>& foods,
             int foodId, int quantity) {

    if (order.paid || quantity <= 0) {
        return false;
    }

    int pos = linearSearch(foods, foodId);

    if (pos == -1) return false;

    // Neu mon da ton tai thi tang so luong
    for (OrderItem& item : order.items) {
        if (item.foodId == foodId) {
            item.quantity += quantity;
            return true;
        }
    }

    // Neu chua co thi them mon moi
    OrderItem item;

    item.foodId = foods[pos].id;
    item.foodName = foods[pos].name;
    item.price = foods[pos].price;
    item.quantity = quantity;

    order.items.push_back(item);

    return true;
}

// Huy mon trong don hang
bool removeFood(Order& order, int foodId) {
    if (order.paid) return false;

    for (auto it = order.items.begin();
         it != order.items.end(); it++) {

        if (it->foodId == foodId) {
            order.items.erase(it);
            return true;
        }
    }

    return false;
}

// Tinh tong tien
long long calculateTotal(const Order& order) {
    long long total = 0;

    for (const OrderItem& item : order.items) {
        total += 1LL * item.price * item.quantity;
    }

    return total;
}

// Hien thi chi tiet don hang
void showOrder(const Order& order) {
    cout << "\n========== HOA DON ==========\n";
    cout << "Ma don: " << order.id << endl;
    cout << "Ban: ";

    for (int id : order.tableIds) {
        cout << id << " ";
    }

    cout << "\n";

    cout << left
         << setw(6) << "ID"
         << setw(18) << "Ten mon"
         << setw(8) << "SL"
         << setw(12) << "Don gia"
         << setw(15) << "Thanh tien"
         << endl;

    cout << string(59, '-') << endl;

    for (const OrderItem& item : order.items) {
        cout << left
             << setw(6) << item.foodId
             << setw(18) << item.foodName
             << setw(8) << item.quantity
             << setw(12) << item.price
             << setw(15)
             << 1LL * item.price * item.quantity
             << endl;
    }

    cout << string(59, '-') << endl;

    cout << "Tong tien: "
         << calculateTotal(order)
         << " VND\n";
}

// Luu hoa don vao file
bool saveBill(const Order& order) {
    ofstream file("data/bills.txt", ios::app);

    if (!file.is_open()) {
        return false;
    }

    time_t now = time(nullptr);

    file << "\n========== HOA DON ==========\n";
    file << "Thoi gian: " << ctime(&now);
    file << "Ma don: " << order.id << endl;
    file << "Ban: ";

    for (int id : order.tableIds) {
        file << id << " ";
    }

    file << endl;

    for (const OrderItem& item : order.items) {
        file << item.foodId << ";"
             << item.foodName << ";"
             << item.price << ";"
             << item.quantity << ";"
             << 1LL * item.price * item.quantity
             << endl;
    }

    file << "Tong tien: "
         << calculateTotal(order)
         << " VND\n";

    file << "=============================\n";

    file.close();

    return !file.fail();
}

// Thanh toan va giai phong ban
bool checkout(Order& order,
              vector<Table>& tables) {

    if (order.paid || order.items.empty()) {
        return false;
    }

    if (!saveBill(order)) {
        return false;
    }

    // Giai phong toan bo ban cua don hang
    for (int id : order.tableIds) {
        releaseTable(tables, id);
    }

    order.paid = true;

    return true;
}
