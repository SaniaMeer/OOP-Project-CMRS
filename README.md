# Campus Management & Record System
A C++ OOP based console application to manage campus records including students, teachers, courses, enrollment, attendance, and grades. All data is stored permanently in text files.

---

## Group Members

| Name | Roll Number |
|------|-------------|
| Sania Meer | 25021519-078 |
| Insa Maryam | 25021519-130 |

---

## About the Project
This system replaces manual record keeping with an automated solution. It is built using core OOP principles including inheritance, encapsulation, polymorphism, and abstraction. A Singleton class controls all six modules and handles all file operations.

---

## Features

- Add, view, search, update, and delete student and teacher records
- Add and manage courses with teacher assignment
- Enroll and drop students from courses
- Mark and view student attendance by date
- Add, update, and view student grades
- All data saved permanently in text files
- Duplicate ID detection for students, teachers, and courses
- Input validation for semester range and record existence

---

## System Modules

| Module | Description |
|--------|-------------|
| Student Management | Add, view, search, update, and delete student records |
| Teacher Management | Add, view, search, update, and delete teacher records |
| Course Management | Add, view, search courses and assign teachers |
| Enrollment Management | Enroll students, drop courses, view enrollment |
| Attendance Management | Mark and view student attendance |
| Grade Management | Add, update, and view student grades |

---

## File Structure

| File | Role |
|------|------|
| main.cpp | Entry point of the program |
| Person.h / Person.cpp | Abstract base class with name and id |
| Student.h / Student.cpp | Inherits Person, adds program and semester |
| Teacher.h / Teacher.cpp | Inherits Person, adds department and designation |
| Course.h / Course.cpp | Standalone class for course data |
| CampusSystem.h / CampusSystem.cpp | Singleton controller for all modules |

---

## Class Hierarchy

```
Person  (Abstract Base Class)
   |
   |-- Student  (Derived)
   |-- Teacher  (Derived)

Course        (Independent)
CampusSystem  (Singleton Controller)
```

---

## Text Files Generated

| File | Data Stored | Format |
|------|-------------|--------|
| students.txt | Student records | ID,Name,Program,Semester |
| teachers.txt | Teacher records | ID,Name,Department,Designation |
| courses.txt | Course records | ID,Name,CreditHours,TeacherID |
| enrollment.txt | Enrollment records | StudentID,CourseID |
| attendance.txt | Attendance records | StudentID,CourseID,Date,Status |
| grades.txt | Grade records | StudentID,CourseID,Grade |

---

## Student Limits

| Entity | Limit |
|--------|-------|
| Students | 100 |
| Teachers | 100 |
| Courses | 100 |
| Enrollment Records | 100 per read operation |
| Grade Records | 100 per read operation |

---

## Compilation (Windows)

Open Command Prompt in the project folder and run:

```
g++ -std=c++17 main.cpp Person.cpp Student.cpp Teacher.cpp Course.cpp CampusSystem.cpp -o campus_system
```

Then run the program:

```
campus_system.exe
```

---

## System Flow

```
Program Starts
      |
      v
CampusSystem created via getInstance()
      |
      v
Existing records loaded from txt files into arrays
      |
      v
Main Menu displayed to user
      |
      v
User selects a module and performs operations
      |
      v
Changes saved to txt files after every operation
      |
      v
User enters 0 to exit
      |
      v
Destructor saves final state to txt files
      |
      v
Program ends
```

---

<<<<<<< HEAD
*Campus Management & Record System — C++ OOP Project*
=======
*Campus Management & Record System — C++ OOP Project*
>>>>>>> 5964465b86d37d7e738cffa0b4366f9d2d95e89d
