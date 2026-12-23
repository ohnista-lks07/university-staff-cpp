//
// Created by Олександра Огніста on 30.10.2026.
//

#ifndef PRACTICE_1_PROFESSOR_H
#define PRACTICE_1_PROFESSOR_H
#include "teacher.h"
#include "Errors.h"

class professor : public Teacher{
private:
    bool additional_load;
public:
    professor();
    professor(string _name, string _surname, string _birthday, string _id, string _gender,
                 string _degree, int _work_exp, const string* _subjects, int _subject_count, bool _additional_load);
    professor(const professor& p1);
    void set_additional_load(bool _additional_load);
    bool get_additional_load()const;
    double get_salary(int base_salary)const;
    bool is_retired()const;
    professor& operator=(const professor& p);
    professor& operator=(const Teacher& t);
    professor operator+(int n);
    professor operator++(int);
    Teacher* clone()const;
    using Teacher::operator+;
    using Teacher::operator++;

    void print(ostream &out) const;
    void input(istream &in);
    void print_short(ostream& out) const;

    string get_type() const;
};


#endif //PRACTICE_1_PROFESSOR_H