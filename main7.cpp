
// Програма розв'язує два завдання з матрицями:
// 1. Підрахунок кількості рядків з усіма різними елементами.
// 2. Вставка стовпця одиниць перед першим стовпцем з додатними елементами.

#include <iostream>
#include <vector>
#include <set>
#include <limits>

using namespace std;

// ==== Допоміжні функції для введення/виведення ====

// Функція для безпечного введення цілого числа в межах
int inputInteger(const string& prompt, int minValue, int maxValue) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail() || value < minValue || value > maxValue) {
            cout << "Помилка. Введіть ціле число від "
                 << minValue << " до " << maxValue << "." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } else {
            return value;
        }
    }
}

// Функція для введення матриці
void inputMatrix(vector<vector<int>>& matrix, int M, int N) {
    cout << "\nВведіть елементи матриці:" << endl;
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            matrix[i][j] = inputInteger(
                "Елемент [" + to_string(i + 1) + "][" + to_string(j + 1) + "]: ",
                -1000000, 1000000
            );
        }
    }
}

// Функція для виведення матриці
void outputMatrix(const vector<vector<int>>& matrix) {
    cout << "\nМатриця:" << endl;
    for (const auto& row : matrix) {
        for (const auto& elem : row) {
            cout << elem << "\t";
        }
        cout << endl;
    }
}

// ==== Перше завдання ====
// Підрахунок рядків з усіма різними елементами

void task1() {
    cout << "\n=== Завдання 1 ===" << endl;
    cout << "Знайти кількість рядків, всі елементи яких різні.\n" << endl;

    int M = inputInteger("Введіть кількість рядків (2-20): ", 2, 20);
    int N = inputInteger("Введіть кількість стовпців (2-20): ", 2, 20);

    vector<vector<int>> matrix(M, vector<int>(N));
    inputMatrix(matrix, M, N);

    outputMatrix(matrix);

    int count = 0;

    // Перевірка кожного рядка на унікальність
    for (int i = 0; i < M; i++) {
        set<int> uniqueElements;
        bool isUnique = true;

        for (int j = 0; j < N; j++) {
            if (uniqueElements.find(matrix[i][j]) != uniqueElements.end()) {
                isUnique = false;
                break;
            }
            uniqueElements.insert(matrix[i][j]);
        }

        if (isUnique) {
            count++;
        }
    }

    cout << "\nКількість рядків з усіма різними елементами: " << count << endl;
    cout << "=== Кінець завдання 1 ===\n" << endl;
}

// ==== Друге завдання ====
// Вставка стовпця одиниць перед першим стовпцем з додатними елементами

void task2() {
    cout << "\n=== Завдання 2 ===" << endl;
    cout << "Перед першим стовпцем з додатними елементами вставити стовпець одиниць.\n" << endl;

    int M = inputInteger("Введіть кількість рядків (2-20): ", 2, 20);
    int N = inputInteger("Введіть кількість стовпців (2-20): ", 2, 20);

    vector<vector<int>> matrix(M, vector<int>(N));
    inputMatrix(matrix, M, N);

    outputMatrix(matrix);

    // Пошук першого стовпця, де всі елементи додатні
    int colIndex = -1;

    for (int col = 0; col < N; col++) {
        bool allPositive = true;
        for (int row = 0; row < M; row++) {
            if (matrix[row][col] <= 0) {
                allPositive = false;
                break;
            }
        }
        if (allPositive) {
            colIndex = col;
            break;
        }
    }

    if (colIndex != -1) {
        // Вставка стовпця одиниць
        for (int row = 0; row < M; row++) {
            matrix[row].insert(matrix[row].begin() + colIndex, 1);
        }
        N++; // Збільшення кількості стовпців

        cout << "\nМатриця після вставки стовпця одиниць перед стовпцем #" << (colIndex + 1) << ":" << endl;
        outputMatrix(matrix);
    } else {
        cout << "\nСтовпця з усіма додатними елементами не знайдено." << endl;
        cout << "Матриця без змін:";
        outputMatrix(matrix);
    }

    cout << "=== Кінець завдання 2 ===\n" << endl;
}

// ==== Головна функція ====

int main() {
    int choice;

    do {
        cout << "\n=== МЕНЮ ===" << endl;
        cout << "1 - Завдання 1: Кількість рядків з усіма різними елементами" << endl;
        cout << "2 - Завдання 2: Вставка стовпця одиниць перед стовпцем з додатними елементами" << endl;
        cout << "0 - Вихід з програми" << endl;

        choice = inputInteger("Ваш вибір: ", 0, 2);

        switch (choice) {
            case 1:
                task1();
                break;
            case 2:
                task2();
                break;
            case 0:
                cout << "\nВихід з програми. До побачення!" << endl;
                break;
            default:
                cout << "Неправильний вибір. Спробуйте ще раз." << endl;
        }
    } while (choice != 0);

    return 0;
}
