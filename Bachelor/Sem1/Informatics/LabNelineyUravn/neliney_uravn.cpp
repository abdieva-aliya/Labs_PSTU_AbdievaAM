#include <iostream>
#include <cmath>
#include <string>
#include <clocale>
using namespace std;

struct Student {
    string surname;
    int course;
    string group;
};

// 1. Функция с умалчиваемыми параметрами
void printStudent(Student s, int course = 1, string group = "РИС-26-1б") {
    cout << "Фамилия: " << s.surname << " | Курс: " << course << " | Группа: " << group << endl;
}

// 2. Функция с переменным числом параметров
// Ищет максимум среди чисел, стоящих на чётных местах
int max(int a[], int n) {
    int maxVal = -1000000;
    for (int i = 0; i < n; i++) {
        if (i % 2 == 1 && a[i] > maxVal) {
            maxVal = a[i];
        }
    }
    return maxVal;
}

// 3. Перегруженные функции
int removeKey(char a[], int n, char key) {
    for (int i = 0; i < n; i++) {
        if (a[i] == key) {
            for (int j = i; j < n - 1; j++) {
                a[j] = a[j + 1];
            }
            return n - 1;
        }
    }
    return n;
}

int removeKey(int a[], int n, int key) {
    for (int i = 0; i < n; i++) {
        if (a[i] == key) {
            for (int j = i; j < n - 1; j++) {
                a[j] = a[j + 1];
            }
            return n - 1;
        }
    }
    return n;
}

int removeKey(double a[], int n, double key) {
    for (int i = 0; i < n; i++) {
        if (a[i] == key) {
            for (int j = i; j < n - 1; j++) {
                a[j] = a[j + 1];
            }
            return n - 1;
        }
    }
    return n;
}

// 4. Шаблон функции
template <typename T>
int deleteTemplate(T a[], int n, T key) {
    for (int i = 0; i < n; i++) {
        if (a[i] == key) {
            for (int j = i; j < n - 1; j++) {
                a[j] = a[j + 1];
            }
            return n - 1;
        }
    }
    return n;
}

// 5. Уравнение и методы
double f(double x) {
    return x - 2.0 + sin(1.0 / x);
}

double df(double x) {
    return 1.0 - cos(1.0 / x) / (x * x);
}

double pol_del(double (*func)(double), double a, double b, double eps) {
    cout << endl << "Метод половинного деления:" << endl;
    int step = 1;
    while ((b - a) > eps && step <= 100) {
        double c = (a + b) / 2.0;
        cout << "Шаг " << step << ": c=" << c << ", f(c)=" << func(c) << endl;
        if (func(a) * func(c) <= 0) {
            b = c;
        } else {
            a = c;
        }
        step++;
    }
    return (a + b) / 2.0;
}

double newton(double (*func)(double), double (*deriv)(double), double x0, double eps) {
    cout << endl << "Метод Ньютона:" << endl;
    double x = x0;
    int step = 1;
    while (fabs(func(x)) > eps && step <= 100) {
        double next = x - func(x) / deriv(x);
        if (isnan(next)) {
            cout << "Ошибка: получено NaN на шаге " << step << endl;
            return x;
        }
        cout << "Шаг " << step++ << ": x=" << x << ", next=" << next << endl;
        x = next;
    }
    return x;
}

double iteration(double (*func)(double), double x0, double eps) {
    cout << endl << "Метод итераций:" << endl;
    double x = x0;
    int step = 1;
    while (step <= 100) { // Ограничение шагов
        if (x == 0) { // Защита от деления на ноль
            cout << "Ошибка: x = 0 на шаге " << step << endl;
            return x;
        }
        double next = 2.0 - sin(1.0 / x);
        if (isnan(next)) {
            cout << "Ошибка: NaN на шаге " << step << endl;
            return x;
        }
        cout << "Шаг " << step++ << ": x=" << x << ", next=" << next << endl;
        if (fabs(next - x) < eps) {
            return next;
        }
        x = next;
    }
    cout << "Метод итераций не сошелся за 100 шагов." << endl;
    return x;
}

int main() {
    setlocale(LC_ALL, "Russian");

    cout << "1. Умалчиваемые параметры" << endl;
    Student s;
    cout << "Введите фамилию: ";
    cin >> s.surname;
    cout << "Введите курс: ";
    cin >> s.course;
    cout << "Введите группу: ";
    cin >> s.group;
    cout << endl;
    printStudent(s);
    printStudent(s, s.course);
    printStudent(s, s.course, s.group);

    cout << endl << "2. Переменное число параметров" << endl;
    int cnt;
    cout << "Сколько чисел вы хотите передать? ";
    cin >> cnt;
    int nums[100];
    cout << "Введите " << cnt << " чисел: ";
    for (int i = 0; i < cnt; i++) {
        cin >> nums[i];
    }
    cout << "Максимум на чётных местах: " << max(nums, cnt) << endl;

    cout << endl << "3. Перегруженные функции" << endl;
    // char
    int nca;
    cout << "Введите количество элементов char-массива: ";
    cin >> nca;
    char ca[100];
    cout << "Введите " << nca << " символов: ";
    for (int i = 0; i < nca; i++) {
        cin >> ca[i];
    }
    char keyChar;
    cout << "Введите символ для удаления: ";
    cin >> keyChar;
    nca = removeKey(ca, nca, keyChar);
    cout << "char: ";
    for (int i = 0; i < nca; i++) {
        cout << ca[i] << " ";
    }
    cout << endl;

    // int
    int nia;
    cout << "Введите количество элементов int-массива: ";
    cin >> nia;
    int ia[100];
    cout << "Введите " << nia << " чисел: ";
    for (int i = 0; i < nia; i++) {
        cin >> ia[i];
    }
    int keyInt;
    cout << "Введите число для удаления: ";
    cin >> keyInt;
    nia = removeKey(ia, nia, keyInt);
    cout << "int: ";
    for (int i = 0; i < nia; i++) {
        cout << ia[i] << " ";
    }
    cout << endl;

    // double
    int nda;
    cout << "Введите количество элементов double-массива: ";
    cin >> nda;
    double da[100];
    cout << "Введите " << nda << " чисел: ";
    for (int i = 0; i < nda; i++) {
        cin >> da[i];
    }
    double keyDouble;
    cout << "Введите число для удаления: ";
    cin >> keyDouble;
    nda = removeKey(da, nda, keyDouble);
    cout << "double: ";
    for (int i = 0; i < nda; i++) {
        cout << da[i] << " ";
    }
    cout << endl;

    // 4. Шаблон
    cout << endl << "4. Шаблон функции" << endl;
    int nta;
    cout << "Введите количество элементов int-массива для шаблона: ";
    cin >> nta;
    int ta[100];
    cout << "Введите " << nta << " чисел: ";
    for (int i = 0; i < nta; i++) {
        cin >> ta[i];
    }
    int keyTempl;
    cout << "Введите число для удаления: ";
    cin >> keyTempl;
    nta = deleteTemplate(ta, nta, keyTempl);
    cout << "шаблон int: ";
    for (int i = 0; i < nta; i++) {
        cout << ta[i] << " " << endl;
    }

    // 5. Решение уравнения
    cout << endl << "5. Решение уравнения" << endl;
    double eps, x0;
    cout << "Введите точность eps: ";
    cin >> eps;
    cout << "Введите начальное приближение x0: ";
    cin >> x0;
    cout << "Половинное деление: " << pol_del(f, 1.0, 2.0, eps) << endl;
    cout << "Метод Ньютона: " << newton(f, df, x0, eps) << endl;
    cout << "Метод итераций: " << iteration(f, x0, eps) << endl;
    cout << "Точное значение: 1.3077" << endl;

    return 0;
}