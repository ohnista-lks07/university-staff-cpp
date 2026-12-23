#ifndef PRACTICE_1_DOUBLY_LIST_H
#define PRACTICE_1_DOUBLY_LIST_H
#include <iostream>
#include <fstream>
#include "Errors.h"
using namespace std;

template <class T>
class listD {
    struct Node {
        Node* previous;
        Node* next;
        T data;

        Node (const T &d);
    };
    Node* head;
    Node* tail;
    int sizeElem;
public:
    listD();
    listD(const string& filename);
    listD(const listD& other);
    listD& operator=(const listD& d);
    void clear();
    ~listD();

    //додавання
    void pushBack(const T& d);
    void pushFront(const T& d);
    T popBack();
    T popfront();

    //виведення
    void print(ostream& out)const;
    void printForward(ostream&);
    void printBackward(ostream&);

    //методи
    bool isEmpty()const;
    int getsize()const;
    void sort();

    //три індивідуальні методи
    void remove_similar();
    void find_min_swap();
    void find_push_max(const T& d);
};


template <class T>
listD<T>::listD(): head(nullptr), tail(nullptr), sizeElem(0) {}

template <class T>
  listD<T>::Node::Node(const T &d): previous(nullptr), next(nullptr), data(d) {}


template<class T>
listD<T>::listD(const string& filename): head(nullptr), tail(nullptr), sizeElem(0) {
    ifstream file(filename);
    if (!file) {
        throw FileError("file '" + filename + "' does not exist");
    }
    T temp;
    while (file >> ws && file.peek() != EOF) {
        file >> temp;
        pushBack(temp);
    }

}

template<class T>
listD<T>::listD(const listD &other):  head(nullptr), tail(nullptr), sizeElem(0) {
    Node* cur = other.head;
    while (cur != nullptr) {
        pushBack(cur -> data);
        cur = cur->next;
    }

}

template<class T>
listD<T> & listD<T>::operator=(const listD& d) {
    if (this == &d) return *this;
    clear();
    Node * temp = d.head;
    while ( temp != nullptr) {
        pushBack(temp -> data);
        temp = temp->next;
    }
    return *this;

}

template<class T>
void listD<T>::clear() {
    while (head != nullptr) {
        Node* temp = head->next;
        delete head;
        head = temp;
    }
    tail = nullptr;
    sizeElem = 0;
}

template<class T>
listD<T>::~listD() {
    clear();
}

template<class T>
void listD<T>::pushBack(const T &d) {
    Node* temp = new Node(d);
    if (head == nullptr) {
        head = temp;
        tail = temp;
    }else {
        temp->previous = tail;
        tail->next = temp;
        tail = temp;
    }
    sizeElem++;
}

template<class T>
void listD<T>::pushFront(const T &d) {
    Node* temp = new Node(d);
    if (head == nullptr) {
        head = temp;
        tail = temp;
    }else {
        temp->next = head;
        head->previous = temp;
        head = temp;
    }
    sizeElem++;

}

template<class T>
T listD<T>::popBack() {
    if (head == nullptr) {
        cout << "List is empty!" << endl;
        return T();
    }
    Node* temp = tail;
    T tempData = tail->data;
    tail = tail -> previous;
    delete temp;
    sizeElem--;
    if (tail == nullptr) {
        head = nullptr;
    }else {
        tail->next = nullptr;
    }
    return tempData;
}

template<class T>
T listD<T>::popfront() {
    if (head == nullptr) {
        cout << "List is empty!" << endl;
        return T();
    }
    Node* temp = head;
    T tempData = head->data;
    head = head -> next;
    delete temp;
    sizeElem--;
    if (head == nullptr) {
        tail = nullptr;
    }else {
        head->previous = nullptr;
    }
    return tempData;
}

template<class T>
void listD<T>::print(ostream &out) const {
    if (head == nullptr) {
        out << "List is empty" << endl;
        return;
    }
    Node* ptr = head;
    while (ptr != nullptr) {
        out << ptr->data << " ";
        ptr = ptr->next;
    }
}

template<class T>
void listD<T>::printForward(ostream & out) {
    if (head == nullptr) {
        out << "List is empty" << endl;
        return;
    }
    Node* ptr = head;
    while (ptr != nullptr) {
        out << ptr->data << " ";
        ptr = ptr->next;
    }
}

template<class T>
void listD<T>::printBackward(ostream & out) {
    if (head == nullptr) {
        out << "List is empty" << endl;
        return;
    }
    Node* ptr = tail;
    while (ptr != nullptr) {
        out << ptr->data << " ";
        ptr = ptr->previous;
    }
}

template<class T>
bool listD<T>::isEmpty() const {
    return head == nullptr;
}

template<class T>
int listD<T>::getsize() const {
    return sizeElem;
}

template<class T>
void listD<T>::sort() {
    if (head == nullptr) {
        cout << "List is empty" << endl;
        return;
    }
    for (Node* i = head; i != nullptr; i = i->next) {
        for (Node* j = i->next; j != nullptr; j = j->next) {
            if ( i->data > j->data) {
                T temp = i->data;
                i->data = j->data;
                j->data = temp;
            }
        }
    }
}

template<class T>
  void listD<T>::remove_similar() {
    Node* ptr = head;
    while (ptr != nullptr && ptr->next != nullptr) {
        if (ptr->data == ptr->next->data) { //якщо наступні
            Node* del = ptr->next; //запамʼятовуємо
            ptr->next = del->next; // звʼязуємо
            if (del == tail) { //але якщо в кінці,  просто міняєємо tail
                tail = ptr;
            } else {
                del->next->previous = ptr; // якщо ні знову звʼязуємо
            }
            delete del;
            sizeElem--;
        } else {
            ptr = ptr->next;
        }
    }
}

template<class T>
void listD<T>::find_min_swap() {
    if (head == nullptr) return; // порожній список

    // шукаємо мінімальне значення
    Node* it = head;
    T min = head->data;
    while (it != nullptr) {
        if (it->data < min) {
            min = it->data;
        }
        it = it->next;
    }
    it = head;
    int n = sizeElem; // проходимо рівно стільки вузлів, скільки було, щоб не дійти до вже перенесених
    for (int k = 0; k < n; k++) {
        Node* temp = it;
        it = it->next;// поточний вузол
        if (temp->data == min && temp != tail) { // всі мінімальні; хвіст і так у кінці
            // виймаємо вузол зі списку
            if (temp == head) { // вузол перший: лівого сусіда немає
                head = temp->next;
                head->previous = nullptr;
            } else {            // вузол у середині: сусіди зʼєднуються між собою
                Node* ptr = temp->previous;
                ptr->next = temp->next;
                temp->next->previous = ptr;
            }
            // додаємо в кінець
            temp->previous = tail;
            temp->next = nullptr;
            tail->next = temp;
            tail = temp;

        }
    }
}

template<class T>
void listD<T>::find_push_max(const T &d) {
    if (head == nullptr) return; // порожній список

    // шукаємо максимальне значення
    Node* it = head;
    T max = head->data;
    while (it != nullptr) {
        if (it->data > max) {
            max = it->data;
        }
        it = it->next;
    }
    it = head;
    int n = sizeElem;
    for (int k = 0; k < n; k++) {
        Node* temp = it;  // поточний вузол
        if (temp->data == max) {
            if (temp == head) {
                pushFront(d);
            }else{
                Node*ptr = new Node(d);
                ptr->previous = temp->previous;
                ptr->next = temp;
                temp->previous->next = ptr;
                temp->previous = ptr;
                sizeElem++;
            }
        }
        it = it->next;
    }
}

#endif //PRACTICE_1_DOUBLY_LIST_H
