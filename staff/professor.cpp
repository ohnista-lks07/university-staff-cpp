//
// Created by Олександра Огніста on 30.10.2026.
//

#include "professor.h"

professor::professor(): Teacher(), additional_load(false)
{}

professor::professor(string _name, string _surname, string _birthday, string _id, string _gender, string _degree,
    int _work_exp, const string *_subjects, int _subject_count, bool _additional_load):
Teacher(_name, _surname,  _birthday, _id,  _gender,
                  _degree,  _work_exp,  _subjects,  _subject_count), additional_load(_additional_load)
{}

professor::professor(const professor &p1): Teacher(p1) {
    additional_load = p1.additional_load;
}

void professor::set_additional_load(bool _additional_load) {
    additional_load = _additional_load;
}

bool professor::get_additional_load() const {
    return additional_load;
}

double professor::get_salary(int base_salary) const {
    double additional = (base_salary / 10) * 3;
    double base = Teacher::get_salary(base_salary);
    return additional + base;
}

bool professor::is_retired() const {
    Date d = filling();
    int age = 2026 - d.year;
    if (Teacher ::is_retired() || (age == 60 && 11 - d.month >= 6)) {
        return true;
    }
    return false;
}

professor & professor::operator=(const professor &p) {
    if (this == &p) return *this;
    (Teacher&)*this = (Teacher&)p;
    additional_load = p.additional_load;
    return *this;

}
professor & professor::operator=(const Teacher &t) {
    Teacher::operator=(t); //поля дочірного класу вирішила не чіпати, залишаються
    return *this;
}

professor professor::operator+(int n) {
    professor result(*this);
    result.set_work_exp(get_work_exp()+ n);
    return result;
}

professor professor::operator++(int) {
    professor old(*this);
    this->set_work_exp(get_work_exp()+ 100);
    return old;
}

Teacher * professor::clone()const {
    return new professor(*this);
}

void professor::print(ostream &out) const {
    Teacher::print(out);
    out << " " << additional_load;
}

void professor::input(istream &in) {
    Teacher::input(in);
    in >> additional_load;
    if (!in|| (additional_load != 0 && additional_load != 1)) {
        throw FormatError("additional load must be 0 or 1");
    }
}

void professor::print_short(ostream& out) const {
    out << "Professor " << get_surname() << " " << get_name()
        << ", " << get_work_exp() << " years, additional load: "
        << (additional_load ? "yes" : "no");
}

string professor::get_type() const {
    return "Professor";
}
