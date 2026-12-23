//
// Created by Олександра Огніста on 30.10.2026.
//

#include "docent.h"

docent::docent(): Teacher(), rank("incognito")
{}

docent::docent(string _name, string _surname, string _birthday, string _id, string _gender,
                 string _degree, int _work_exp, const string* _subjects, int _subject_count, string _rank):
Teacher(_name, _surname,  _birthday, _id,  _gender,
                  _degree,  _work_exp,  _subjects,  _subject_count),
    rank(_rank)
{}

docent::docent(const docent &d1): Teacher(d1) {
    rank = d1.rank;
}

void docent::set_rank(string _rank) {
    rank = _rank;
}

string docent::get_rank() const {
    return rank;
}

double docent::get_salary(int base_salary) const {
    double additional = (base_salary / 10) * 2;
    double base = Teacher::get_salary(base_salary);
    return additional + base;
}

docent & docent::operator=(const docent &d) {
    if (this == &d) return *this;
    (Teacher&)*this = (Teacher&)d;
    //або можна було так Teacher::operator=(d); - і оператор сам би взяв частину Teacher від d
    rank = d.rank;
    return *this;
}

docent & docent::operator=(const Teacher &t) {
    Teacher::operator=(t);
    return *this;
}

docent docent::operator+(int n) {
    docent result(*this);
    result.set_work_exp(get_work_exp()+ n);
    return result;
}

docent docent::operator++(int) {
    docent old(*this);
    this->set_work_exp(get_work_exp()+ 100);
    return old;

}

Teacher * docent::clone()const {
    return new docent(*this);
}

void docent::print(ostream &out) const {
    Teacher::print(out);
    out << " " << rank;
}

void docent::input(istream &in) {
    Teacher::input(in);
    in>>rank;
    if (!in) {
        throw FormatError("missing rank");
    }
}

void docent::print_short(ostream& out) const {
    out << "Docent   " << get_surname() << " " << get_name()
        << ", " << get_work_exp() << " years, rank: " << rank;
}

string docent::get_type() const {
    return "Docent";
}
