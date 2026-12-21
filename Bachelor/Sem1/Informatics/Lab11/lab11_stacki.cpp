#include <iostream>
#include <clocale>
using namespace std;

struct Node1 {
    int data;
    Node1* next;
};

// Добавление в начало (на вершину стека)
Node1* pushFront(Node1* top, int value) {
    Node1* newNode = new Node1{value, top};
    return newNode;
}

// Добавление в конец (на дно стека)
Node1* pushBack(Node1* top, int value) {
    Node1* newNode = new Node1{value, nullptr};
    if (!top) {
        return newNode;
    }
    Node1* temp = top;
    while (temp->next) temp = temp->next;
    temp->next = newNode;
    return top;
}

// Добавление перед заданным элементом (по значению)
Node1* pushBefore(Node1* top, int value, int target) {
    if (!top) return top;
    if (top->data == target) return pushFront(top, value);
    
    Node1* temp = top;
    while (temp->next && temp->next->data != target) {
        temp = temp->next;
    }
    if (temp->next) {
        Node1* newNode = new Node1{value, temp->next};
        temp->next = newNode;
    }
    return top;
}

// Добавление после заданного элемента (по значению)
Node1* pushAfter(Node1* top, int value, int target) {
    Node1* temp = top;
    while (temp && temp->data != target) {
        temp = temp->next;
    }
    if (temp) {
        Node1* newNode = new Node1{value, temp->next};
        temp->next = newNode;
    }
    return top;
}

// Добавление по заданному индексу
Node1* pushIndex(Node1* top, int value, int pos) {
    if (pos == 0) {
        return pushFront(top, value);
    }
    Node1* temp = top;
    for (int i = 0; i < pos - 1 && temp; i++) {
        temp = temp->next;
    }
    if (temp) {
        temp->next = new Node1{value, temp->next}; 
    }
    return top;
}

// Удаление по заданному индексу
Node1* deleteIndex(Node1* top, int pos) {
    if (!top) {
        return nullptr;
    }
    if (pos == 0) {
        Node1* temp = top;
        top = top->next;
        delete temp;
        return top;
    }
    
    Node1* temp = top;
    for (int i = 0; i < pos - 1 && temp; i++) {
        temp = temp->next;
    }
    if (temp && temp->next) {
        Node1* del = temp->next;
        temp->next = del->next;
        delete del;
    }
    return top;
}

// Удаление k элементов, начиная с заданного индекса
Node1* deleteK(Node1* top, int start, int k) {
    for (int i = 0; i < k; i++) {
        top = deleteIndex(top, start);
    }
    return top;
}

// Добавление k элементов, начиная с заданного индекса
Node1* addK(Node1* top, int start, int k) {
    for (int i = 0; i < k; i++) {
        int val; 
        cout << "Значение на позицию " << start + i << ": "; 
        cin >> val;
        top = pushIndex(top, val, start + i);
    }
    return top;
}

// Сортировка методом вставки (по возрастанию)
Node1* sortList(Node1* top) {
    Node1* sorted = nullptr;
    while (top) {
        Node1* next = top->next;
        Node1** pos = &sorted;
        while (*pos && (*pos)->data < top->data) {
            pos = &(*pos)->next;
        }
        top->next = *pos;
        *pos = top;
        top = next;
    }
    return sorted;
}

// Вывод стека
void print(Node1* top) { 
    while (top) { 
        cout << top->data << " "; 
        top = top->next; 
    } 
    cout << endl; 
}

// Удаление стека (освобождение памяти)
void clear(Node1* top) { 
    while (top) { 
        Node1* t = top; 
        top = top->next; 
        delete t; 
    } 
}


struct Node2 {
    int data;
    Node2* prev;
    Node2* next;
};

// Добавление в начало (на вершину)
Node2* pushFront2(Node2* top, int value) {
    Node2* newNode = new Node2{value, nullptr, top};
    if (top) {
        top->prev = newNode;
    }
    return newNode;
}

// Добавление в конец (на дно)
Node2* pushBack2(Node2* top, int value) {
    Node2* newNode = new Node2{value, nullptr, nullptr};
    if (!top) {
        return newNode;
    }
    Node2* temp = top;
    while (temp->next) {
        temp = temp->next;
    }
    temp->next = newNode;
    newNode->prev = temp;
    return top;
}

// Добавление перед заданным элементом (по значению)
Node2* pushBefore2(Node2* top, int value, int target) {
    Node2* temp = top;
    while (temp && temp->data != target) {
        temp = temp->next;
    }
    if (temp) {
        Node2* newNode = new Node2{value, temp->prev, temp};
        if (temp->prev) temp->prev->next = newNode;
        else top = newNode;
        temp->prev = newNode;
    }
    return top;
}

// Добавление после заданного элемента (по значению)
Node2* pushAfter2(Node2* top, int value, int target) {
    Node2* temp = top;
    while (temp && temp->data != target) {
        temp = temp->next;
    }
    if (temp) {
        Node2* newNode = new Node2{value, temp, temp->next};
        if (temp->next) temp->next->prev = newNode;
        temp->next = newNode;
    }
    return top;
}

// Добавление по заданному индексу
Node2* pushIndex2(Node2* top, int value, int pos) {
    if (pos == 0) {
        return pushFront2(top, value);
    }
    Node2* temp = top;
    for (int i = 0; i < pos - 1 && temp; i++) {
        temp = temp->next;
    }
    if (temp) {
        Node2* newNode = new Node2{value, temp, temp->next};
        if (temp->next) {
            temp->next->prev = newNode;
        }
        temp->next = newNode;
    }
    return top;
}

// Удаление по заданному индексу
Node2* deleteIndex2(Node2* top, int pos) {
    if (!top) {
        return nullptr;
    }
    if (pos == 0) {
        Node2* temp = top;
        top = top->next;
        if (top) top->prev = nullptr;
        delete temp;
        return top;
    }
    
    Node2* temp = top;
    for (int i = 0; i < pos && temp; i++) {
        temp = temp->next;
    }
    if (temp) {
        if (temp->prev) {
            temp->prev->next = temp->next;
        }
        if (temp->next) {
            temp->next->prev = temp->prev;
        }
        delete temp;
    }
    return top;
}

// Удаление k элементов, начиная с заданного индекса
Node2* deleteK2(Node2* top, int start, int k) {
    for (int i = 0; i < k; i++) {
        top = deleteIndex2(top, start);
    }
    return top;
}

// Добавление k элементов, начиная с заданного индекса
Node2* addK2(Node2* top, int start, int k) {
    for (int i = 0; i < k; i++) {
        int val; 
        cout << "Значение на позицию " << start + i << ": "; 
        cin >> val;
        top = pushIndex2(top, val, start + i);
    }
    return top;
}

// Сортировка методом вставки (по возрастанию)
Node2* sortList2(Node2* top) {
    Node2* sorted = nullptr;
    while (top) {
        Node2* next = top->next;
        Node2** pos = &sorted;
        
        while (*pos && (*pos)->data < top->data) {
            pos = &(*pos)->next;
        }
        top->next = *pos;
        if (*pos) {
            (*pos)->prev = top;
        }
        top->prev = nullptr;
        *pos = top;
        
        top = next;
    }
    return sorted;
}

// Вывод стека
void print2(Node2* top) { 
    while (top) { 
        cout << top->data << " "; 
        top = top->next; 
    } 
    cout << endl; 
}

// Удаление стека (освобождение памяти)
void clear2(Node2* top) { 
    while (top) { 
        Node2* t = top; 
        top = top->next; 
        delete t; 
    } 
}


int main() {
    setlocale(LC_ALL, "Russian");

    // ==================== ОДНОНАПРАВЛЕННЫЙ СТЕК ====================
    cout << "ОДНОНАПРАВЛЕННЫЙ СТЕК" << endl;
    Node1* stack1 = nullptr;

    int n, val, target, pos, start, k;
    cout << "Сколько элементов в стеке? ";
    cin >> n;
    // Создание стека (элементы кладутся на вершину)
    for (int i = 0; i < n; i++) {
        cout << "Элемент " << i + 1 << ": ";
        cin >> val;
        stack1 = pushFront(stack1, val);
    }
    cout << "Стек: ";
    print(stack1);
    cout << endl;

    // Добавление в начало (на вершину)
    cout << "Добавление на вершину. Введите число: ";
    cin >> val;
    stack1 = pushFront(stack1, val);
    cout << "Стек: ";
    print(stack1);
    cout << endl;

    // Добавление в конец (на дно)
    cout << "Добавление на дно. Введите число: "; cin >> val;
    stack1 = pushBack(stack1, val);
    cout << "Стек: ";
    print(stack1);
    cout << endl;

    // Добавление по заданному индексу
    cout << "Добавление по индексу. Введите индекс и число: ";
    cin >> pos >> val;
    stack1 = pushIndex(stack1, val, pos);
    cout << "Стек: ";
    print(stack1);
    cout << endl;

    // Добавление перед заданным элементом
    cout << "Добавление перед заданным элементом. Введите число и значение-цель: ";
    cin >> val >> target;
    stack1 = pushBefore(stack1, val, target);
    cout << "Стек: ";
    print(stack1);
    cout << endl;

    // Добавление после заданного элемента
    cout << "Добавление после заданного элемента. Введите число и значение-цель: ";
    cin >> val >> target;
    stack1 = pushAfter(stack1, val, target);
    cout << "Стек: ";
    print(stack1);
    cout << endl;

    // Добавление k элементов с заданного индекса
    cout << "Добавление k элементов. Введите индекс и k: ";
    cin >> start >> k;
    stack1 = addK(stack1, start, k);
    cout << "Стек: ";
    print(stack1);
    cout << endl;

    // Удаление k элементов с заданного индекса
    cout << "Удаление k элементов. Введите индекс и k: ";
    cin >> start >> k;
    stack1 = deleteK(stack1, start, k);
    cout << "Стек: ";
    print(stack1);
    cout << endl;

    // Сортировка
    cout << "Сортировка..." << endl;
    stack1 = sortList(stack1);
    cout << "Отсортированный: ";
    print(stack1);
    clear(stack1);
    cout << endl;

    // ==================== ДВУНАПРАВЛЕННЫЙ СТЕК ====================
    cout << "ДВУНАПРАВЛЕННЫЙ СТЕК" << endl;
    Node2* stack2 = nullptr;

    cout << "Сколько элементов в стеке? "; cin >> n;
    // Создание стека
    for (int i = 0; i < n; i++) {
        cout << "Элемент " << i + 1 << ": ";
        cin >> val;
        stack2 = pushFront2(stack2, val);
    }
    cout << "Стек: ";
    print2(stack2);
    cout << endl;

    // Добавление в начало (на вершину)
    cout << "Добавление на вершину. Введите число: ";
    cin >> val;
    stack2 = pushFront2(stack2, val);
    cout << "Стек: ";
    print2(stack2);
    cout << endl;

    // Добавление в конец (на дно)
    cout << "Добавление на дно. Введите число: ";
    cin >> val;
    stack2 = pushBack2(stack2, val);
    cout << "Стек: ";
    print2(stack2);
    cout << endl;

    // Добавление по заданному индексу
    cout << "Добавление по индексу. Введите индекс и число: ";
    cin >> pos >> val;
    stack2 = pushIndex2(stack2, val, pos);
    cout << "Стек: ";
    print2(stack2);
    cout << endl;

    // Добавление перед заданным элементом
    cout << "Добавление перед заданным элементом. Введите число и значение-цель: ";
    cin >> val >> target;
    stack2 = pushBefore2(stack2, val, target);
    cout << "Стек: ";
    print2(stack2);
    cout << endl;

    // Добавление после заданного элемента
    cout << "Добавление после заданного элемента. Введите число и значение-цель: ";
    cin >> val >> target;
    stack2 = pushAfter2(stack2, val, target);
    cout << "Стек: ";
    print2(stack2);
    cout << endl;

    // Добавление k элементов
    cout << "Добавление k элементов. Введите индекс и k: ";
    cin >> start >> k;
    stack2 = addK2(stack2, start, k);
    cout << "Стек: ";
    print2(stack2);
    cout << endl;

    // Удаление k элементов
    cout << "Удаление k элементов. Введите индекс и k: ";
    cin >> start >> k;
    stack2 = deleteK2(stack2, start, k);
    cout << "Стек: ";
    print2(stack2);
    cout << endl;

    // Сортировка
    cout << "Сортировка..." << endl;
    stack2 = sortList2(stack2);
    cout << "Отсортированный: ";
    print2(stack2);
    clear2(stack2);
    cout << endl;

    return 0;
}