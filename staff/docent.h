//
// Created by Олександра Огніста on 30.10.2026.
//

#ifndef PRACTICE_1_DOCENT_H
#define PRACTICE_1_DOCENT_H
#include "teacher.h"
#include "Errors.h"

class docent  : public Teacher{
private:
    string rank;
public:
    docent();
    docent(string _name, string _surname, string _birthday, string _id, string _gender,
                 string _degree, int _work_exp, const string* _subjects, int _subject_count, string _rank); // новий останній
    docent(const docent& d1);
    void set_rank(string _rank);
    string get_rank()const;
    double get_salary(int base_salary)const;
    docent& operator=(const docent& d);
    docent& operator=(const Teacher& t);
    docent operator+(int n);
    docent operator++(int);
    Teacher* clone()const;
    using Teacher::operator+;
    using Teacher::operator++;

    void print(ostream& out)const;
    void input(istream& in);
    void print_short(ostream& out) const;

    string get_type() const;
};

#endif //PRACTICE_1_DOCENT_H