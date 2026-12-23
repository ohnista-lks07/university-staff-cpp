# 🎓 University Staff Manager

> A console app for a university department: load teachers from a file, sort, filter, count salaries and save the result.

![C++](https://img.shields.io/badge/C++-17-00599C?style=flat-square&logo=cplusplus)
![CMake](https://img.shields.io/badge/CMake-3.20+-064F8C?style=flat-square&logo=cmake)

The project has two programs: the staff manager, and a doubly linked list template that stores numbers, strings and the same teacher objects.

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

`docent` is the Ukrainian academic rank of associate professor.

## ✨ What it can do

- Load a department from a file and save it back
- Sort by surname, find the oldest teacher, show the top by experience
- Find professors of retirement age and people with a round date this year
- Calculate the total salary with bonuses for experience and position
- Add and remove teachers from the menu

## 🛡️ Broken data does not crash it

A wrong line is skipped and written to a separate file together with the reason:

```
D Andriy Tkachenko 31.13.2000 ...   // Wrong data: wrong month: 31.13.2000
X Petro Kovalenko 15.03.1998 ...    // Wrong data: unknown marker X
```

## 🧠 C++ used here

| Topic | Where |
|---|---|
| Inheritance and virtual methods | `Teacher`, `docent`, `professor` |
| Manual memory management, deep copy | `Teacher`, `HRDepartment` |
| Copying objects through a base pointer | `clone()` |
| Custom exceptions | `Errors.h` |
| Operator overloading | `teacher.h` |
| Templates | `linked_list/doubly_list.h` |

## 🚀 Run it

```bash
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

## 👩‍💻 Author

**Oleksandra Ohnista**, Applied Mathematics student at Ivan Franko National University of Lviv

[GitHub](https://github.com/ohnista-lks07)
