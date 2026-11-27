#include <bits/stdc++.h>
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;
struct House {
    int topRow,leftCol,bottomRow,rightCol;
};
int rows,cols;
vector<string> grid;

bool isValidHouse(int topRow,int leftCol,int bottomRow,int rightCol) {

    if (bottomRow-topRow<2 || rightCol-leftCol<2)
        return false;

    if (grid[topRow][leftCol] != '+' ||
        grid[topRow][rightCol] != '+' ||
        grid[bottomRow][leftCol] != '+' ||
        grid[bottomRow][rightCol] != '+') {
        return false;
    }
    for (int col=leftCol+1; col<rightCol;++col) {
        if ((grid[topRow][col] != '-' && grid[topRow][col] != '+')||
            (grid[bottomRow][col] != '-' && grid[bottomRow][col] != '+')) {
            return false;
        }
    }
    for (int row = topRow+1; row<bottomRow; ++row) {
        if ((grid[row][leftCol] != '|' && grid[row][leftCol] != '+') ||
            (grid[row][rightCol] != '|' && grid[row][rightCol] != '+')) {
            return false;
        }
    }
    return true;
}
bool isPerson(int row, int col) {
    if (row<0 || row + 2 >= rows || col < 0 || col + 2 >= cols)
        return false;

    return grid[row][col] == '.' &&
           grid[row][col + 1] == 'O' &&
           grid[row][col + 2] == '.' &&
           grid[row + 1][col] == '/' &&
           grid[row + 1][col + 1] == '|' &&
           grid[row + 1][col + 2] == '\\' &&
           grid[row + 2][col] == '/' &&
           grid[row + 2][col + 1] == '.' &&
           grid[row + 2][col + 2] == '\\';
}
bool isStrictlyInside(int row, int col, const House& house) {
    return row > house.topRow &&
           (row + 2) < house.bottomRow &&
           col > house.leftCol &&
           (col + 2) < house.rightCol;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> rows >> cols)) return 0;
    grid.resize(rows);
    for (int row = 0; row < rows; ++row)cin >> grid[row];
    vector<pair<int, int>> corners;
    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < cols; ++col) {
            if (grid[row][col] == '+') {
                corners.push_back({row, col});
            }
        }
    }
    vector<House> houses;
    int cornerCount = static_cast<int>(corners.size());
    for (int i = 0; i < cornerCount; ++i) {
        for (int j = i + 1; j < cornerCount; ++j) {
            int topRow = corners[i].first;
            int leftCol = corners[i].second;
            int bottomRow = corners[j].first;
            int rightCol = corners[j].second;

            if (topRow == bottomRow || leftCol == rightCol)continue;
            if (topRow > bottomRow)swap(topRow, bottomRow);
            if (leftCol > rightCol)swap(leftCol, rightCol);
            if (isValidHouse(topRow, leftCol, bottomRow, rightCol)) {
                houses.push_back({topRow, leftCol, bottomRow, rightCol});
            }
        }
    }
    int personCount = 0;
    for (int row=0; row+2 < rows; ++row) {
        for (int col = 0; col + 2 < cols; ++col) {
            if (isPerson(row, col)) {
                for (const auto& house : houses) {
                    if (isStrictlyInside(row, col, house)) {
                        personCount++;
                        break;
                    }
                }
            }
        }
    }
    cout << personCount;
    return 0;
}
