
#include "menu.h"
#include <sstream>

using namespace std;

void showMainMenu() {
    cout << "\n====================================\n";
    cout << "       QUAN LY NHA HANG\n";
    cout << "====================================\n";
    cout << "1. Hien thi thuc don\n";
    cout << "2. Tim kiem Linear Search\n";
    cout << "3. Tim kiem Binary Search\n";
    cout << "4. Sap xep Bubble Sort\n";
    cout << "5. Sap xep Merge Sort\n";
    cout << "0. Thoat\n";
    cout << "====================================\n";
    cout << "Nhap lua chon: ";
}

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

int main() {
    vector<Food> foods;

    if (!loadMenu(foods)) {
        cout << "Khong co du lieu thuc don!\n";
        return 1;
    }

    vector<Food> sortedById = foods;
    sortById(sortedById);

    cout << "Da tai " << foods.size()
         << " mon an thanh cong!\n";

    int choice;

    do {
        showMainMenu();

        if (!inputNumber(choice)) break;

        switch (choice) {
            case 1: {
                showMenu(foods);
                break;
            }

            case 2: {
                int id;

                cout << "Nhap ma mon: ";

                if (!inputNumber(id)) return 0;

                int pos = linearSearch(foods, id);

                if (pos == -1) {
                    cout << "Khong tim thay mon an!\n";
                }
                else {
                    cout << "Tim thay mon an!\n";
                    showFood(foods[pos]);
                }

                break;
            }

            case 3: {
                int id;

                cout << "Nhap ma mon: ";

                if (!inputNumber(id)) return 0;

                int pos = binarySearch(sortedById, id);

                if (pos == -1) {
                    cout << "Khong tim thay mon an!\n";
                }
                else {
                    cout << "Tim thay mon an!\n";
                    showFood(sortedById[pos]);
                }

                break;
            }

            case 4: {
                vector<Food> temp = foods;

                bubbleSort(temp);

                cout << "\nKet qua Bubble Sort:\n";
                showMenu(temp);

                break;
            }

            case 5: {
                vector<Food> temp = foods;

                mergeSort(temp, 0, (int)temp.size() - 1);

                cout << "\nKet qua Merge Sort:\n";
                showMenu(temp);

                break;
            }

            case 0: {
                cout << "Tam biet!\n";
                break;
            }

            default: {
                cout << "Lua chon khong hop le!\n";
            }
        }

    } while (choice != 0);

    return 0;
}
