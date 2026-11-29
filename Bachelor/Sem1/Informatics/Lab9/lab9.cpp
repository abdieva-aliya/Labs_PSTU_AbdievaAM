#include <iostream>
#include <cstdio>
#include <clocale>
using namespace std;

int size(const char* name) {
    FILE* f = fopen(name, "r");
    if (!f) {
        return 0;
    }
    int size = 0;
    while (fgetc(f) != EOF) {
        size++;
    }
    fclose(f);
    return size;
}

void print(const char* name) {
    FILE* f = fopen(name, "r");
    if (!f) {
        return;
    }
    
    char buf[255];
    while (fgets(buf, 255, f) != NULL) {
        cout << buf;
    }
    fclose(f);
}

int main() {
    setlocale(LC_ALL, "Russian");
    char buf[255];

    FILE* f1 = fopen("F1.txt", "w");
    cout << "Введите 10 строк:" << endl;
    for (int i = 0; i < 10; i++) {
        cout << i + 1 << ": ";
        cin.getline(buf, 255);
        fputs(buf, f1);
        fputs("\n", f1);
    }
    fclose(f1);

    f1 = fopen("F1.txt", "r");
    FILE* f2 = fopen("F2.txt", "w");
    
    int line = 1;
    while (fgets(buf, 255, f1) != NULL) {
        if (line % 2 == 0) {
            fputs(buf, f2);
        }
        line++;
    }
    fclose(f1);
    fclose(f2);

    cout << "Размер F1: " << size("F1.txt") << " байт" << endl;
    cout << "Размер F2: " << size("F2.txt") << " байт" << endl;

    print("F1.txt");
    print("F2.txt");

    return 0;
}