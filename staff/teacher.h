#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include "Errors.h"
#include <cctype>

using namespace std;


struct Date {
    int day;
    int month;
    int year;
};


class Teacher {
private:
    //всі поля приватні. аби користувач не ліз у клас без його відома
    string name, surname;
    string birthday;
    string id;
    string gender;
    string degree;
    int work_experience;
    string* subjects; // динамічний масив дисциплін, які веде викладач
    int subject_count; // кількість дисциплін
public:
    int get_year()const;
    // всі конструктори
    Teacher();
    Teacher(string _name, string _surname, string _birthday, string _id, string _gender,
            string _degree, int _work_exp, const string* _subjects, int _subject_count);
    Teacher(const Teacher& a);
    virtual ~Teacher();
    virtual Teacher& operator=(const Teacher& a);
    virtual Teacher* clone() const = 0;
    // сетери
    void set_name(string _name);
    void set_surname(string _surname);
    void set_birth(string _birth);
    void set_id(string _id);
    void set_gender(string _gender);
    void set_degree(string _degree);
    void set_work_exp(int _work_exp);
    void set_subjects(const string* _subjects, int _subject_count); // сетер для динамічного поля (глибока копія)
    // гетери
    string get_name()const;
    string get_surname()const;
    string get_birth();
    string get_id();
    string get_gender()const;
    string get_degree()const;
    int get_work_exp()const;
    int get_subject_count()const;
    int get_age()const;

    //методи
    int get_experience()const; // визначення категоріїї стажу
    virtual double get_salary(int base_salary)const; // VIRTUAL
    virtual bool is_retired() const;
    Date filling()const;
    bool milestone_date()const; //#### кругла дата

    // вивід та ввід
    void print()const;
    virtual void print(ostream& os)const; //запис у файл
    void input();
    virtual void input(istream& in);
    virtual void print_short(ostream& out) const = 0; // скорочена форма запису у файл
    //оператори
    bool operator<(const Teacher& t1)const;
    bool operator>(const Teacher& t1)const;
    bool operator==(const Teacher& t1)const; // будемо перевіряти за прізвищем та імʼям
    bool operator!=(const Teacher& t1)const; // будемо перевіряти за прізвищем та імʼям
    int operator+(const Teacher& t) const; // додавання років стажу
    Teacher& operator++();
    operator string()const; // перетворення обʼєкта в рядок



    //overloading
    friend int operator+(int n, const Teacher& t1);
    friend ostream& operator<<(ostream& out, const Teacher& t1);
    friend istream& operator>>(istream& in, Teacher& t1);

    virtual string get_type() const = 0; // також приклад поліморфізму за допомогою virtual визначає який обʼєкт саме є, та виводить письмово
    void check_date();

};
