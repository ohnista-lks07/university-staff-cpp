# 🎓 University Staff Manager

> A console app for a university department: load teachers from a file, sort, filter, count salaries and save the result.

![C++](https://img.shields.io/badge/C++-17-00599C?style=flat-square&logo=cplusplus)
![CMake](https://img.shields.io/badge/CMake-3.20+-064F8C?style=flat-square&logo=cmake)

The project has two programs:

- **staff**: manages a department of docents and professors through a menu
- **linked_list**: a doubly linked list template that stores numbers, strings, characters and `docent` objects

The collections are written by hand, without STL containers, to practise memory management and OOP.

## 🧩 Class structure

```mermaid
classDiagram
    Teacher <|-- docent
    Teacher <|-- professor
    HRDepartment o-- Teacher
    class Teacher {
        <<abstract>>
        +clone()*
        +get_type()*
        +print_short()*
        +get_salary()
        +is_retired()
    }
    class docent {
        -string rank
    }
    class professor {
        -bool additional_load
    }
    class HRDepartment {
        -Teacher** hrd
        +add()
        +sort()
        +top_experience()
    }
```

`HRDepartment` stores an array of `Teacher*`, so docents and professors live in one collection, and each object uses its own version of the virtual methods.

`docent` is the Ukrainian academic rank of associate professor.

## ✨ Features

| Menu item | What it does |
|---|---|
| Print | Full or short list, on the screen and in a file |
| Sort | By surname |
| Round date | People whose age this year is a multiple of 10 |
| Retirement | Professors of retirement age |
| Oldest | The oldest teacher in the department |
| Top-k | Teachers with the most experience |
| Total salary | Sum for the whole department |
| Season | Docents born in the chosen season |
| Add / Remove | New teacher, or removal by number or surname |
| Separate | Splits the department into docents and professors |
| Save / Open | Works with any file in the same format |

## 💰 How the salary is counted

The base salary gets two bonuses:

| Experience | Bonus |
|---|---|
| less than 3 years | 0% |
| 3 to 9 years | 10% |
| 10 to 19 years | 20% |
| 20 years or more | 30% |

| Position | Bonus |
|---|---|
| Docent | 20% |
| Professor | 30% |

`get_salary()` is virtual: the base class counts the experience bonus, and the derived classes add their own.

## 📄 Data format

The first line is the number of teachers, the second is the university, then one teacher per line:

```
2
KNU
D Oleh Bondar 05.02.1983 901234567 male Candidate 8 1 Numerical_Methods Senior_Researcher
P Taras Lysenko 21.06.1958 789012345 male Doctor 42 2 Differential_Equations Functional_Analysis 1
```

`D` is a docent and ends with a rank. `P` is a professor and ends with `0` or `1` for additional load.

## 🛡️ Broken data does not crash it

A wrong line is skipped and written to the `wrongFormat` file with the reason:

```
D Andriy Tkachenko 31.13.2000 ...   // Wrong data: wrong month: 31.13.2000
X Petro Kovalenko 15.03.1998 ...    // Wrong data: unknown marker X
```

There are three custom exceptions: `FileError`, `FormatError` and `ArgumentError`.

## 🔗 Doubly linked list

`listD<T>` supports adding and removing at both ends, sorting, copying, and printing in both directions. It also has three extra methods:

| Method | What it does |
|---|---|
| `remove_similar()` | Leaves one element from each group of equal neighbours |
| `find_min_swap()` | Moves all minimum elements to the end |
| `find_push_max(d)` | Inserts `d` before every maximum element |

## 🧠 C++ used here

| Topic | Where |
|---|---|
| Inheritance, abstract class, virtual methods | `Teacher`, `docent`, `professor` |
| Deep copy, copy constructor, `operator=` | `Teacher`, `HRDepartment`, `listD` |
| Copying objects through a base pointer | `clone()` |
| Custom exceptions | `Errors.h` |
| Operator overloading | `teacher.h` |
| Templates | `linked_list/doubly_list.h` |
| File and string streams | `HRDepartment.cpp` |

## 🚀 Run it

```bash
git clone https://github.com/ohnista-lks07/university-staff-cpp.git
cd university-staff-cpp
cmake -B build
cmake --build build
./build/staff
```

Enter `data/hrd_data.txt` as the file name.

The linked list demo:

```bash
./build/linked_list
```

Run both from the project folder, so they can find `data/`. All people in the data files are fictional.

## 📁 Files

```
├── staff/          classes, exceptions and the menu
├── linked_list/    list template and its demo
├── data/           sample files
└── CMakeLists.txt
```

## 👩‍💻 Author

**Oleksandra Ohnista**, Applied Mathematics student at Ivan Franko National University of Lviv

[GitHub](https://github.com/ohnista-lks07)
