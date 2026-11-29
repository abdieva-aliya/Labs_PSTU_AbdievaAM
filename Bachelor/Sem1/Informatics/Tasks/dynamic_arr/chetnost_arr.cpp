#include <iostream>
#include <clocale>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");

    int rows, cols;
    cout << "Строк: ";
    cin >> rows;
    cout << "Столбцов: ";
    cin >> cols;

    int** arr = new int*[rows];
    for (int i = 0; i < rows; i++) {
        arr[i] = new int[cols];
    }

    cout << "Введите элементы: ";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cin >> arr[i][j];
        }
    }

    // Для каждой строки делаем копию в обычный массив
    for (int i = 0; i < rows; i++) {
        int* row = new int[cols];
        for (int j = 0; j < cols; j++) {
            row[j] = arr[i][j];
        }

        for (int j = 0; j < cols; j++) {
            if (row[j] % 2 == 0) {
                if (j == 0 || j == cols - 1)
                    arr[i][j] = 0;
                else
                    arr[i][j] = row[j - 1] + row[j + 1];
            }
        }
        delete[] row;
    }

    cout << "Результат: ";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << arr[i][j] << " ";
        }
        cout << endl;
    }

    for (int i = 0; i < rows; i++) {
        delete[] arr[i];
    }
    delete[] arr;
    return 0;
}