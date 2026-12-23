#include <iostream>
#include <string>
#include <fstream>
#include "teacher.h"
#include "docent.h"
#include "professor.h"
#include "HRDepartment.h"
using namespace std;

int main() {
    HRDepartment dep;
    string filename;
    cout << "Enter file name: ";
    cin >> filename;

    try {
        dep.input(filename); // читаємо відділ з файлу з назвою файлу
    } // try - пробує виконати, якщо не виходит
    catch (FileError& e) { // файлу немає або він порожній
        cout << e.what() << endl;
        return 0; // коректне завершення програми
    }
    catch (FormatError& e) { // від'ємна кількість або немає назви ВУЗу
        cout << e.what() << endl;
        return 0;
    }
    // якщо файл зайшов прочитався два catch пропускаються,
    // але якщо всередині функції виконується throw, то метод input
    // одразу зупиняється, і рядки після throw вже не виконуються;
    // throw - «кинути» (згенерувати) помилку, після цього програма йде в catch
    // catch - «зловити помилку такого типу», шукається той catch, тип якого збігається
    // (FileError& e) - це те саме що було в throw
    // e.what() -  звідки текст

    cout << "Loaded " << dep.get_size() << " teachers" << endl;
    dep.print_short(cout);
    cout << "Lines with wrong format are in file wrongFormat" << endl;
    int choice;
    while (true) {
        cout << "\n========== MENU ==========" << endl;
        cout << "1. Print full (console + file)" << endl;
        cout << "2. Print short (console + file)" << endl;
        cout << "3. Sort by surname" << endl;
        cout << "4. Teachers with round date this year" << endl;
        cout << "5. Professors of retirement age" << endl;
        cout << "6. Oldest teacher" << endl;
        cout << "7. Top-k teachers by experience" << endl;
        cout << "8. Total salary" << endl;
        cout << "9. Docents born in season" << endl;
        cout << "10. Add new teacher" << endl;
        cout << "11. Remove teacher by number" << endl;
        cout << "12. Remove teacher by surname" << endl;
        cout << "13. Separate into docents and professors" << endl;
        cout << "14. Save to new file" << endl;
        cout << "15. Open from file" << endl;
        cout << "0. Exit" << endl;
        cout << "Your choice: "; cin >> choice;

        if (cin.eof()) break; // введення закінчилось, інакше цикл був би нескінченним
        if (!cin) { // ввели букву замість числа
            cin.clear();          // знімаємо помилку з cin
            cin.ignore(1000, '\n'); // викидаємо введений рядок
            cout << "Wrong input, enter a number" << endl;
            continue; // показуємо меню знову
        }
        if (choice == 0) {
            break; // виходимо з while
        }
         try {
              switch (choice) {
                  case 1: {
                      dep.print(cout);
                      dep.print("full.txt");
                      cout << "Also saved to full.txt" << endl;
                      break;
                  }
                  case 2: {
                      dep.print_short(cout);
                      dep.print_short("short.txt");
                      cout << "Also saved to short.txt" << endl;
                      break;
                  }
                  case 3: {
                      dep.sort();
                      cout << "Sorted:" << endl;
                      dep.print_short(cout);
                      break;
                  }
                  case 4: {
                      HRDepartment jub = dep.round_date(); // так як цей метод повертає
                      //новий обʼєкт віділу кадрів, тільки потрібних
                      if (jub.get_size() == 0) { // перевіряємо чи вони взагалі є
                          cout << "Nobody has a round date this year" << endl;
                      } else {
                          jub.print_short(cout); // виводтмо
                      }
                      break;
                  }
                  case 5: {
                      HRDepartment ret = dep.who_is_retired(); // так як цей метод повертає
                      if (ret.get_size() == 0) {
                          cout << "No professors of retirement age" << endl;
                      } else {
                          ret.print_short(cout);
                      }
                      break;
                  }
                  case 6: {
                      Teacher* old = dep.oldest(); // повертає вказівник, бо клас teacher фбстрактний
                      old->print_short(cout);
                      cout << ", age " << old->get_age() << endl;
                      break;
                  }
                  case 7: {
                      int k = 0;
                      cout << "Enter k: ";
                      cin >> k;
                      dep.top_experience(k, cout);
                      break;
                  }
                  case 8: {
                      int base = 0;
                      cout << "Enter base salary: ";
                      cin >> base;
                      cout << "Total salary: " << dep.all_salary(base) << endl;
                      break;
                  }
                  case 9: {
                      string season;
                      cout << "Enter season (winter/spring/summer/autumn): ";
                      cin >> season;
                      HRDepartment s = dep.special_season(season);
                      if (s.get_size() == 0) {
                          cout << "No docents born in " << season << endl;
                      } else {
                          s.print_short(cout);
                      }
                      break;
                  }
                      case 10: {
                      string type;
                      cout << "Type (D - docent, P - professor): ";
                      cin >> type;

                      Teacher* t = nullptr;
                      if (type == "D") {
                          t = new docent();
                          cout << "Enter: name surname dd.mm.yyyy id gender degree experience "
                                  "count subject1 subject2 ... rank" << endl;
                      } else if (type == "P") {
                          t = new professor();
                          cout << "Enter: name surname dd.mm.yyyy id gender degree experience "
                                  "count subject1 subject2 ... additional_load(0/1)" << endl;
                      } else {
                          cout << "Wrong type, must be D or P" << endl;
                          break;
                      }
                      string line;
                      getline(cin >> ws, line);  // читаємо весь рядок
                      istringstream ss(line);    // робимо з рядка потік, як при читанні файлу

                      try {
                          t->input(ss);
                          string extra;
                          if (ss >> extra) {
                              throw FormatError("too many fields");
                          }
                          dep.add(t);
                          cout << "Teacher added" << endl;
                      }
                      catch (exception& e) {
                          cout << "Error: " << e.what() << endl;
                      }
                      delete t;                  // видаляємо тимчасовий обʼєкт
                      break;
                  }
                  case 11: {
                      dep.print_short(cout);
                      int number = 0;
                      cout << "Enter number of teacher to remove: ";
                      cin >> number;
                      dep.remove_by_index(number - 1); //  бо користувач рахує з 1, масив з 0
                      cout << "Teacher removed" << endl;
                      dep.print_short(cout);
                      break;
                  }
                  case 12: {
                      string surname;
                      cout << "Enter surname: ";
                      cin >> surname;
                      int before = dep.get_size(); // перевірка чи взагалі видалили за потрібним прізвищем
                      dep.remove_by_surname(surname);
                      if (dep.get_size() == before) {
                          cout << "No teacher with surname " << surname << endl;
                      } else {
                          cout << "Removed " << before - dep.get_size() << " teacher(s)" << endl;
                      }
                      break;
                  }
                  case 13: {
                      docent** masD = nullptr;
                      professor** masP = nullptr;
                      int countD = 0, countP = 0;
                      dep.separation(masD, countD, masP, countP);
                      cout << "----- Docents (" << countD << ") -----" << endl;
                      for (int i = 0; i < countD; i++) {
                          masD[i]->print(cout);
                          cout << endl;
                      }
                      cout << "----- Professors (" << countP << ") -----" << endl;
                      for (int i = 0; i < countP; i++) {
                          masP[i]->print(cout);
                          cout << endl;
                      }
                      // звільняємо памʼять: спочатку обʼєкти, потім самі масиви
                      for (int i = 0; i < countD; i++) delete masD[i];
                      for (int i = 0; i < countP; i++) delete masP[i];
                      delete[] masD;
                      delete[] masP;
                      break;
                  }
                  case 14: {
                      string name;
                      cout << "Enter file name to save: ";
                      cin >> name;
                      dep.print(name);
                      cout << "Saved to " << name << endl;
                      break;
                  }
                  case 15: {
                      string name;
                      cout << "Enter file name to open: ";
                      cin >> name;
                      dep.input(name);
                      cout << "Loaded " << dep.get_size() << " teachers" << endl;
                      dep.print_short(cout);
                      break;
                  }
                  default:
                      cout << "No such menu item" << endl;
              }
          }
          catch (exception& e) {
              cout << "Error: " << e.what() << endl;
          }
    }
    // ===== ЗМІНА ПОЛІВ У ВЕЛИКОМУ МАСИВІ =====
    string new_subjects[] = {"Informatics", "Robotics"};
    for (int i = 0; i < dep.get_size(); i++) {
        if (dep.get(i)->get_type() == "Docent") { //dep.get(i) дає елемент з маисву
            // ПОЛЕ 1 базового класу (динамічне поле subjects) змінюємо у ДОЦЕНТІВ
            dep.get(i)->set_subjects(new_subjects, 2);
        } else {
            // ПОЛЕ 2 базового класу (work_experience) змінюємо у ПРОФЕСОРІВ
            dep.get(i)->set_work_exp(dep.get(i)->get_work_exp() + 1);
        }
    }
    cout << "----- Department after changes -----" << endl;
    dep.print(cout);
}