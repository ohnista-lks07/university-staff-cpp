//
// Created by Олександра Огніста on 14.11.2026.
//

#include "HRDepartment.h"

HRDepartment::HRDepartment(): university("incognito"), capacity(8), size(0)  {
    hrd = new Teacher *[capacity];
}

HRDepartment::HRDepartment(string _university) : university(_university), capacity(8), size(0) {
    hrd = new Teacher *[capacity];
}

HRDepartment::HRDepartment(const HRDepartment &other) {
    size = other.size;
    capacity = other.capacity;
    university = other.university;
    hrd = new Teacher *[capacity];
    for (int i = 0; i < size; i++) {
        hrd[i] = other.hrd[i]->clone();
    }
}
HRDepartment & HRDepartment::operator=(const HRDepartment &other) {
    if (this == &other) return *this;
    for (int i = 0; i < size; i++) {
        delete hrd[i];
    }
    delete [] hrd;
    size = other.size;
    capacity = other.capacity;
    university = other.university;
    hrd = new Teacher *[capacity];
    for (int i = 0; i < size; i++) {
        hrd[i] = other.hrd[i] ->clone();
    }
    return *this;

}

HRDepartment::~HRDepartment() {
    for (int i = 0; i < size; i++) {
        delete hrd[i];
    }
    delete [] hrd;
}

int HRDepartment::get_size() const {
    return size;
}

string HRDepartment::get_university() const {
    return university;
}

void HRDepartment::set_university(string _university) {
    university = _university;
}

void HRDepartment::add(Teacher *t) {
    if (size >= capacity) {
        int new_capacity = capacity*2+1;
        Teacher** temp = new Teacher *[new_capacity];
        for (int i = 0; i < size; i++) {
            temp[i] = hrd[i];
        }
        delete[] hrd;
        hrd = temp;
        capacity = new_capacity;
    }
    hrd[size] = t->clone();
    size++;

}
void HRDepartment::remove_by_index(int index) {
    if (index < 0 || index >= size) {
        throw ArgumentError("index out of range");
    }
    delete hrd[index];
    for (int i = index; i < size - 1; i++) {
        hrd[i] = hrd[i+1];
    }
    size--;
}

void HRDepartment::remove_by_surname(string surname) {
    for (int i = 0; i < size; i++) {
        if (hrd[i]->get_surname() == surname) {
            remove_by_index(i); // бо можуть бути однофамільці
            i--; // бо при зсуві пропускає елементи, і не виходить перевірити всі
        }
    }

}

void HRDepartment::print(ostream &in) const {
    in << size << endl;
    in << university << endl;
    for (int i = 0 ; i < size; i++) {
        in << hrd[i]->get_type()[0] << " ";
        hrd[i]->print(in);
        in << endl;
    }
}

void HRDepartment::input(istream &out) {
    ofstream wrong("wrongFormat");
    for (int i = 0; i < size; i++) {
        delete hrd[i];
    }
    size = 0;
    // треба вилалити старі обʼєкти
    int n = 0;
    out >> n;
    if (n < 0) {
        throw FormatError("Negative count");
    }
    getline(out >> ws, university);
    if (!out) {
        throw FormatError("wrong name university");
    }
    string line;
    for (int i = 0; i < n; i++) {
        getline(out, line);//getline(in, line) — забрати цілий рядок
        if (!out) break;                    // рядків менше, ніж заявлено: просто зупиняємось
        if (line.empty()) { i--; continue; } // порожній рядок не рахуємо як викладача

        istringstream ss(line); //зробити з рядка міні-потік
        string marker; //istringstream робить з  тексту потік,
        //такий самий, як файл чи cin, але в ньому лише один рядок тепер з ss можна читати слово за словом
        ss >> marker;
        Teacher* t = nullptr;
        try {
            if (marker == "D") {
                t = new docent();
            } else if (marker == "P") {
                t = new professor();
            } else {
                throw FormatError("unknown marker " + marker); // невідомий тип, далі читати немає сенсу
            }
            t->input(ss);
            string extra;
            if (ss >> extra) { //перевіряємо, що нічого зайвого не лишилось
                throw FormatError("too many fields");
            }
            add(t);
        }catch (exception& e) {
            wrong << line << "   // " << e.what() << endl;
        }
        delete t;
    }
}

void HRDepartment::input(const string& filename) {
    ifstream in(filename);
    if (!in.is_open()) {
        throw FileError("file '" + filename + "' does not exist");
    }
    if (in.peek() == EOF) { // заглядаємо на перший символ, нічого не читаючи
        throw FileError("file '" + filename + "' is empty");
    }
    input(in); // версія з потоком
}

void HRDepartment::print(const string& filename) const {
    ofstream out(filename);
    if (!out.is_open()) {
        throw FileError("cannot create file '" + filename + "'");
    }
    print(out);
}

ostream& operator<<(ostream &in, const HRDepartment &h) {
    h.print(in);
    return in;
}

istream& operator>>(istream &out, HRDepartment &h) {
    h.input(out);
    return out;
}
Teacher* HRDepartment::get(int index) const {
    if (index < 0 || index >= size) {
        throw ArgumentError("index out of range");
    }
    return hrd[index];
}
void HRDepartment::print_short(ostream &out) const {
    out << university << " (" << size << " teachers)" << endl;
    for (int i = 0; i < size; i++) {
        out << i + 1 << ". ";
        hrd[i]->print_short(out);
        out << endl;
    }
}
void HRDepartment::print_short(const string& filename) const {
    ofstream out(filename);
    if (!out.is_open()) {
        throw FileError("cannot create file '" + filename + "'");
    }
    print_short(out);
}

void HRDepartment::sort() {
    for (int i = 1; i  < size; i++) {
        for (int j = 0; j < size-i; j++) {
             if (*hrd[j+1] < *hrd[j]) { // є метод що порівнює два елемента за прізвищем (*)
                 //- розіменування, нам потрібний обʼєкт
                Teacher* t = hrd[j];
                hrd[j] = hrd[j+1];
                hrd[j+1] = t;
            }
        }
    }

}

HRDepartment HRDepartment::round_date() const {
    HRDepartment result(university);      // новий відділ того самого університету
    for (int i = 0; i < size; i++) {
        if (hrd[i]->milestone_date()) {
            result.add(hrd[i]);           // add сам зробить clone і розширить масив
        }
    }
    return result;
}

HRDepartment HRDepartment::who_is_retired() const {
    HRDepartment result(university);
    for ( int i = 0; i < size; i++) {
        if (hrd[i]->get_type() == "Professor") {
            if (hrd[i]->is_retired()) {
                result.add(hrd[i]);
            }
        }
    }
    return result;
}

Teacher * HRDepartment::oldest() const {
    int age = 0, index = -1;
    for (int i = 0; i < size; i++) {
        if (hrd[i]->get_age() > age) {
            age = hrd[i]->get_age();
            index = i;
        }
    }
    if (index == -1) {
        throw ArgumentError("department is empty");
    }
    return hrd[index];
}

void HRDepartment::top_experience(int k, ostream& in ) const {
    if ( 0 >= k || k > size) {
        throw ArgumentError("k must be from 1 to size ");
    }
    // будемо сортувати копію а не оригінал
    HRDepartment copy(*this);
    for (int i = 1; i  < size; i++) {
        for (int j = 0; j < size-i; j++) {
            if (copy.hrd[j+1]->get_work_exp() > copy.hrd[j]->get_work_exp()) {
                Teacher* t = copy.hrd[j];
                copy.hrd[j] = copy.hrd[j+1];
                copy.hrd[j+1] = t;
            }
        }
    }
    for (int i = 0; i < k;i++) {
        in << copy.hrd[i]->get_type() <<": "  << copy.hrd[i]->get_name() << " "<<
            copy.hrd[i]->get_surname() << " " << copy.hrd[i]->get_work_exp() << " years work experience" << endl;
    }
}

double HRDepartment::all_salary(int base_salary) const {
    if (base_salary <= 0) {
        throw ArgumentError("Wrong base salary");
    }
    double salary = 0;
    for (int i = 0; i < size; i++) {
        salary += hrd[i]->get_salary(base_salary);
    }
    return salary;
}

HRDepartment HRDepartment::special_season(string season) const {
    if (season != "winter" && season != "spring" && season != "summer" && season != "autumn") {
        throw ArgumentError("Wrong season");
    }
    HRDepartment result(university);
    for (int i = 0; i < size; i++) {
        if (hrd[i]->get_type() == "Docent"){
            Date d = hrd[i]->filling();
            string seasonT;
            switch (d.month) {
                case 12:
                case 1:
                case 2:
                    seasonT =  "winter";
                    break;
                case 3:
                case 4:
                case 5:
                    seasonT = "spring";
                    break;
                case 6:
                case 7:
                case 8:
                    seasonT = "summer";
                    break;
                case 9:
                case 10:
                case 11:
                    seasonT =  "autumn";
                    break;
                    // дефолту тут не буде, місяці завжди  визначені
            }
            if (seasonT == season) {
                result.add(hrd[i]);
            }
        }
    }
    return result;
}

void HRDepartment::separation(docent **&masD, int &countD, professor **&masP, int &countP)const {
    countD = 0;
    countP = 0;
    for (int i = 0; i < size; i++) {
        if (hrd[i]->get_type() == "Docent") {
            countD++;
        }else if (hrd[i]->get_type() == "Professor") {
            countP++;
        }else {
            throw FormatError("Type one of teacher is wrong");
        }
    }
    docent** tempD = new docent*[countD];
    professor** tempP = new professor*[countP];
    int td = 0;
    int tp = 0;
    for (int i = 0; i < size; i++) {
        if (hrd[i]->get_type() == "Docent") {
            tempD[td] = static_cast<docent*>(hrd[i]->clone());
            td++;
        }else if (hrd[i]->get_type() == "Professor") {
            tempP[tp] = static_cast<professor*>(hrd[i]->clone());
            tp++;
        }else {
            throw FormatError("Type one of teacher is wrong");
        }
    }
    masD = tempD;
    masP = tempP;
}

