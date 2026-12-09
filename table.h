#ifndef TABLE_H
#define TABLE_H

#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Table {
    int id;
    int capacity;
    bool occupied;
};

bool loadTables(vector<Table>& tables);

void showTables(const vector<Table>& tables);

vector<int> findBestTables(
    const vector<Table>& tables, int guests
);

void occupyTables(
    vector<Table>& tables,
    const vector<int>& selected
);

bool releaseTable(vector<Table>& tables, int id);

#endif