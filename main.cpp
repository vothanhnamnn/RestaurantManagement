
#include "menu.h"
#include "table.h"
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

// Quan ly thuc don - Tuan 1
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
                    cout << "Khong tim thay mon an!\n";
                }
                else {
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
                    cout << "Khong tim thay mon an!\n";
                }
                else {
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
                mergeSort(temp, 0, (int)temp.size() - 1);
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

// Quan ly ban - Tuan 2
void tableManagement(vector<Table>& tables) {

    int choice;

    do {
        cout << "\n========== QUAN LY BAN ==========\n";
        cout << "1. Hien thi danh sach ban\n";
        cout << "2. Tim va ghep ban toi uu\n";
        cout << "3. Giai phong ban\n";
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

                cout << "\nPhuong an ghep ban toi uu:\n";

                for (int index : selected) {
                    cout << "Ban " << tables[index].id
                         << " - " << tables[index].capacity
                         << " ghe\n";

                    totalSeats += tables[index].capacity;
                }

                cout << "So khach: " << guests << endl;
                cout << "Tong so ghe: " << totalSeats << endl;
                cout << "So ghe du: "
                     << totalSeats - guests << endl;

                int confirm;

                cout << "Xac nhan (1-Co, 0-Khong): ";

                if (!inputNumber(confirm)) return;

                if (confirm == 1) {
                    occupyTables(tables, selected);
                    cout << "Nhan ban thanh cong!\n";
                }
                else {
                    cout << "Da huy chon ban!\n";
                }

                break;
            }

            case 3: {
                int id;

                cout << "Nhap ma ban can giai phong: ";

                if (!inputNumber(id)) return;

                if (releaseTable(tables, id)) {
                    cout << "Giai phong ban thanh cong!\n";
                }
                else {
                    cout << "Ban khong ton tai hoac dang trong!\n";
                }

                break;
            }

            case 0:
                break;

            default:
                cout << "Lua chon khong hop le!\n";
        }

    } while (choice != 0);
}

// Chuong trinh chinh
int main() {
    vector<Food> foods;
    vector<Table> tables;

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
        cout << "0. Thoat\n";
        cout << "====================================\n";
        cout << "Nhap lua chon: ";

        if (!inputNumber(choice)) break;

        switch (choice) {
            case 1:
                menuManagement(foods);
                break;

            case 2:
                tableManagement(tables);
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
