#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

const int rows = 10;
const int columns = 10;

// 0 - пусто, 1 - тело, 2 - голова, 3 - яблоко
vector<vector<int>> field(rows, vector<int>(columns, 0));

// змейка, голова это нулевой элемент
vector<int> snakeX;
vector<int> snakeY;

// текущее направление
int directionX = 1;
int directionY = 0;

// координаты яблока
int appleX = -1;
int appleY = -1;
int score = 0;

// заполняем поле по текущему состоянию игры
void updateField() {
  for (int rowIndex = 0; rowIndex < rows; rowIndex++) {
    for (int columnIndex = 0; columnIndex < columns; columnIndex++) {
      field[rowIndex][columnIndex] = 0;
    }
  }

  if (appleX != -1) {
    field[appleY][appleX] = 3;
  }

  for (int segmentIndex = 1; segmentIndex < snakeX.size(); segmentIndex++) {
    field[snakeY[segmentIndex]][snakeX[segmentIndex]] = 1;
  }
  field[snakeY[0]][snakeX[0]] = 2;
}

// яблоко ставим только на свободную клетку
void spawnApple() {
  appleX = -1;
  appleY = -1;
  updateField();

  // собираем все свободные клетки
  vector<int> freeCellX;
  vector<int> freeCellY;

  for (int rowIndex = 0; rowIndex < rows; rowIndex++) {
    for (int columnIndex = 0; columnIndex < columns; columnIndex++) {
      if (field[rowIndex][columnIndex] == 0) {
        freeCellX.push_back(columnIndex);
        freeCellY.push_back(rowIndex);
      }
    }
  }

  // выбираем случайную из свободных
  int freeCellIndex = rand() % freeCellX.size();
  appleX = freeCellX[freeCellIndex];
  appleY = freeCellY[freeCellIndex];
}

void drawField() {
  updateField();

  cout << endl;
  cout << "Yabloki: " << score << endl;

  for (int columnIndex = 0; columnIndex < columns + 2; columnIndex++) {
    cout << "/";
  }
  cout << endl;

  for (int rowIndex = 0; rowIndex < rows; rowIndex++) {
    cout << "/";

    for (int columnIndex = 0; columnIndex < columns; columnIndex++) {
      if (field[rowIndex][columnIndex] == 0) {
        cout << ".";
      } else if (field[rowIndex][columnIndex] == 1) {
        cout << "o";
      } else if (field[rowIndex][columnIndex] == 2) {
        cout << "@";
      } else if (field[rowIndex][columnIndex] == 3) {
        cout << "*";
      }
    }
    cout << "/" << endl;
  }
  for (int columnIndex = 0; columnIndex < columns + 2; columnIndex++) {
    cout << "/";
  }
  cout << endl;
}

int main() {
  srand(time(0));

  // змейка из трёх клеток, голова справа
  snakeX.push_back(3); snakeY.push_back(rows / 2);
  snakeX.push_back(2); snakeY.push_back(rows / 2);
  snakeX.push_back(1); snakeY.push_back(rows / 2);

  spawnApple();

  int gameResult = 0;   // 0 - вышли, 1 - проиграли
  char commandChar;

  while (true) {
    drawField();

    cout << "Komanda (w/a/s/d - napravlenie, Enter - pryamo, q - vyhod): ";

    string command;
    getline(cin, command);

    if (!cin) {
      break;   // конец ввода
    }

    // по умолчанию продолжаем идти прямо
    int newDirectionX = directionX;
    int newDirectionY = directionY;

    if (command.size() > 0) {
      commandChar = command[0];
      if (commandChar == 'w' || commandChar == 'W') {
        newDirectionX = 0;  newDirectionY = -1;
      } else if (commandChar == 's' || commandChar == 'S') {
        newDirectionX = 0;  newDirectionY = 1;
      } else if (commandChar == 'a' || commandChar == 'A') {
        newDirectionX = -1; newDirectionY = 0;
      } else if (commandChar == 'd' || commandChar == 'D') {
        newDirectionX = 1;  newDirectionY = 0;
      } else if (commandChar == 'q' || commandChar == 'Q') {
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
    if (newHeadX < 0 || newHeadX >= columns || newHeadY < 0 || newHeadY >= rows) {
      gameResult = 1;

      break;
    }

    // съедим яблоко на этом ходу?
    bool willEatApple = (newHeadX == appleX && newHeadY == appleY);

    // если яблока нет, хвост на этом ходу уходит - его клетку проверять не надо
    int segmentsToCheck = snakeX.size();

    if (willEatApple == false) {
      segmentsToCheck = segmentsToCheck - 1;
    }

    bool hitBody = false;
    for (int segmentIndex = 0; segmentIndex < segmentsToCheck; segmentIndex++) {
      if (snakeX[segmentIndex] == newHeadX && snakeY[segmentIndex] == newHeadY) {
        hitBody = true;
      }
    }
    if (hitBody) {
      gameResult = 1;

      break;
    }

    // новая голова в начало
    snakeX.insert(snakeX.begin(), newHeadX);
    snakeY.insert(snakeY.begin(), newHeadY);

    if (willEatApple) {
      // хвост остаётся, змейка выросла
      ++score;

      if (snakeX.size() == rows * columns) {
        // свободных клеток нет - победа
        gameResult = 2; 

        break;
      }
      spawnApple();
    } else {
      // обычный ход - убираем хвост
      snakeX.pop_back();
      snakeY.pop_back();
    }
  }

  drawField();

  if (gameResult == 1) {
    cout << "GAME OVER! Yabloki: " << score << endl;
  }
  if (gameResult == 2) {
    cout << "POBEDA! Yabloki: " << score << endl;
  }
  if (gameResult == 0) {
    cout << "Vyhod. Yabloki: " << score << endl;
  }

  return 0;
}