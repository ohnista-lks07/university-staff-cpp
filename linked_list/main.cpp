#include <iostream>
#include <string>
#include "doubly_list.h"
#include "docent.h"
using namespace std;
template<class T>
void show(listD<T> l, string const& name, ostream& os) {
    cout << name << " : ";
    l.print(os);
    cout << endl;
}

// вивід доцентів у зворотному порядку: знімаємо з кінця копії
void show_back(listD<docent> l, string const& name, ostream& os) {
    cout << name << " :" << endl;
    while (!l.isEmpty()) {
        docent d = l.popBack();  // знімаємо останній з копії
        os << "   ";
        d.print_short(os);
        os << endl;
    }
}
//так як для вчителів все вилазить в одній стрічці і вилазять всі поля, хочемо зробити скорочену форму
void show(listD<docent> l, string const& name, ostream& os) {
    cout << name << " :" << endl;
    while (!l.isEmpty()) {
        docent d = l.popfront();
        os << "   ";
        d.print_short(os);
        os << endl;
    }
}
int main() {
    cout << "=========List of integer=========" << endl;
    listD<int> lint("data/lint.txt");
    show(lint, "lint", cout);
    cout << "-------------------------------------------" << endl;
    cout << "Operator '='" << endl;
    listD<int> lint2;
    lint2 = lint;
    show(lint2, "new list (lint 2)", cout);
    cout << "-------------------------------------------" << endl;
    lint.pushBack(100);
    lint.pushBack(7);
    lint.pushBack(3);
    lint.pushBack(7);
    lint.pushFront(-1);
    lint.pushFront(3);
    lint.pushFront(4);
    lint.pushFront(6);
    show(lint, "changed list", cout);
    cout << "-------------------------------------------" << endl;
    lint.sort();
    show(lint, "sorted list", cout);
    listD<int> lint3(lint);
    show(lint3, "constructor copy from lint", cout);
    cout << "-------------------------------------------" << endl;
    cout << "Print forward and backward main list : " << endl;
    cout << "front : ";
    lint.printForward(cout);
    cout << endl;
    cout << "back : ";
    lint.printBackward(cout);
    cout << endl;
    cout << "Print forward and backward copy list : " << endl;
    cout << "front : ";
    lint3.printForward(cout);
    cout << endl;
    cout << "back : ";
    lint3.printBackward(cout);
    cout << endl;
    cout << "-------------------------------------------" << endl;
    lint.popBack();
    lint.popBack();
    lint.popfront();
    lint.popfront();
    show(lint, "list with deleted items", cout);
    cout << "-------------------------------------------" << endl;
    cout << boolalpha;
    cout << "list is empty : " << lint.isEmpty() << endl;
    cout << "-------------------------------------------" << endl;

    // ===== МЕТОД 1 з кожної групи рівних підряд залишити один =====
    cout << "=== Method 1: remove_similar ===" << endl;
    lint.pushFront(5);
    lint.pushFront(5);
    lint.pushFront(5); // додаємо групу однакових підряд, щоб було що видаляти
    show(lint, "before", cout);
    lint.remove_similar();
    show(lint, "after remove_similar", cout);
    lint.pushFront(11);
    lint.pushFront(12);
    lint.pushBack(13);
    lint.pushBack(14);
    cout << "added 2 to front and 2 to back, backward : ";
    lint.printBackward(cout);
    cout << endl;
    lint.popfront();
    lint.popfront();
    lint.popBack();
    lint.popBack();
    lint.pushFront(10);
    show(lint, "deleted 2 from front and back, added 1 to front", cout);
    cout << "-------------------------------------------" << endl;

    // ===== МЕТОД 2 мінімальні елементи перемістити в кінець =====
    cout << "=== Method 2: find_min_swap ===" << endl;
    show(lint, "before", cout);
    lint.find_min_swap();
    show(lint, "after find_min_swap", cout);
    lint.pushFront(21);
    lint.pushFront(22);
    lint.pushFront(23);
    lint.pushBack(24);
    lint.pushBack(25);
    show(lint, "added 3 to front and 2 to back", cout);
    lint.popfront();
    lint.popfront();
    lint.popBack();
    lint.popBack();
    lint.pushFront(20);
    show(lint, "deleted 2 from front and back, added 1 to front", cout);
    cout << "back : ";
    lint.printBackward(cout);
    cout << endl;
    cout << "-------------------------------------------" << endl;

    // ===== МЕТОД 3 вставити E перед кожним максимальним =====
    cout << "=== Method 3: find_push_max (E = 0) ===" << endl;
    show(lint, "before", cout);
    lint.find_push_max(0);
    show(lint, "after find_push_max", cout);
    lint.pushFront(31);
    lint.pushFront(32);
    lint.pushFront(33);
    lint.pushBack(34);
    lint.pushBack(35);
    show(lint, "added 3 to front and 2 to back", cout);
    lint.popfront();
    lint.popfront();
    lint.popBack();
    lint.popBack();
    lint.pushFront(30);
    show(lint, "deleted 2 from front and back, added 1 to front", cout);
    cout << "back : ";
    lint.printBackward(cout);
    cout << endl;
    cout << "size : " << lint.getsize() << endl;
    cout << "-------------------------------------------" << endl;

    cout << "===================================================" << endl;
    cout << "=========List of string=========" << endl;
    listD<string> lstr("data/lstr.txt");
    show(lstr, "lstr", cout);
    cout << "-------------------------------------------" << endl;
    cout << "Operator '='" << endl;
    listD<string> lstr2;
    lstr2 = lstr;
    show(lstr2, "new list (lstr 2)", cout);
    cout << "-------------------------------------------" << endl;
    lstr.pushBack("pear");
    lstr.pushBack("kiwi");
    lstr.pushBack("banana");
    lstr.pushBack("kiwi");
    lstr.pushFront("apple");
    lstr.pushFront("banana");
    lstr.pushFront("lemon");
    lstr.pushFront("plum");
    show(lstr, "changed list", cout);
    cout << "-------------------------------------------" << endl;
    lstr.sort();
    show(lstr, "sorted list", cout);
    listD<string> lstr3(lstr);
    show(lstr3, "constructor copy from lstr", cout);
    cout << "-------------------------------------------" << endl;
    cout << "Print forward and backward main list : " << endl;
    cout << "front : ";
    lstr.printForward(cout);
    cout << endl;
    cout << "back : ";
    lstr.printBackward(cout);
    cout << endl;
    cout << "Print forward and backward copy list : " << endl;
    cout << "front : ";
    lstr3.printForward(cout);
    cout << endl;
    cout << "back : ";
    lstr3.printBackward(cout);
    cout << endl;
    cout << "-------------------------------------------" << endl;
    lstr.popBack();
    lstr.popBack();
    lstr.popfront();
    lstr.popfront();
    show(lstr, "list with deleted items", cout);
    cout << "-------------------------------------------" << endl;
    cout << "list is empty : " << lstr.isEmpty() << endl;
    cout << "-------------------------------------------" << endl;

    // ===== МЕТОД 1 з кожної групи рівних підряд залишити один =====
    cout << "=== Method 1: remove_similar ===" << endl;
    lstr.pushFront("zebra");
    lstr.pushFront("zebra");
    lstr.pushFront("zebra");
    show(lstr, "before", cout);
    lstr.remove_similar();
    show(lstr, "after remove_similar", cout);
    lstr.pushFront("one");
    lstr.pushFront("two");
    lstr.pushBack("three");
    lstr.pushBack("four");
    cout << "added 2 to front and 2 to back, backward : ";
    lstr.printBackward(cout);
    cout << endl;
    lstr.popfront();
    lstr.popfront();
    lstr.popBack();
    lstr.popBack();
    lstr.pushFront("zero");
    show(lstr, "deleted 2 from front and back, added 1 to front", cout);
    cout << "-------------------------------------------" << endl;

    // ===== МЕТОД 2: мінімальні елементи перемістити в кінець =====
    cout << "=== Method 2: find_min_swap ===" << endl;
    show(lstr, "before", cout);
    lstr.find_min_swap();
    show(lstr, "after find_min_swap", cout);
    lstr.pushFront("alpha");
    lstr.pushFront("beta");
    lstr.pushFront("gamma");
    lstr.pushBack("delta");
    lstr.pushBack("omega");
    show(lstr, "added 3 to front and 2 to back", cout);
    lstr.popfront();
    lstr.popfront();
    lstr.popBack();
    lstr.popBack();
    lstr.pushFront("start");
    show(lstr, "deleted 2 from front and back, added 1 to front", cout);
    cout << "back : ";
    lstr.printBackward(cout);
    cout << endl;
    cout << "-------------------------------------------" << endl;

    // ===== МЕТОД 3: вставити E перед кожним максимальним =====
    cout << "=== Method 3: find_push_max (E = NEW) ===" << endl;
    show(lstr, "before", cout);
    lstr.find_push_max("NEW");
    show(lstr, "after find_push_max", cout);
    lstr.pushFront("red");
    lstr.pushFront("green");
    lstr.pushFront("blue");
    lstr.pushBack("black");
    lstr.pushBack("white");
    show(lstr, "added 3 to front and 2 to back", cout);
    lstr.popfront();
    lstr.popfront();
    lstr.popBack();
    lstr.popBack();
    lstr.pushFront("first");
    show(lstr, "deleted 2 from front and back, added 1 to front", cout);
    cout << "back : ";
    lstr.printBackward(cout);
    cout << endl;
    cout << "size : " << lstr.getsize() << endl;
    cout << "-------------------------------------------" << endl;

    cout << "===================================================" << endl;
    cout << "=========List of char=========" << endl;
    listD<char> lchar("data/lchar.txt");
    show(lchar, "lchar", cout);
    cout << "-------------------------------------------" << endl;
    cout << "Operator '='" << endl;
    listD<char> lchar2;
    lchar2 = lchar;
    show(lchar2, "new list (lchar 2)", cout);
    cout << "-------------------------------------------" << endl;
    lchar.pushBack('x');
    lchar.pushBack('k');
    lchar.pushBack('c');
    lchar.pushBack('k');
    lchar.pushFront('a');
    lchar.pushFront('c');
    lchar.pushFront('m');
    lchar.pushFront('p');
    show(lchar, "changed list", cout);
    cout << "-------------------------------------------" << endl;
    lchar.sort();
    show(lchar, "sorted list", cout);
    listD<char> lchar3(lchar);
    show(lchar3, "constructor copy from lchar", cout);
    cout << "-------------------------------------------" << endl;
    cout << "Print forward and backward main list : " << endl;
    cout << "front : ";
    lchar.printForward(cout);
    cout << endl;
    cout << "back : ";
    lchar.printBackward(cout);
    cout << endl;
    cout << "Print forward and backward copy list : " << endl;
    cout << "front : ";
    lchar3.printForward(cout);
    cout << endl;
    cout << "back : ";
    lchar3.printBackward(cout);
    cout << endl;
    cout << "-------------------------------------------" << endl;
    lchar.popBack();
    lchar.popBack();
    lchar.popfront();
    lchar.popfront();
    show(lchar, "list with deleted items", cout);
    cout << "-------------------------------------------" << endl;
    cout << "list is empty : " << lchar.isEmpty() << endl;
    cout << "-------------------------------------------" << endl;

    // ===== МЕТОД 1 з кожної групи рівних підряд залишити один =====
    cout << "=== Method 1: remove_similar ===" << endl;
    lchar.pushFront('z');
    lchar.pushFront('z');
    lchar.pushFront('z');
    show(lchar, "before", cout);
    lchar.remove_similar();
    show(lchar, "after remove_similar", cout);
    lchar.pushFront('1');
    lchar.pushFront('2');
    lchar.pushBack('3');
    lchar.pushBack('4');
    cout << "added 2 to front and 2 to back, backward : ";
    lchar.printBackward(cout);
    cout << endl;
    lchar.popfront();
    lchar.popfront();
    lchar.popBack();
    lchar.popBack();
    lchar.pushFront('0');
    show(lchar, "deleted 2 from front and back, added 1 to front", cout);
    cout << "-------------------------------------------" << endl;

    // ===== МЕТОД 2: мінімальні елементи перемістити в кінець =====
    cout << "=== Method 2: find_min_swap ===" << endl;
    show(lchar, "before", cout);
    lchar.find_min_swap();
    show(lchar, "after find_min_swap", cout);
    lchar.pushFront('A');
    lchar.pushFront('B');
    lchar.pushFront('C');
    lchar.pushBack('D');
    lchar.pushBack('E');
    show(lchar, "added 3 to front and 2 to back", cout);
    lchar.popfront();
    lchar.popfront();
    lchar.popBack();
    lchar.popBack();
    lchar.pushFront('S');
    show(lchar, "deleted 2 from front and back, added 1 to front", cout);
    cout << "back : ";
    lchar.printBackward(cout);
    cout << endl;
    cout << "-------------------------------------------" << endl;

    // ===== МЕТОД 3: вставити E перед кожним максимальним =====
    cout << "=== Method 3: find_push_max (E = #) ===" << endl;
    show(lchar, "before", cout);
    lchar.find_push_max('#');
    show(lchar, "after find_push_max", cout);
    lchar.pushFront('r');
    lchar.pushFront('g');
    lchar.pushFront('b');
    lchar.pushBack('k');
    lchar.pushBack('w');
    show(lchar, "added 3 to front and 2 to back", cout);
    lchar.popfront();
    lchar.popfront();
    lchar.popBack();
    lchar.popBack();
    lchar.pushFront('f');
    show(lchar, "deleted 2 from front and back, added 1 to front", cout);
    cout << "back : ";
    lchar.printBackward(cout);
    cout << endl;
    cout << "size : " << lchar.getsize() << endl;
    cout << "-------------------------------------------" << endl;

    cout << "===================================================" << endl;
    // обʼєкти класу docent для додавання у список, бо в попередніх завданнях зробили teacher абстрактним
    string subj1[] = {"Math", "Physics"};
    string subj2[] = {"History"};
    docent dA("Anna", "Antonenko", "10.03.1979", "100000001", "female", "PhD", 12, subj1, 2, "Lecturer");
    docent dB("Yuliia", "Yaremenko", "15.06.1988", "100000002", "female", "Candidate", 5, subj2, 1, "Assistant");
    docent dC("Petro", "Hnatiuk", "01.09.1970", "100000003", "male", "Doctor", 25, subj1, 2, "Associate_Professor");
    docent dD("Taras", "Zaiets", "20.12.1965", "100000004", "male", "Doctor", 30, subj2, 1, "Senior_Researcher");
    docent dE("Nadiia", "Novak", "07.07.1992", "100000005", "female", "PhD", 3, subj1, 2, "Assistant"); // E для методу 3
    cout << "=========List of docent =========" << endl;
    listD<docent> ldoc("data/ldoc.txt");
    show(ldoc, "ldoc", cout);
    cout << "-------------------------------------------" << endl;
    cout << "Operator '='" << endl;
    listD<docent> ldoc2;
    ldoc2 = ldoc;
    show(ldoc2, "new list (ldoc 2)", cout);
    cout << "-------------------------------------------" << endl;
    ldoc.pushBack(dA);
    ldoc.pushBack(dB);
    ldoc.pushBack(dC);
    ldoc.pushBack(dB);
    ldoc.pushFront(dD);
    ldoc.pushFront(dC);
    ldoc.pushFront(dA);
    ldoc.pushFront(dD);
    show(ldoc, "changed list", cout);
    cout << "-------------------------------------------" << endl;
    ldoc.sort();
    show(ldoc, "sorted list", cout);
    listD<docent> ldoc3(ldoc);
    show(ldoc3, "constructor copy from ldoc", cout);
    cout << "-------------------------------------------" << endl;
    cout << "Print forward and backward main list : " << endl;
    show(ldoc, "front", cout);
    show_back(ldoc, "back", cout);
    cout << "Print forward and backward copy list : " << endl;
    show(ldoc3, "front", cout);
    show_back(ldoc3, "back", cout);
    cout << "-------------------------------------------" << endl;
    ldoc.popBack();
    ldoc.popBack();
    ldoc.popfront();
    ldoc.popfront();
    show(ldoc, "list with deleted items", cout);
    cout << "-------------------------------------------" << endl;
    cout << "list is empty : " << ldoc.isEmpty() << endl;
    cout << "-------------------------------------------" << endl;

    // ===== МЕТОД 1 з кожної групи рівних підряд залишити один =====
    cout << "=== Method 1: remove_similar ===" << endl;
    ldoc.pushFront(dB);
    ldoc.pushFront(dB);
    ldoc.pushFront(dB);
    show(ldoc, "before", cout);
    ldoc.remove_similar();
    show(ldoc, "after remove_similar", cout);
    ldoc.pushFront(dA);
    ldoc.pushFront(dC);
    ldoc.pushBack(dD);
    ldoc.pushBack(docent("Olha", "Marchenko", "09.11.1995", "100000006", "female", "docent", 2, subj1, 2, "assistant"));
    show_back(ldoc, "added 2 to front and 2 to back, backward", cout);
    ldoc.popfront();
    ldoc.popfront();
    ldoc.popBack();
    ldoc.popBack();
    ldoc.pushFront(dA);
    show(ldoc, "deleted 2 from front and back, added 1 to front", cout);
    cout << "-------------------------------------------" << endl;

    // ===== МЕТОД 2: мінімальні елементи перемістити в кінець =====
    cout << "=== Method 2: find_min_swap ===" << endl;
    show(ldoc, "before", cout);
    ldoc.find_min_swap();
    show(ldoc, "after find_min_swap", cout);
    ldoc.pushFront(dC);
    ldoc.pushFront(dD);
    ldoc.pushFront(dA);
    ldoc.pushBack(dB);
    ldoc.pushBack(dC);
    show(ldoc, "added 3 to front and 2 to back", cout);
    ldoc.popfront();
    ldoc.popfront();
    ldoc.popBack();
    ldoc.popBack();
    ldoc.pushFront(dD);
    show(ldoc, "deleted 2 from front and back, added 1 to front", cout);
    show_back(ldoc, "back", cout);
    cout << "-------------------------------------------" << endl;

    // ===== МЕТОД 3: вставити E перед кожним максимальним =====
    cout << "=== Method 3: find_push_max (E = Novak) ===" << endl;
    show(ldoc, "before", cout);
    ldoc.find_push_max(dE);
    show(ldoc, "after find_push_max", cout);
    ldoc.pushFront(dA);
    ldoc.pushFront(dB);
    ldoc.pushFront(dC);
    ldoc.pushBack(dD);
    ldoc.pushBack(dA);
    show(ldoc, "added 3 to front and 2 to back", cout);
    ldoc.popfront();
    ldoc.popfront();
    ldoc.popBack();
    ldoc.popBack();
    ldoc.pushFront(dB);
    show(ldoc, "deleted 2 from front and back, added 1 to front", cout);
    show_back(ldoc, "back", cout);
    cout << "size : " << ldoc.getsize() << endl;
    cout << "-------------------------------------------" << endl;
}
