
#ifndef ORDER_H
#define ORDER_H

#include "menu.h"
#include "table.h"

// Thong tin mot mon da goi
struct OrderItem {
    int foodId;
    string foodName;
    int price;
    int quantity;
};

// Thong tin don hang
struct Order {
    int id;
    vector<int> tableIds;
    vector<OrderItem> items;
    bool paid;
};

// Tao don hang
int createOrder(vector<Order>& orders,
                const vector<Table>& tables,
                const vector<int>& selected);

// Tim don hang chua thanh toan
int findOrder(const vector<Order>& orders, int id);

// Hien thi danh sach don hang
void showOrders(const vector<Order>& orders);

// Them va huy mon
bool addFood(Order& order,
             const vector<Food>& foods,
             int foodId, int quantity);

bool removeFood(Order& order, int foodId);

// Tinh tien va hien thi hoa don
long long calculateTotal(const Order& order);
void showOrder(const Order& order);

// Luu hoa don va thanh toan
bool saveBill(const Order& order);

bool checkout(Order& order,
              vector<Table>& tables);

#endif
