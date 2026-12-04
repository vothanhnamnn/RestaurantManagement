
#include "menu.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>

// Doc du lieu tu file
bool loadMenu(vector<Food>& foods) {
    ifstream file("data/menu.txt");

    if (!file.is_open()) {
        cout << "Khong mo duoc file menu.txt\n";
        return false;
    }

    foods.clear();
    string line;

    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string id, name, price;

        if (!getline(ss, id, ';') ||
            !getline(ss, name, ';') ||
            !getline(ss, price)) {
            continue;
        }

        try {
            Food f;

            f.id = stoi(id);
            f.name = name;
            f.price = stoi(price);

            if (f.id > 0 && f.price > 0
                && !f.name.empty()) {
                foods.push_back(f);
            }
        }
        catch (...) {
            cout << "Du lieu khong hop le\n";
        }
    }

    file.close();
    return !foods.empty();
}

// Hien thi thuc don
void showMenu(const vector<Food>& foods) {
    cout << "\n========== THUC DON ==========\n";

    cout << left
         << setw(8) << "ID"
         << setw(20) << "Ten mon"
         << setw(15) << "Gia (VND)"
         << endl;

    cout << string(43, '-') << endl;

    for (const Food& f : foods) {
        cout << left
             << setw(8) << f.id
             << setw(20) << f.name
             << setw(15) << f.price
             << endl;
    }

    cout << string(43, '-') << endl;
}

// Hien thi mot mon an
void showFood(const Food& f) {
    cout << "Ma mon: " << f.id << endl;
    cout << "Ten mon: " << f.name << endl;
    cout << "Gia: " << f.price << " VND\n";
}

// Linear Search
int linearSearch(const vector<Food>& foods, int id) {
    for (int i = 0; i < (int)foods.size(); i++) {
        if (foods[i].id == id) {
            return i;
        }
    }

    return -1;
}

// Binary Search
int binarySearch(const vector<Food>& foods, int id) {
    int l = 0;
    int r = (int)foods.size() - 1;

    while (l <= r) {
        int mid = l + (r - l) / 2;

        if (foods[mid].id == id) {
            return mid;
        }

        if (foods[mid].id < id) {
            l = mid + 1;
        }
        else {
            r = mid - 1;
        }
    }

    return -1;
}

// Bubble Sort
void bubbleSort(vector<Food>& foods) {
    int n = foods.size();

    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;

        for (int j = 0; j < n - i - 1; j++) {
            if (foods[j].price > foods[j + 1].price) {
                swap(foods[j], foods[j + 1]);
                swapped = true;
            }
        }

        if (!swapped) break;
    }
}

// Ham tron hai mang con
static void mergeFoods(vector<Food>& foods,
                       int l, int mid, int r) {
    vector<Food> L;
    vector<Food> R;

    for (int i = l; i <= mid; i++) {
        L.push_back(foods[i]);
    }

    for (int i = mid + 1; i <= r; i++) {
        R.push_back(foods[i]);
    }

    int i = 0, j = 0, k = l;

    while (i < (int)L.size() &&
           j < (int)R.size()) {

        if (L[i].price <= R[j].price) {
            foods[k++] = L[i++];
        }
        else {
            foods[k++] = R[j++];
        }
    }

    while (i < (int)L.size()) {
        foods[k++] = L[i++];
    }

    while (j < (int)R.size()) {
        foods[k++] = R[j++];
    }
}

// Merge Sort
void mergeSort(vector<Food>& foods, int l, int r) {
    if (l >= r) return;

    int mid = l + (r - l) / 2;

    mergeSort(foods, l, mid);
    mergeSort(foods, mid + 1, r);

    mergeFoods(foods, l, mid, r);
}

// Sap xep theo ID cho Binary Search
void sortById(vector<Food>& foods) {
    sort(foods.begin(), foods.end(),
         [](const Food& a, const Food& b) {
             return a.id < b.id;
         });
}
