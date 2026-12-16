
#include "menu.h"
#include "table.h"
#include "order.h"
#include <sstream>

using namespace std;

// Kiem tra du lieu nhap
bool inputNumber(int& number) {
    string line;

    while (getline(cin, line)) {
        stringstream ss(line);
        char extra;

        if ((ss >> number) && !(ss >> extra)) {
            return true;
        }

        cout << "Vui long nhap so nguyen: ";
    }

    return false;
}

// ==================================
// QUAN LY THUC DON
// ==================================

void menuManagement(const vector<Food>& foods) {
    vector<Food> sortedById = foods;
    sortById(sortedById);

    int choice;

    do {
        cout << "\n========== QUAN LY THUC DON ==========\n";
        cout << "1. Hien thi thuc don\n";
        cout << "2. Tim kiem Linear Search\n";
        cout << "3. Tim kiem Binary Search\n";
        cout << "4. Sap xep Bubble Sort\n";
        cout << "5. Sap xep Merge Sort\n";
        cout << "0. Quay lai\n";
        cout << "Nhap lua chon: ";

        if (!inputNumber(choice)) return;

        switch (choice) {
            case 1:
                showMenu(foods);
                break;

            case 2: {
                int id;

                cout << "Nhap ma mon: ";
                if (!inputNumber(id)) return;

                int pos = linearSearch(foods, id);

                if (pos == -1) {
                    cout << "Khong tim thay mon!\n";
                } else {
                    showFood(foods[pos]);
                }

                break;
            }

            case 3: {
                int id;

                cout << "Nhap ma mon: ";
                if (!inputNumber(id)) return;

                int pos = binarySearch(sortedById, id);

                if (pos == -1) {
                    cout << "Khong tim thay mon!\n";
                } else {
                    showFood(sortedById[pos]);
                }

                break;
            }

            case 4: {
                vector<Food> temp = foods;
                bubbleSort(temp);
                showMenu(temp);
                break;
            }

            case 5: {
                vector<Food> temp = foods;

                mergeSort(
                    temp, 0, (int)temp.size() - 1
                );

                showMenu(temp);
                break;
            }

            case 0:
                break;

            default:
                cout << "Lua chon khong hop le!\n";
        }

    } while (choice != 0);
}

// ==================================
// QUAN LY BAN
// ==================================

void tableManagement(vector<Table>& tables,
                     vector<Order>& orders) {

    int choice;

    do {
        cout << "\n========== QUAN LY BAN ==========\n";
        cout << "1. Hien thi danh sach ban\n";
        cout << "2. Tim va ghep ban toi uu\n";
        cout << "3. Huy nhan ban khi chua goi mon\n";
        cout << "0. Quay lai\n";
        cout << "Nhap lua chon: ";

        if (!inputNumber(choice)) return;

        switch (choice) {

            case 1:
                showTables(tables);
                break;

            case 2: {
                int guests;

                cout << "Nhap so luong khach: ";

                if (!inputNumber(guests)) return;

                if (guests <= 0) {
                    cout << "So khach khong hop le!\n";
                    break;
                }

                vector<int> selected =
                    findBestTables(tables, guests);

                if (selected.empty()) {
                    cout << "Khong du ban cho khach!\n";
                    break;
                }

                int totalSeats = 0;

                cout << "\nPhuong an ghep ban:\n";

                for (int index : selected) {
                    cout << "Ban "
                         << tables[index].id
                         << " - "
                         << tables[index].capacity
                         << " ghe\n";

                    totalSeats += tables[index].capacity;
                }

                cout << "So khach: " << guests << endl;

                cout << "Tong so ghe: "
                     << totalSeats << endl;

                cout << "So ghe du: "
                     << totalSeats - guests << endl;

                int confirm;

                cout << "Xac nhan (1-Co, 0-Khong): ";

                if (!inputNumber(confirm)) return;

                if (confirm == 1) {
                    int id = createOrder(
                        orders, tables, selected
                    );

                    occupyTables(tables, selected);

                    cout << "Nhan ban thanh cong!\n";
                    cout << "Ma don hang: " << id << endl;
                } else {
                    cout << "Da huy chon ban!\n";
                }

                break;
            }

            case 3: {
                showOrders(orders);

                int id;

                cout << "Nhap ma don can huy: ";

                if (!inputNumber(id)) return;

                int pos = findOrder(orders, id);

                if (pos == -1) {
                    cout << "Khong tim thay don!\n";
                    break;
                }

                if (!orders[pos].items.empty()) {
                    cout << "Don da goi mon, "
                         << "khong the huy nhan ban!\n";
                    break;
                }

                for (int tableId : orders[pos].tableIds) {
                    releaseTable(tables, tableId);
                }

                // Dong don hang da huy
                orders[pos].paid = true;

                cout << "Da huy nhan ban!\n";

                break;
            }

            case 0:
                break;

            default:
                cout << "Lua chon khong hop le!\n";
        }

    } while (choice != 0);
}

// ==================================
// QUAN LY GOI MON
// ==================================

void orderManagement(vector<Order>& orders,
                     const vector<Food>& foods) {

    int choice;

    do {
        cout << "\n========== QUAN LY GOI MON ==========\n";
        cout << "1. Xem danh sach don hang\n";
        cout << "2. Them mon\n";
        cout << "3. Huy mon\n";
        cout << "4. Xem chi tiet don hang\n";
        cout << "0. Quay lai\n";
        cout << "Nhap lua chon: ";

        if (!inputNumber(choice)) return;

        if (choice == 0) return;

        if (choice == 1) {
            showOrders(orders);
            continue;
        }

        if (choice < 2 || choice > 4) {
            cout << "Lua chon khong hop le!\n";
            continue;
        }

        showOrders(orders);

        int id;

        cout << "Nhap ma don hang: ";

        if (!inputNumber(id)) return;

        int pos = findOrder(orders, id);

        if (pos == -1) {
            cout << "Khong tim thay don hang!\n";
            continue;
        }

        Order& order = orders[pos];

        switch (choice) {

            case 2: {
                showMenu(foods);

                int foodId, quantity;

                cout << "Nhap ma mon: ";
                if (!inputNumber(foodId)) return;

                cout << "Nhap so luong: ";
                if (!inputNumber(quantity)) return;

                if (addFood(order, foods,
                            foodId, quantity)) {
                    cout << "Them mon thanh cong!\n";
                } else {
                    cout << "Ma mon hoac so luong sai!\n";
                }

                break;
            }

            case 3: {
                showOrder(order);

                int foodId;

                cout << "Nhap ma mon can huy: ";

                if (!inputNumber(foodId)) return;

                if (removeFood(order, foodId)) {
                    cout << "Huy mon thanh cong!\n";
                } else {
                    cout << "Khong tim thay mon!\n";
                }

                break;
            }

            case 4:
                showOrder(order);
                break;
        }

    } while (choice != 0);
}

// ==================================
// THANH TOAN
// ==================================

void paymentManagement(vector<Order>& orders,
                       vector<Table>& tables) {

    showOrders(orders);

    int id;

    cout << "Nhap ma don can thanh toan: ";

    if (!inputNumber(id)) return;

    int pos = findOrder(orders, id);

    if (pos == -1) {
        cout << "Khong tim thay don hang!\n";
        return;
    }

    if (orders[pos].items.empty()) {
        cout << "Don hang chua co mon an!\n";
        return;
    }

    showOrder(orders[pos]);

    int confirm;

    cout << "Xac nhan thanh toan (1-Co, 0-Khong): ";

    if (!inputNumber(confirm)) return;

    if (confirm == 1) {
        if (checkout(orders[pos], tables)) {
            cout << "Thanh toan thanh cong!\n";
            cout << "Da luu hoa don!\n";
            cout << "Da giai phong ban!\n";
        } else {
            cout << "Thanh toan that bai!\n";
        }
    } else {
        cout << "Da huy thanh toan!\n";
    }
}

// ==================================
// CHUONG TRINH CHINH
// ==================================

int main() {
    vector<Food> foods;
    vector<Table> tables;
    vector<Order> orders;

    if (!loadMenu(foods)) {
        cout << "Khong co du lieu thuc don!\n";
        return 1;
    }

    if (!loadTables(tables)) {
        cout << "Khong co du lieu ban!\n";
        return 1;
    }

    cout << "Da tai " << foods.size()
         << " mon an thanh cong!\n";

    cout << "Da tai " << tables.size()
         << " ban thanh cong!\n";

    int choice;

    do {
        cout << "\n====================================\n";
        cout << "       QUAN LY NHA HANG\n";
        cout << "====================================\n";
        cout << "1. Quan ly thuc don\n";
        cout << "2. Quan ly ban\n";
        cout << "3. Quan ly goi mon\n";
        cout << "4. Thanh toan\n";
        cout << "0. Thoat\n";
        cout << "====================================\n";
        cout << "Nhap lua chon: ";

        if (!inputNumber(choice)) break;

        switch (choice) {
            case 1:
                menuManagement(foods);
                break;

            case 2:
                tableManagement(tables, orders);
                break;

            case 3:
                orderManagement(orders, foods);
                break;

            case 4:
                paymentManagement(orders, tables);
                break;

            case 0:
                cout << "Tam biet!\n";
                break;

            default:
                cout << "Lua chon khong hop le!\n";
        }

    } while (choice != 0);

    return 0;
}
