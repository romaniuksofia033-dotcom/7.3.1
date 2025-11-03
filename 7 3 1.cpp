#include <iostream>
#include <iomanip>
#include <windows.h>
#include <climits> // для INT_MIN
using namespace std;

// --- 1. Введення динамічної матриці ---
void inputMatrix(int** a, int k, int n) {
    cout << "Введіть елементи матриці (" << k << "x" << n << "):\n";
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < n; j++) {
            cout << "a[" << i << "][" << j << "] = ";
            cin >> a[i][j];
        }
    }
}

// --- 2. Виведення матриці ---
void printMatrix(int** a, int k, int n) {
    cout << "\nМатриця:\n";
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < n; j++)
            cout << setw(6) << a[i][j];
        cout << endl;
    }
}

// --- 3. Кількість рядків без нулів ---
int countRowsWithoutZero(int** a, int k, int n) {
    int count = 0;
    for (int i = 0; i < k; i++) {
        bool hasZero = false;
        for (int j = 0; j < n; j++) {
            if (a[i][j] == 0) {
                hasZero = true;
                break;
            }
        }
        if (!hasZero)
            count++;
    }
    return count;
}

// --- 4. Максимальне число, що зустрічається більше одного разу ---
void findMaxRepeated(int** a, int k, int n) {
    int maxVal = INT_MIN;
    bool found = false;

    for (int i = 0; i < k; i++) {
        for (int j = 0; j < n; j++) {
            int current = a[i][j];
            int count = 0;

            // перевірка, скільки разів зустрічається поточний елемент
            for (int x = 0; x < k; x++) {
                for (int y = 0; y < n; y++) {
                    if (a[x][y] == current)
                        count++;
                }
            }

            if (count > 1 && current > maxVal) {
                maxVal = current;
                found = true;
            }
        }
    }

    if (found)
        cout << "Максимальне число, що повторюється більше одного разу: " << maxVal << endl;
    else
        cout << "У матриці немає елементів, які повторюються." << endl;
}

// --- 5. Основна функція ---
int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int k, n;
    cout << "Введіть кількість рядків (k): ";
    cin >> k;
    cout << "Введіть кількість стовпців (n): ";
    cin >> n;

    // створення динамічної матриці
    int** a = new int* [k];
    for (int i = 0; i < k; i++)
        a[i] = new int[n];

    // виклик функцій
    inputMatrix(a, k, n);
    printMatrix(a, k, n);

    int noZeroRows = countRowsWithoutZero(a, k, n);
    cout << "\nКількість рядків без нулів: " << noZeroRows << endl;

    findMaxRepeated(a, k, n);

    // звільнення пам’яті
    for (int i = 0; i < k; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}

