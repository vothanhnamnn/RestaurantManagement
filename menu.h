
#ifndef MENU_H
#define MENU_H

#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Food {
    int id;
    string name;
    int price;
};

// Doc du lieu
bool loadMenu(vector<Food>& foods);

// Hien thi
void showMenu(const vector<Food>& foods);
void showFood(const Food& food);

// Tim kiem
int linearSearch(const vector<Food>& foods, int id);
int binarySearch(const vector<Food>& foods, int id);

// Sap xep
void bubbleSort(vector<Food>& foods);
void mergeSort(vector<Food>& foods, int l, int r);
void sortById(vector<Food>& foods);

#endif
