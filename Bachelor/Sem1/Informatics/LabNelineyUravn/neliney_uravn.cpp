#include <iostream>
#include <cmath>
#include <string>
#include <cstdarg>
#include <clocale>
using namespace std;

// 1. Функция с умалчиваемыми параметрами
struct Student {
    string surname;
    int course;
    string group;
};

void printStudent(Student s, int course = 1, string group = "РИС-26-1б") {
    cout << "Фамилия: " << s.surname << " | Курс: " << course << " | Группа: " << group << endl;
}

// 2. Функция с переменным числом параметров
// Ищет максимум среди чисел, стоящих на чётных местах.
int maxchet(int count, ...) {
    va_list args;
    va_start(args, count);

    int maxznach = -1000000;
    for (int i = 0; i < count; i++) {
        int val = va_arg(args, int);
        if (i % 2 == 1 && val > maxznach) {
            maxznach = val;
        }
    }
    va_end(args);
    return maxznach;
}

// 3. Перегруженные функции
int deleteKey(char a[], int n, char key) {
    for (int i = 0; i < n; i++) {
        if (a[i] == key) {
            for (int j = i; j < n - 1; j++) a[j] = a[j + 1];
            return n - 1;
        }
    }
    return n;
}

int deleteKey(int a[], int n, int key) {
    for (int i = 0; i < n; i++) {
        if (a[i] == key) {
            for (int j = i; j < n - 1; j++) a[j] = a[j + 1];
            return n - 1;
        }
    }
    return n;
}

int deleteKey(double a[], int n, double key) {
    for (int i = 0; i < n; i++) {
        if (a[i] == key) {
            for (int j = i; j < n - 1; j++) a[j] = a[j + 1];
            return n - 1;
        }
    }
    return n;
}

// 4. Шаблон функции
template <typename T>
int deleteT(T a[], int n, T key) {
    for (int i = 0; i < n; i++) {
        if (a[i] == key) {
            for (int j = i; j < n - 1; j++) a[j] = a[j + 1];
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
    while ((b - a) > eps) {
        double mid = (a + b) / 2.0;
        if (func(a) * func(mid) <= 0) b = mid;
        else a = mid;
    }
    return (a + b) / 2.0;
}

double newton(double (*func)(double), double (*deriv)(double), double x0, double eps) {
    double x = x0;
    while (fabs(func(x)) > eps) {
        x = x - func(x) / deriv(x);
    }
    return x;
}

double iteration(double (*func)(double), double x0, double eps) {
    double x = x0;
    while (true) {
        double next = 2.0 - sin(1.0 / x);
        if (fabs(next - x) < eps) return next;
        x = next;
    }
}

int main() {
    setlocale(LC_ALL, "Russian");

    cout << "1. Умалчиваемые параметры" << endl;
    Student s;
    cout << "Введите фамилию: "; cin >> s.surname;
    cout << "Введите курс: "; cin >> s.course;
    cout << "Введите группу: "; cin >> s.group;
    cout << endl;

    printStudent(s);
    printStudent(s, s.course);
    printStudent(s, s.course, s.group);

    cout << endl;
    cout << "2. Переменное число параметров" << endl;
    cout << "Максимум на чётных местах: " << maxchet(5, 10, 25, 5, 40, 8) << endl;

    cout << endl;
    cout << "3. Перегруженные функции" << endl;
    char ca[] = {'a', 'b', 'c', 'd'};
    int nca = deleteKey(ca, 4, 'c');
    cout << "char: ";
    for (int i = 0; i < nca; i++) cout << ca[i] << " ";
    cout << endl;

    int ia[] = {10, 20, 30, 40};
    int nia = deleteKey(ia, 4, 20);
    cout << "int: ";
    for (int i = 0; i < nia; i++) cout << ia[i] << " ";
    cout << endl;

    double da[] = {1.5, 2.5, 3.5};
    int nda = deleteKey(da, 3, 2.5);
    cout << "double: ";
    for (int i = 0; i < nda; i++) cout << da[i] << " ";
    cout << endl;

    cout << endl;
    cout << "4. Шаблон функции" << endl;
    int ta[] = {5, 6, 7, 8};
    int nta = deleteT(ta, 4, 6);
    cout << "Шаблон int: ";
    for (int i = 0; i < nta; i++) cout << ta[i] << " ";
    cout << endl;

    cout << endl;
    cout << "5. Решение уравнения" << endl;
    double eps = 0.0001;
    cout << "Половинное деление: " << pol_del(f, 1.0, 2.0, eps) << endl;
    cout << "Метод Ньютона:      " << newton(f, df, 1.5, eps) << endl;
    cout << "Метод итераций:     " << iteration(f, 1.5, eps) << endl;
    cout << "Точное значение: 1.3077" << endl;

    return 0;
}