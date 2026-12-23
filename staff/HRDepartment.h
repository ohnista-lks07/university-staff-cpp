//
// Created by Олександра Огніста on 14.11.2026.
//

#ifndef PRACTICE_1_HRDEPARTMENT_H
#define PRACTICE_1_HRDEPARTMENT_H
#include <iostream>
#include <fstream>
#include <string>
#include "teacher.h"
#include "docent.h"
#include "professor.h"
#include "sstream"
#include "Errors.h"
#include <cctype>
using namespace std;

class HRDepartment {
private:
    string university;
    Teacher** hrd;
    int capacity;
    int size;
public:
    HRDepartment();
    HRDepartment(string _university);
    HRDepartment(const HRDepartment& other);
    HRDepartment& operator=(const HRDepartment& other);
    ~HRDepartment();
    //
    int get_size() const;
    string get_university() const;
    void set_university(string _university);
    //
    void add(Teacher* t);
    void remove_by_index(int index);
    void remove_by_surname(string surname);
    // виведення і введення + оператори
    void print(ostream& in)const;
    void input(istream& out);
    // перевантаження: ті самі методи, але приймають назву файлу і самі його відкривають
    void print(const string& filename) const;
    void input(const string& filename);
    friend ostream& operator<<(ostream& out, const HRDepartment& h);
    friend istream& operator>>(istream& in, HRDepartment& h);
    Teacher* get(int index) const; // доступ до викладача за індексом
    void print_short(ostream& out) const;
    void print_short(const string& filename) const;
    // МЕТОДИ КЛАСУ-КОЛЕКЦІЇ
    void sort(); //сортування за прізвищем (buble)
    //можна було повернути три методи визначення людей по різному, наприклад створення окремого масиву вказівників з особливих людей,
    // та створення обʼєкту на базі класу (цей метод зручніше, одразу буду мати методи, тому використовую саме це)
    HRDepartment round_date() const; // створення масиву з людей в який кругла дата
    HRDepartment who_is_retired()const; // створення маисву "професорів" які є пенсійного віку
    Teacher* oldest()const;
    void top_experience(int k, ostream& in ) const; // ідея посортувати за стажем роботи та вмести  k перших елементів
    double all_salary(int base_salary)const; // вся зарплатня
    HRDepartment special_season(string season)const;
    void separation(docent**& masD, int& countD, professor**& masP, int& countP)const;
};


#endif //PRACTICE_1_HRDEPARTMENT_H