#include <iostream>
#include <cstdlib>   
#include <windows.h> 
#include <fstream>   
#include <string> 

using namespace std;


int rows = 0;
int cols = 0;
int generation = 0;
int aliveCount = 0;
bool gameOver = false;
string endReason = "";

bool** currentField = nullptr;
bool** nextField = nullptr;


bool** createArray(int rows, int cols) {
    bool** arr = new bool*[rows];
    for (int i = 0; i < rows; i++) {
        arr[i] = new bool[cols];
        for (int j = 0; j < cols; j++) {
            arr[i][j] = false;
        }
    }
    return arr;
}


void deleteArray(bool** arr, int rows) {
    if (arr != nullptr) {
        for (int i = 0; i < rows; i++) {
            delete[] arr[i];
        }
        delete[] arr;
    }
}


bool loadFromFile(const char* filename) {
    ifstream file(filename);
    
    if (!file.is_open()) {
        cout << "Ошибка: не удалось открыть файл " << filename << endl;
        return false;
    }
    
    
    file >> rows >> cols;
    
    
    currentField = createArray(rows, cols);
    nextField = createArray(rows, cols);
    
    
    int r, c;
    aliveCount = 0;
    while (file >> r >> c) {
        if (r >= 0 && r < rows && c >= 0 && c < cols) {
            currentField[r][c] = true;
            aliveCount++;
        }
    }
    
    file.close();
    return true;
}


int countAliveNeighbors(int r, int c) {
    int count = 0;
    
    for (int dr = -1; dr <= 1; dr++) {
        for (int dc = -1; dc <= 1; dc++) {
            if (dr == 0 && dc == 0) continue;
            
            int nr = r + dr;
            int nc = c + dc;
            
            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
                if (currentField[nr][nc]) {
                    count++;
                }
            }
        }
    }
    
    return count;
}


void calculateNextGeneration() {
    bool anyChange = false;
    int newAliveCount = 0;
    
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            int neighbors = countAliveNeighbors(r, c);
            bool isAlive = currentField[r][c];
            bool newState = false;
            
            // Правила игры
            if (isAlive) {
                if (neighbors == 2 || neighbors == 3) {
                    newState = true;
                }
            } else {
                if (neighbors == 3) {
                    newState = true;
                }
            }
            
            nextField[r][c] = newState;
            
            if (newState) {
                newAliveCount++;
            }
            
            if (newState != isAlive) {
                anyChange = true;
            }
        }
    }
    
    
    if (newAliveCount == 0) {
        gameOver = true;
        endReason = "Все клетки умерли";
    } else if (!anyChange) {
        gameOver = true;
        endReason = "Стабильная конфигурация";
    }
    
    
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            currentField[r][c] = nextField[r][c];
        }
    }
    
    aliveCount = newAliveCount;
    generation++;
}


void printState() {
    system("cls");  
    
    cout << "========================================" << endl;
    cout << "ПОКОЛЕНИЕ: " << generation << endl;
    cout << "ЖИВЫХ КЛЕТОК: " << aliveCount << endl;
    cout << "========================================" << endl;
    cout << endl;
    
    
    for (int r = 0; r < rows; r++) {
        cout << "  ";  
        for (int c = 0; c < cols; c++) {
            if (currentField[r][c]) {
                cout << "* "; 
            } else {cout << "- "; 
            }
        }
        cout << endl;
    }
    
    cout << endl;
    cout << "========================================" << endl;
}


void runGame() {
    if (aliveCount == 0) {
        cout << "Нет живых клеток для старта!" << endl;
        gameOver = true;
        endReason = "Нет живых клеток";
        return;
    }
    
    while (!gameOver) {
        printState();          
        Sleep(1000);           
        calculateNextGeneration();
    }
    
    
    printState();
    cout << endl;
    cout << "========================================" << endl;
    cout << "ИГРА ЗАВЕРШЕНА!" << endl;
    cout << "Причина: " << endReason << endl;
    cout << "Всего поколений: " << generation << endl;
    cout << "========================================" << endl;
}

int main() {
    char filename[100];
    
    cout << "========================================" << endl;
    cout << "ДОБРО ПОЖАЛОВАТЬ В ИГРУ 'ЖИЗНЬ'!" << endl;
    cout << "========================================" << endl;
    cout << endl;
    cout << "Введите имя файла с конфигурацией: ";
    cin >> filename;
    
    if (!loadFromFile(filename)) {
        cout << "Не удалось загрузить конфигурацию." << endl;
        cout << "Нажмите Enter для выхода...";
        cin.ignore();
        cin.get();
        return 1;
    }
    
    runGame();
    
    deleteArray(currentField, rows);
    deleteArray(nextField, rows);
    
    cout << "Нажмите Enter для выхода...";
    cin.ignore();
    cin.get();
    
    return 0;
}