#include <iostream>
#include <vector>
using namespace std;

const int rows = 10;
const int coloums = 10;

// 0 - пусто, 1 - тело, 2 - голова, 3 - яблоко
vector<vector<int>> field(rows, vector<int>(coloums, 0));

void risovat() {
  cout << endl;

  for (int coloumnIndex = 0; coloumnIndex < coloums + 2; coloumnIndex++) {
    cout << "/";
  }
  cout << endl;

  for (int rowIndex = 0; rowIndex < rows; rowIndex++) {
    cout << "/";

    for (int coloumnIndex = 0; coloumnIndex < coloums; coloumnIndex++) {
      if (field[rowIndex][coloumnIndex] == 0) {
        cout << ".";
      }
    }
    cout << "/" << endl;
  }
  for (int coloumnIndex = 0; coloumnIndex < coloums + 2; coloumnIndex++) {
    cout << "/";
  }
  cout << endl;
}

int main() {
  risovat();

  return 0;
}