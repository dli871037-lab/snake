#include <iostream>
#include <vector>
#include <string>
using namespace std;

const int rows = 10;
const int coloums = 10;

// 0 - пусто, 1 - тело, 2 - голова, 3 - яблоко
vector<vector<int>> field(rows, vector<int>(coloums, 0));

// змейка: голова это нулевой элемент (x - столбец, y - строка)
vector<int> snakeX;
vector<int> snakeY;

// текущее направление 
int directionX = 1;   
int directionY = 0;

// заполняем поле по текущему состоянию игры
void poleObnovit() {
  for (int rowIndex = 0; rowIndex < rows; rowIndex++) {
    for (int coloumnIndex = 0; coloumnIndex < coloums; coloumnIndex++) {
      field[rowIndex][coloumnIndex] = 0;
    }
  }

  for (int i = 1; i < snakeX.size(); i++) {
    field[snakeY[i]][snakeX[i]] = 1;
  }
  field[snakeY[0]][snakeX[0]] = 2;
}

void risovat() {
  poleObnovit();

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
      } else if (field[rowIndex][coloumnIndex] == 1) {
        cout << "o";
      } else if (field[rowIndex][coloumnIndex] == 2) {
        cout << "@";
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
  // змейка из трёх клеток, голова справа
  snakeX.push_back(3); snakeY.push_back(rows / 2);
  snakeX.push_back(2); snakeY.push_back(rows / 2);
  snakeX.push_back(1); snakeY.push_back(rows / 2);

  int rezultat = 0;   // 0 - вышли, 1 - проиграли
  string s;

  while (true) {
    risovat();

    cout << "Komanda (w/a/s/d - napravlenie, Enter - pryamo, q - vyhod): ";
 
    getline(cin, s);

    if (!cin) {
      break;   // конец ввода
    }

    // по умолчанию продолжаем идти прямо
    int newDirectionX = directionX;
    int newDirectionY = directionY;

    if (s.size() > 0) {
      char c = s[0];
      if (c == 'w' || c == 'W') { 
        newDirectionX = 0;  newDirectionY = -1; 
      } else if (c == 's' || c == 'S') { 
        newDirectionX = 0;  newDirectionY = 1;
      } else if (c == 'a' || c == 'A') { 
        newDirectionX = -1; newDirectionY = 0; 
      } else if (c == 'd' || c == 'D') { 
        newDirectionX = 1;  newDirectionY = 0; 
      } else if (c == 'q' || c == 'Q') { 
        break; 
      } else {
        cout << "Neponyatnaya komanda, hod ne sdelan" << endl;

        continue;
      }
    }

    // разворот прямо в шею игнорируем (направление не меняется)
    if (newDirectionX == -directionX && newDirectionY == -directionY) {
      cout << "Razvorot v sheyu ignoriruetsya" << endl;
    } else {
      directionX = newDirectionX;
      directionY = newDirectionY;
    }

    // куда встанет голова
    int newHeadX = snakeX[0] + directionX;
    int newHeadY = snakeY[0] + directionY;

    // стена
    if (newHeadX < 0 || newHeadX >= coloums || newHeadY < 0 || newHeadY >= rows) {
      rezultat = 1;

      break;
    }

    // новая голова в начало
    snakeX.insert(snakeX.begin(), newHeadX);
    snakeY.insert(snakeY.begin(), newHeadY);

    // обычный ход - убираем хвост
    snakeX.pop_back();
    snakeY.pop_back();
  }

  risovat();

  if (rezultat == 1) {
    cout << "GAME OVER!" << endl;
  }
  if (rezultat == 0) {
    cout << "Vyhod." << endl;
  }

  return 0;
}