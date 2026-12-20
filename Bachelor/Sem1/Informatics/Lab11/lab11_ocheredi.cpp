#include <iostream>
#include <clocale>
using namespace std;

struct Node1 {
    int data;
    Node1* next;
};

Node1* pushFront(Node1* head, int value) {
    return new Node1{value, head};
}

Node1* pushBack(Node1* head, int value) {
    Node1* newNode = new Node1{value, nullptr};
    if (!head) {
        return newNode;
    }
    Node1* temp = head;
    while (temp->next) {
        temp = temp->next;
    }
    temp->next = newNode;
    return head;
}

Node1* pushIndex(Node1* head, int value, int pos) {
    if (pos == 0) {
        return pushFront(head, value);
    }
    Node1* temp = head;
    for (int i = 0; i < pos - 1 && temp; i++) {
        temp = temp->next;
    }
    if (temp) {
        temp->next = new Node1{value, temp->next};
    }
    return head;
}

Node1* deleteIndex(Node1* head, int pos) {
    if (!head) {
        return nullptr;
    }
    if (pos == 0) {
        Node1* temp = head;
        head = head->next;
        delete temp;
        return head;
    }
    Node1* temp = head;
    for (int i = 0; i < pos - 1 && temp; i++) {
        temp = temp->next;
    }
    if (temp && temp->next) {
        Node1* del = temp->next;
        temp->next = del->next;
        delete del;
    }
    return head;
}

Node1* deleteK(Node1* head, int start, int k) {
    for (int i = 0; i < k; i++) {
        head = deleteIndex(head, start);
    }
    return head;
}

Node1* addK(Node1* head, int start, int k) {
    for (int i = 0; i < k; i++) {
        int val; cout << "Значение на позицию " << start + i << ": "; cin >> val;
        head = pushIndex(head, val, start + i);
    }
    return head;
}

Node1* sortList(Node1* head) {
    Node1* sorted = nullptr;
    while (head) {
        Node1* next = head->next;
        Node1** pos = &sorted;
        while (*pos && (*pos)->data < head->data) pos = &(*pos)->next;
        head->next = *pos;
        *pos = head;
        head = next;
    }
    return sorted;
}

void print(Node1* head) {
    while (head) {
        cout << head->data << " "; head = head->next;
    }
    cout << endl;
}
void clear(Node1* head) {
    while (head) {
        Node1* t = head;
        head = head->next;
        delete t;
    }
}


struct Node2 {
    int data;
    Node2* prev;
    Node2* next;
};

Node2* pushFront2(Node2* head, int value) {
    Node2* newNode = new Node2{value, nullptr, head};
    if (head) {
        head->prev = newNode;
    }
    return newNode;
}

Node2* pushBack2(Node2* head, int value) {
    Node2* newNode = new Node2{value, nullptr, nullptr};
    if (!head) {
        return newNode;
    }
    Node2* temp = head;
    while (temp->next) {
        temp = temp->next;
    }
    temp->next = newNode;
    newNode->prev = temp;
    return head;
}

Node2* pushIndex2(Node2* head, int value, int pos) {
    if (pos == 0) {
        return pushFront2(head, value);
    }
    Node2* temp = head;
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
    return head;
}

Node2* deleteIndex2(Node2* head, int pos) {
    if (!head) {
        return nullptr;
    }
    if (pos == 0) {
        Node2* temp = head;
        head = head->next;
        if (head) {
            head->prev = nullptr;
        }
        delete temp;
        return head;
    }
    Node2* temp = head;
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
    return head;
}

Node2* deleteK2(Node2* head, int start, int k) {
    for (int i = 0; i < k; i++) {
        head = deleteIndex2(head, start);
    }
    return head;
}

Node2* addK2(Node2* head, int start, int k) {
    for (int i = 0; i < k; i++) {
        int val; cout << "Значение на позицию " << start + i << ": "; cin >> val;
        head = pushIndex2(head, val, start + i);
    }
    return head;
}

Node2* sortList2(Node2* head) {
    Node2* sorted = nullptr;
    while (head) {
        Node2* next = head->next;
        Node2** pos = &sorted;
        while (*pos && (*pos)->data < head->data) {
            pos = &(*pos)->next;
        }
        head->next = *pos;
        if (*pos) {
            (*pos)->prev = head;
        }
        head->prev = nullptr;
        *pos = head;
        head = next;
    }
    return sorted;
}

void print2(Node2* head) {
    while (head) {
        cout << head->data << " ";
        head = head->next;
    }
    cout << endl;
}
void clear2(Node2* head) {
    while (head) {
        Node2* t = head;
        head = head->next;
        delete t;
    }
}


int main() {
    setlocale(LC_ALL, "Russian");

    cout << "ОДНОНАПРАВЛЕННАЯ ОЧЕРЕДЬ" << endl;
    Node1* q1 = nullptr;

    int n, val, pos, start, k;
    cout << "Сколько элементов в очереди? ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        cout << "Элемент " << i + 1 << ": ";
        cin >> val;
        q1 = pushBack(q1, val);
    }
    cout << "Очередь: "; 
    print(q1);
    cout << endl;

    cout << "Добавление в начало. Введите число: ";
    cin >> val;
    q1 = pushFront(q1, val);
    cout << "Очередь: ";
    print(q1);
    cout << endl;

    cout << "Добавление в конец. Введите число: ";
    cin >> val;
    q1 = pushBack(q1, val);
    cout << "Очередь: ";
    print(q1);
    cout << endl;

    cout << "Добавление по индексу. Введите индекс и число: ";
    cin >> pos >> val;
    q1 = pushIndex(q1, val, pos);
    cout << "Очередь: ";
    print(q1);
    cout << endl;

    cout << "Добавление k элементов. Введите индекс и k: ";
    cin >> start >> k;
    q1 = addK(q1, start, k);
    cout << "Очередь: ";
    print(q1);
    cout << endl;

    cout << "Удаление k элементов. Введите индекс и k: ";
    cin >> start >> k;
    q1 = deleteK(q1, start, k);
    cout << "Очередь: ";
    print(q1);
    cout << endl;

    cout << "Сортировка..." << endl;
    q1 = sortList(q1);
    cout << "Отсортированная: ";
    print(q1);
    clear(q1);
    cout << endl;

    cout << "ДВУНАПРАВЛЕННАЯ ОЧЕРЕДЬ" << endl;
    Node2* q2 = nullptr;

    cout << "Сколько элементов в очереди? ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        cout << "Элемент " << i + 1 << ": "; 
        cin >> val;
        q2 = pushBack2(q2, val);
    }
    cout << "Очередь: ";
    print2(q2);
    cout << endl;

    cout << "Добавление в начало. Введите число: ";
    cin >> val;
    q2 = pushFront2(q2, val);
    cout << "Очередь: ";
    print2(q2);
    cout << endl;

    cout << "Добавление в конец. Введите число: ";
    cin >> val;
    q2 = pushBack2(q2, val);
    cout << "Очередь: ";
    print2(q2);
    cout << endl;

    cout << "Добавление по индексу. Введите индекс и число: ";
    cin >> pos >> val;
    q2 = pushIndex2(q2, val, pos);
    cout << "Очередь: ";
    print2(q2);
    cout << endl;

    cout << "Добавление k элементов. Введите индекс и k: ";
    cin >> start >> k;
    q2 = addK2(q2, start, k);
    cout << "Очередь: ";
    print2(q2);
    cout << endl;

    cout << "Удаление k элементов. Введите индекс и k: ";
    cin >> start >> k;
    q2 = deleteK2(q2, start, k);
    cout << "Очередь: ";
    print2(q2);
    cout << endl;

    cout << "Сортировка..." << endl;
    q2 = sortList2(q2);
    cout << "Отсортированная: ";
    print2(q2);
    clear2(q2);
    cout << endl;

    return 0;
}