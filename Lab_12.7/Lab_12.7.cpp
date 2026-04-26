// Lab_12.7.cpp 
// Ганжа Дмитро
// Лабораторна робота #12.7
// Однозв’язні списки.
// Варіант 11
#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>

using namespace std;

typedef int Info;

struct Node {
    Info data;
    Node* next;
};

void appendNode(Node*& head, Node*& tail, Info value) {
    Node* newNode = new Node;
    newNode->data = value;
    newNode->next = nullptr;

    if (head == nullptr) {
        head = newNode;
        tail = newNode;
    }
    else {
        tail->next = newNode;
        tail = newNode;
    }
}

void buildListFromFile(Node*& head, Node*& tail, const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Помилка: не вдалося вiдкрити файл " << filename << endl;
        return;
    }

    Info value;
    while (file >> value) {
        appendNode(head, tail, value);
    }
    file.close();
}

void printList(Node* head, const string& message) {
    cout << message;
    if (head == nullptr) {
        cout << "(порожнiй)" << endl;
        return;
    }
    Node* current = head;
    while (current != nullptr) {
        cout << current->data << " -> ";
        current = current->next;
    }
    cout << "NULL" << endl;
}

Node* mergeAlternating(Node* head1, Node* head2) {
    Node* resultHead = nullptr;
    Node* resultTail = nullptr;

    Node* current1 = head1;
    Node* current2 = head2;

    while (current1 != nullptr || current2 != nullptr) {
        // Беремо елемент з першого списку
        if (current1 != nullptr) {
            appendNode(resultHead, resultTail, current1->data);
            current1 = current1->next;
        }
        // Беремо елемент з другого списку
        if (current2 != nullptr) {
            appendNode(resultHead, resultTail, current2->data);
            current2 = current2->next;
        }
    }

    return resultHead;
}

int getListLength(Node* head) {
    int length = 0;
    Node* current = head;
    while (current != nullptr) {
        length++;
        current = current->next;
    }
    return length;
}

Info findMiddleElement(Node* head, int& ordinalNumber) {
    int length = getListLength(head);

    if (length == 0) {
        ordinalNumber = 0;
        return 0; // Якщо список порожній
    }

    int midIndex = length / 2;
    ordinalNumber = midIndex + 1;

    Node* current = head;
    for (int i = 0; i < midIndex; i++) {
        current = current->next;
    }

    return current->data;
}

void clearList(Node*& head) {
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

int main() {
    SetConsoleOutputCP(CP_UTF8);


    ofstream f1("list1.txt"); f1 << "10 30 50 70"; f1.close();
    ofstream f2("list2.txt"); f2 << "20 40 60"; f2.close();

    Node* list1Head = nullptr; Node* list1Tail = nullptr;
    Node* list2Head = nullptr; Node* list2Tail = nullptr;

    buildListFromFile(list1Head, list1Tail, "list1.txt");
    buildListFromFile(list2Head, list2Tail, "list2.txt");

    cout << "--- Початковi списки ---" << endl;
    printList(list1Head, "Список 1: ");
    printList(list2Head, "Список 2: ");

    Node* mergedListHead = mergeAlternating(list1Head, list2Head);

    cout << "\n--- Результуючий список ---" << endl;
    printList(mergedListHead, "Об'єднаний: ");

    int mergedLength = getListLength(mergedListHead);
    int midOrdinal = 0;
    Info midValue = findMiddleElement(mergedListHead, midOrdinal);

    cout << "\n--- Аналiз результуючого списку ---" << endl;
    cout << "Довжина списку: " << mergedLength << endl;
    if (mergedLength > 0) {
        cout << "Серединний елемент: " << midValue << endl;
        cout << "Його порядковий номер: " << midOrdinal << endl;
    }

    clearList(list1Head);
    clearList(list2Head);
    clearList(mergedListHead);

    return 0;
}
