
#include "../menu.h"
#include "../table.h"

#include <iostream>
#include <chrono>
#include <random>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <filesystem>

using namespace std;
using namespace chrono;

static mt19937 generator(42);
static volatile long long resultSink = 0;

// ==================================
// SINH DU LIEU MON AN
// ==================================

vector<Food> generateFoods(int n) {
    vector<Food> foods;

    uniform_int_distribution<int> priceDist(
        5000, 200000
    );

    for (int i = 0; i < n; i++) {
        Food food;

        food.id = i + 1;
        food.name = "Food_" + to_string(i + 1);
        food.price = priceDist(generator);

        foods.push_back(food);
    }

    shuffle(foods.begin(), foods.end(), generator);

    return foods;
}

// ==================================
// SINH DU LIEU BAN
// ==================================

vector<Table> generateTables(int n) {
    vector<Table> tables;

    uniform_int_distribution<int> seatDist(1, 4);

    for (int i = 0; i < n; i++) {
        Table table;

        table.id = i + 1;
        table.capacity = seatDist(generator) * 2;
        table.occupied = false;

        tables.push_back(table);
    }

    return tables;
}

// ==================================
// DO LINEAR SEARCH
// ==================================

double measureLinear(
    const vector<Food>& foods,
    const vector<int>& queries
) {
    auto start = steady_clock::now();

    for (int id : queries) {
        resultSink += linearSearch(foods, id);
    }

    auto stop = steady_clock::now();

    double elapsed =
        duration<double, micro>(stop - start).count();

    return elapsed / queries.size();
}

// ==================================
// DO BINARY SEARCH
// ==================================

double measureBinary(
    const vector<Food>& foods,
    const vector<int>& queries
) {
    auto start = steady_clock::now();

    for (int id : queries) {
        resultSink += binarySearch(foods, id);
    }

    auto stop = steady_clock::now();

    double elapsed =
        duration<double, micro>(stop - start).count();

    return elapsed / queries.size();
}

// ==================================
// DO BUBBLE SORT
// ==================================

double measureBubble(const vector<Food>& foods) {
    double total = 0;

    for (int i = 0; i < 5; i++) {
        vector<Food> temp = foods;

        auto start = steady_clock::now();

        bubbleSort(temp);

        auto stop = steady_clock::now();

        total += duration<double, micro>(
            stop - start
        ).count();

        resultSink += temp.front().price;
    }

    return total / 5;
}

// ==================================
// DO MERGE SORT
// ==================================

double measureMerge(const vector<Food>& foods) {
    double total = 0;

    for (int i = 0; i < 5; i++) {
        vector<Food> temp = foods;

        auto start = steady_clock::now();

        mergeSort(
            temp, 0, (int)temp.size() - 1
        );

        auto stop = steady_clock::now();

        total += duration<double, micro>(
            stop - start
        ).count();

        resultSink += temp.front().price;
    }

    return total / 5;
}

// ==================================
// DO BACKTRACKING
// ==================================

double measureBacktracking(
    const vector<Table>& tables,
    int guests
) {
    double total = 0;

    for (int i = 0; i < 5; i++) {
        auto start = steady_clock::now();

        vector<int> result =
            findBestTables(tables, guests);

        auto stop = steady_clock::now();

        total += duration<double, micro>(
            stop - start
        ).count();

        resultSink += result.size();
    }

    return total / 5;
}

// ==================================
// THUC NGHIEM TIM KIEM
// ==================================

void benchmarkSearching(ofstream& file) {
    vector<int> sizes = {
        100, 1000, 10000, 100000
    };

    cout << "\n========== SEARCHING ==========\n";

    cout << left
         << setw(12) << "N"
         << setw(22) << "Linear (us)"
         << setw(22) << "Binary (us)"
         << endl;

    for (int n : sizes) {
        vector<Food> foods = generateFoods(n);

        vector<Food> sortedFoods = foods;

        sortById(sortedFoods);

        vector<int> queries;

        uniform_int_distribution<int> idDist(1, n);

        // 500 truy van ton tai
        // 500 truy van khong ton tai

        for (int i = 0; i < 1000; i++) {
            if (i % 2 == 0) {
                queries.push_back(idDist(generator));
            } else {
                queries.push_back(n + 1);
            }
        }

        double linear = measureLinear(
            foods, queries
        );

        double binary = measureBinary(
            sortedFoods, queries
        );

        cout << left
             << setw(12) << n
             << setw(22) << linear
             << setw(22) << binary
             << endl;

        file << "Linear Search," << n
             << ",mixed," << linear << endl;

        file << "Binary Search," << n
             << ",mixed," << binary << endl;
    }
}

// ==================================
// THUC NGHIEM SAP XEP
// ==================================

void benchmarkSorting(ofstream& file) {
    vector<int> sizes = {
        100, 1000, 5000, 10000
    };

    cout << "\n========== SORTING ==========\n";

    cout << left
         << setw(12) << "N"
         << setw(22) << "Bubble (us)"
         << setw(22) << "Merge (us)"
         << endl;

    for (int n : sizes) {
        vector<Food> foods = generateFoods(n);

        double bubble = measureBubble(foods);
        double merge = measureMerge(foods);

        cout << left
             << setw(12) << n
             << setw(22) << bubble
             << setw(22) << merge
             << endl;

        file << "Bubble Sort," << n
             << ",random," << bubble << endl;

        file << "Merge Sort," << n
             << ",random," << merge << endl;
    }
}

// ==================================
// THUC NGHIEM QUAY LUI
// ==================================

void benchmarkBacktracking(ofstream& file) {
    vector<int> sizes = {
        5, 10, 15, 20
    };

    cout << "\n========== BACKTRACKING ==========\n";

    cout << left
         << setw(12) << "N"
         << setw(22) << "Normal (us)"
         << setw(22) << "Worst (us)"
         << endl;

    for (int n : sizes) {
        vector<Table> tables = generateTables(n);

        int totalSeats = 0;

        for (const Table& table : tables) {
            totalSeats += table.capacity;
        }

        // Truong hop thong thuong
        int normalGuests = totalSeats / 2;

        // Truong hop khong du ghe
        int worstGuests = totalSeats + 1;

        double normal = measureBacktracking(
            tables, normalGuests
        );

        double worst = measureBacktracking(
            tables, worstGuests
        );

        cout << left
             << setw(12) << n
             << setw(22) << normal
             << setw(22) << worst
             << endl;

        file << "Backtracking," << n
             << ",normal," << normal << endl;

        file << "Backtracking," << n
             << ",worst," << worst << endl;
    }
}

// ==================================
// CHUONG TRINH THUC NGHIEM RIENG
// ==================================

int main() {
    filesystem::create_directories("results");

    ofstream file("results/benchmark.csv");

    if (!file.is_open()) {
        cout << "Khong tao duoc file ket qua!\n";
        return 1;
    }

    file << "Algorithm,N,Scenario,Time_us\n";

    file << fixed << setprecision(6);
    cout << fixed << setprecision(6);

    cout << "THUC NGHIEM CAC THUAT TOAN\n";

    benchmarkSearching(file);
    benchmarkSorting(file);
    benchmarkBacktracking(file);

    file.close();

    if (file.fail()) {
        cout << "Loi ghi file ket qua!\n";
        return 1;
    }

    cout << "\nThuc nghiem hoan thanh!\n";
    cout << "Ket qua: results/benchmark.csv\n";

    return 0;
}
