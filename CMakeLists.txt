cmake_minimum_required(VERSION 3.20)
project(university_staff)

set(CMAKE_CXX_STANDARD 17)

add_executable(staff
        staff/main.cpp
        staff/teacher.cpp
        staff/docent.cpp
        staff/professor.cpp
        staff/HRDepartment.cpp)

add_executable(linked_list
        linked_list/main.cpp
        staff/teacher.cpp
        staff/docent.cpp)
target_include_directories(linked_list PRIVATE staff)
