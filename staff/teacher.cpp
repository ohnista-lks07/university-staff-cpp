#include "teacher.h"

Teacher::Teacher() :
    name("incognito"),
    surname("incognito"),
    birthday("00.00.0000"),
    id("000000000"),
    work_experience(0),
    subjects(nullptr),
    subject_count(0)
{}
Teacher::Teacher(string _name, string _surname, string _birthday, string _id, string _gender,
                 string _degree, int _work_exp, const string* _subjects, int _subject_count) :
    name(_name),
    surname(_surname),
    birthday(_birthday),
    id(_id),
    gender(_gender),
    degree(_degree),
    work_experience(_work_exp),
    subject_count(_subject_count)
{
    // глибока копія масиву дисциплін
    subjects = new string[subject_count];
    for (int i = 0; i < subject_count; i++) {
        subjects[i] = _subjects[i];
    }
}


Teacher::Teacher(const Teacher &a){
    name = a.name;
    surname = a.surname;
    gender = a.gender;
    degree = a.degree;
    work_experience = a.work_experience;
    birthday = a.birthday;
    id = a.id;
    // глибока копія масиву дисциплін
    subject_count = a.subject_count;
    subjects = new string[subject_count];
    for (int i = 0; i < subject_count; i++) {
        subjects[i] = a.subjects[i];
    }
}

Teacher::~Teacher() {
    delete[] subjects;
}

Teacher & Teacher::operator=(const Teacher &a) {
    if (this == &a) return *this;
    delete[] subjects; // звільняємо старий масив
    name = a.name;
    surname = a.surname;
    birthday = a.birthday;
    id = a.id;
    gender = a.gender;
    degree = a.degree;
    work_experience = a.work_experience;
    // глибока копія масиву дисциплін
    subject_count = a.subject_count;
    subjects = new string[subject_count];
    for (int i = 0; i < subject_count; i++) {
        subjects[i] = a.subjects[i];
    }
    return *this;
}

void Teacher::set_name(string _name) {
    this -> name = _name;
}

void Teacher::set_surname(string _surname) {
    this  -> surname = _surname;
}

void Teacher::set_birth(string _birth) {
    birthday =  _birth;
}

void Teacher::set_id(string _id) {
    id =  _id;
}

void Teacher::set_gender(string _gender) {
    this -> gender = _gender;
}

void Teacher::set_degree(string _degree) {
    this -> degree = _degree;
}

void Teacher::set_work_exp(int _work_exp) {
    this -> work_experience = _work_exp;
}

void Teacher::set_subjects(const string* _subjects, int _subject_count) {
    if (_subject_count < 0 || (_subject_count > 0 && _subjects == nullptr)) {
        throw ArgumentError("wrong subjects for set_subjects");
    }
    // спочатку створюємо новий масив і копіюємо (глибока копія),
    string* temp = new string[_subject_count];
    for (int i = 0; i < _subject_count; i++) {
        temp[i] = _subjects[i];
    }
    delete[] subjects;
    subjects = temp;
    subject_count = _subject_count;
}

//
string Teacher::get_name() const {
    return name;
}

string Teacher::get_surname() const {
    return surname;
}

string Teacher::get_birth() {
    return birthday;
}

string  Teacher::get_id(){
    return id;
}

string Teacher::get_gender() const {
    return gender;
}

string Teacher::get_degree() const {
    return degree;
}

int Teacher::get_work_exp() const {
    return work_experience;
}

int Teacher::get_subject_count() const {
    return subject_count;
}

int Teacher::get_age() const {
    return 2026- get_year();
}

//методи
int Teacher::get_experience() const {
    int category = 0;
    if (work_experience < 3) {
        category = 1;
        return category;
    }else if ( work_experience >= 3 && work_experience < 10) {
        category = 2;
        return category;
    }else if (work_experience >= 10 && work_experience < 20) {
        category = 3;
        return category;
    }else {
        category = 4;
        return category;
    }
}

double Teacher::get_salary(int base_salary) const {
    // за категорією стажу ми додаємо надбавку до окладу
    int category = get_experience();
    //10% від окладу — за наявності педагогічного стажу понад 3 роки;
    //20% від окладу — за наявності педагогічного стажу понад 10 років;
    //30% від окладу — за наявності педагогічного стажу понад 20 років;
    double salary = base_salary;
    if (category == 1) {
        return salary;
    }else if (category == 2) {
        salary += (salary / 10);
        return salary;
    }else if ( category == 3) {
        salary += ((salary / 10)* 2);
        return salary;
    }else {
        salary += ((salary / 10)* 3);
        return salary;
    }
}
//
int Teacher :: get_year()const {
    return stoi(birthday.substr(6, 4));
}
bool Teacher::is_retired() const {
    int year = get_year();
    if (2026 - year > 60 ) {
        return true;
    }else {
        return false;
    }
}

Date Teacher::filling()const {
    int day = stoi(birthday.substr(0, 2));
    int month = stoi(birthday.substr(3, 2));
    int year = get_year();
    Date d;
    d.day = day;
    d.month = month;
    d.year = year;
    return d;
}

bool Teacher::milestone_date() const {
    if ((2026 - get_year()) % 10 == 0) {
        return true;
    }
    return false;
}

// вивід та ввід
void Teacher::print() const {
    cout << "Name and surname : " << name << " " << surname << endl;
    Date d = filling();
    cout << "Birthday : "
            "\nDay - " << d.day <<
            "\nMonth - " << d.month <<
            "\nYear - " << d.year << endl;
    cout << "ID : " << id << endl;
    cout << "Gender : " << gender << endl;
    cout << "Degree : " << degree << endl;
    cout << "Work experience : " << work_experience << endl;
    cout << "Subjects (" << subject_count << ") : " << endl;
    for (int i = 0; i < subject_count; i++) {
        cout << "  " << subjects[i] << endl;
    }
}

void Teacher::print(ostream &os) const {
    os << name << ' ' << surname << ' ' << birthday << ' ' << id << ' '
         << gender << ' ' << degree << ' ' << work_experience << ' ' << subject_count;
    for (int i = 0; i < subject_count; i++) {
        os << ' ' << subjects[i];
    }
}

void Teacher::input() {
    cout << "Enter information about Teacher : " << endl;
    cout << "Name and surname : "; cin >> name >> surname;
    cout << "Birthday (dd.mm.yyyy) : "; cin >> birthday;
    cout << "ID : "; cin >> id;
    cout << "Gender : "; cin >> gender;
    cout << "Degree : "; cin >> degree;
    cout << "Work experience : "; cin >> work_experience;
    delete[] subjects;
    cout << "Number of subjects : "; cin >> subject_count;
    subjects = new string[subject_count];
    for (int i = 0; i < subject_count; i++) {
        cout << "Subject " << i + 1 << " : "; getline(cin >> ws, subjects[i]);
    }
}
void Teacher::input(istream& in) {
    in >> name >> surname >> birthday >> id >> gender >> degree >> work_experience;
    if (!in) {
        throw FormatError("Not enough fields or wrong number");
    }
    check_date();
    if (work_experience < 0 || work_experience > get_age()) {
        throw FormatError("Wrong work experience");
    }
    in >> subject_count;
    if (subject_count < 0) {
        throw FormatError("Negative subjects count");
    }
    string* temp = new string[subject_count];
    for (int i = 0; i < subject_count; i++) {
        in >> temp[i];
    }
    if (!in) {
        delete[] temp;              // прибираємо за собою перед throw
        throw FormatError("subjects are less than stated");
    }
    delete[] subjects;
    subjects = temp;


}

// порівняння за прізвищем (лексикографічно)
bool Teacher::operator<(const Teacher &t1) const {
    if (surname < t1.surname) {
        return true;
    }
    return false;
}

bool Teacher::operator>(const Teacher &t1) const {
    if (surname > t1.surname) {
        return true;
    }
    return false;
}

bool Teacher::operator==(const Teacher &t1) const {
    if ( name == t1.name && surname == t1.surname) {
        return true;
    }
    return false;
}

bool Teacher::operator!=(const Teacher &t1) const {
    if ( name != t1.name || surname != t1.surname) {
        return true;
    }
    return false;
}

Teacher & Teacher::operator++() {
    work_experience += 100;
    return *this;
}

int operator+(int n, const Teacher &t1) {
    return n + t1.work_experience;
}

ostream& operator<<(ostream &out, const Teacher &t1) {
    t1.print(out);
    return out;
}

istream& operator>>(istream &in, Teacher &t1) {
    t1.input(in);
    return in;
}

int Teacher::operator+(const Teacher& t) const {
    return work_experience + t.work_experience;
}

Teacher::operator string() const {
    // коротка інформація про викладача одним рядком
    string result = surname + " " + name + ", " + degree +", experience " + to_string(work_experience) + ", subjects: ";
    for (int i = 0; i < subject_count; i++) {
        result += subjects[i];
        result += " ";
    }
    return result;
}

void Teacher::check_date() {
    if (birthday.size() != 10) { // розмір
        throw FormatError("date must be dd.mm.yyyy: " + birthday);
    }
    if (birthday[2] != '.' || birthday[5] != '.') { // чи правильно стоять крапки
        throw FormatError("wrong separators in date: " + birthday);
    }
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue; // це там де крапки, пропускаємо
        if (!isdigit(birthday[i])) {
            throw FormatError("date contains letter/s: " + birthday);
        }
    }
    Date d = filling();
    if (d.month < 1 || d.month > 12) {
        throw FormatError("wrong month: " + birthday);
    }
    if (d.day < 1 || d.day > 31) {
        throw FormatError("wrong day: " + birthday);
    }
    if (d.year < 1900 ||  d.year > 2026) {
        throw FormatError("wrong year: " + birthday);
    }

}
