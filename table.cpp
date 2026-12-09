
#include "table.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <climits>

// Doc du lieu tu file
bool loadTables(vector<Table>& tables) {
    ifstream file("data/tables.txt");

    if (!file.is_open()) {
        cout << "Khong mo duoc file tables.txt\n";
        return false;
    }

    tables.clear();
    string line;

    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string id, capacity;

        if (!getline(ss, id, ';') ||
            !getline(ss, capacity)) {
            continue;
        }

        try {
            Table t;

            t.id = stoi(id);
            t.capacity = stoi(capacity);
            t.occupied = false;

            if (t.id > 0 && t.capacity > 0) {
                tables.push_back(t);
            }
        }
        catch (...) {
            cout << "Du lieu khong hop le\n";
        }
    }

    return !tables.empty();
}

// Hien thi danh sach ban
void showTables(const vector<Table>& tables) {
    cout << "\n========== DANH SACH BAN ==========\n";

    cout << left
         << setw(10) << "Ma ban"
         << setw(12) << "So ghe"
         << setw(20) << "Trang thai"
         << endl;

    cout << string(42, '-') << endl;

    for (const Table& t : tables) {
        cout << left
             << setw(10) << t.id
             << setw(12) << t.capacity
             << setw(20)
             << (t.occupied ? "Dang su dung" : "Trong")
             << endl;
    }

    cout << string(42, '-') << endl;
}

// Thuat toan quay lui
static void backtracking(
    const vector<Table>& tables,
    int index,
    int guests,
    int totalSeats,
    vector<int>& current,
    vector<int>& best,
    int& bestSeats
) {
    if (totalSeats >= guests) {

        if (totalSeats < bestSeats ||
            (totalSeats == bestSeats &&
             current.size() < best.size())) {

            bestSeats = totalSeats;
            best = current;
        }

        return;
    }

    if (index >= (int)tables.size()) {
        return;
    }

    // Chon ban neu ban dang trong
    if (!tables[index].occupied) {
        current.push_back(index);

        backtracking(
            tables,
            index + 1,
            guests,
            totalSeats + tables[index].capacity,
            current,
            best,
            bestSeats
        );

        // Quay lui
        current.pop_back();
    }

    // Khong chon ban hien tai
    backtracking(
        tables,
        index + 1,
        guests,
        totalSeats,
        current,
        best,
        bestSeats
    );
}

// Tim phuong an ghep ban toi uu
vector<int> findBestTables(
    const vector<Table>& tables, int guests
) {
    vector<int> current;
    vector<int> best;

    if (guests <= 0) return best;

    int bestSeats = INT_MAX;

    backtracking(
        tables, 0, guests, 0,
        current, best, bestSeats
    );

    return best;
}

// Danh dau ban dang su dung
void occupyTables(
    vector<Table>& tables,
    const vector<int>& selected
) {
    for (int index : selected) {
        tables[index].occupied = true;
    }
}

// Giai phong ban
bool releaseTable(vector<Table>& tables, int id) {
    for (Table& t : tables) {
        if (t.id == id && t.occupied) {
            t.occupied = false;
            return true;
        }
    }

    return false;
}
