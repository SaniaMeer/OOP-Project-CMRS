#include "CampusSystem.h"
#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;

CampusSystem* CampusSystem::instance = nullptr;

CampusSystem::CampusSystem() {
    studentCount = 0;
    teacherCount = 0;
    courseCount = 0;
    loadStudents();
    loadTeachers();
    loadCourses();
}

CampusSystem::~CampusSystem() {
    saveStudents();
    saveTeachers();
    saveCourses();
}

CampusSystem* CampusSystem::getInstance() {
    if (instance == nullptr) {
        instance = new CampusSystem();
    }
    return instance;
}

void CampusSystem::loadStudents() {
    ifstream file("students.txt");
    string line;
    while (getline(file, line) && studentCount < MAX_SIZE) {
        if (!line.empty()) {
            students[studentCount] = Student::fromFileString(line);
            studentCount++;
        }
    }
    file.close();
}

void CampusSystem::loadTeachers() {
    ifstream file("teachers.txt");
    string line;
    while (getline(file, line) && teacherCount < MAX_SIZE) {
        if (!line.empty()) {
            teachers[teacherCount] = Teacher::fromFileString(line);
            teacherCount++;
        }
    }
    file.close();
}

void CampusSystem::loadCourses() {
    ifstream file("courses.txt");
    string line;
    while (getline(file, line) && courseCount < MAX_SIZE) {
        if (!line.empty()) {
            courses[courseCount] = Course::fromFileString(line);
            courseCount++;
        }
    }
    file.close();
}

void CampusSystem::saveStudents() {
    ofstream file("students.txt");
    for (int i = 0; i < studentCount; i++) {
        file << students[i].toFileString() << "\n";
    }
    file.close();
}

void CampusSystem::saveTeachers() {
    ofstream file("teachers.txt");
    for (int i = 0; i < teacherCount; i++) {
        file << teachers[i].toFileString() << "\n";
    }
    file.close();
}

void CampusSystem::saveCourses() {
    ofstream file("courses.txt");
    for (int i = 0; i < courseCount; i++) {
        file << courses[i].toFileString() << "\n";
    }
    file.close();
}

bool CampusSystem::studentExists(string id) {
    for (int i = 0; i < studentCount; i++) {
        if (students[i].getId() == id) {
            return true;
        }
    }
    return false;
}

bool CampusSystem::teacherExists(string id) {
    for (int i = 0; i < teacherCount; i++) {
        if (teachers[i].getId() == id) {
            return true;
        }
    }
    return false;
}

bool CampusSystem::courseExists(string id) {
    for (int i = 0; i < courseCount; i++) {
        if (courses[i].getCourseId() == id) {
            return true;
        }
    }
    return false;
}

void CampusSystem::addStudent() {
    if (studentCount >= MAX_SIZE) {
        cout << "Error: Student limit reached.\n";
        return;
    }
    string name, id, program;
    int semester;
    cout << "Enter Student ID: ";
    cin >> id;
    if (studentExists(id)) {
        cout << "Error: Student with this ID already exists.\n";
        return;
    }
    cout << "Enter Name: ";
    cin.ignore();
    getline(cin, name);
    cout << "Enter Program: ";
    getline(cin, program);
    cout << "Enter Semester (1-8): ";
    cin >> semester;
    if (semester < 1 || semester > 8) {
        cout << "Error: Semester must be between 1 and 8.\n";
        return;
    }
    students[studentCount] = Student(name, id, program, semester);
    studentCount++;
    saveStudents();
    cout << "Student added successfully.\n";
}

void CampusSystem::viewStudents() {
    if (studentCount == 0) {
        cout << "No students found.\n";
        return;
    }
    cout << "\n--- Student List ---\n";
    for (int i = 0; i < studentCount; i++) {
        students[i].showData();
    }
}

void CampusSystem::searchStudent() {
    string id;
    cout << "Enter Student ID to search: ";
    cin >> id;
    for (int i = 0; i < studentCount; i++) {
        if (students[i].getId() == id) {
            cout << "\n--- Student Found ---\n";
            students[i].showData();
            return;
        }
    }
    cout << "Student not found.\n";
}

void CampusSystem::updateStudent() {
    string id;
    cout << "Enter Student ID to update: ";
    cin >> id;
    for (int i = 0; i < studentCount; i++) {
        if (students[i].getId() == id) {
            string name, program;
            int semester;
            cout << "Enter new Name: ";
            cin.ignore();
            getline(cin, name);
            cout << "Enter new Program: ";
            getline(cin, program);
            cout << "Enter new Semester (1-8): ";
            cin >> semester;
            students[i].setName(name);
            students[i].setProgram(program);
            students[i].setSemester(semester);
            saveStudents();
            cout << "Student updated successfully.\n";
            return;
        }
    }
    cout << "Student not found.\n";
}

void CampusSystem::deleteStudent() {
    string id;
    cout << "Enter Student ID to delete: ";
    cin >> id;
    for (int i = 0; i < studentCount; i++) {
        if (students[i].getId() == id) {
            for (int j = i; j < studentCount - 1; j++) {
                students[j] = students[j + 1];
            }
            studentCount--;
            saveStudents();
            cout << "Student deleted successfully.\n";
            return;
        }
    }
    cout << "Student not found.\n";
}

void CampusSystem::addTeacher() {
    if (teacherCount >= MAX_SIZE) {
        cout << "Error: Teacher limit reached.\n";
        return;
    }
    string name, id, department, designation;
    cout << "Enter Teacher ID: ";
    cin >> id;
    if (teacherExists(id)) {
        cout << "Error: Teacher with this ID already exists.\n";
        return;
    }
    cout << "Enter Name: ";
    cin.ignore();
    getline(cin, name);
    cout << "Enter Department: ";
    getline(cin, department);
    cout << "Enter Designation: ";
    getline(cin, designation);
    teachers[teacherCount] = Teacher(name, id, department, designation);
    teacherCount++;
    saveTeachers();
    cout << "Teacher added successfully.\n";
}

void CampusSystem::viewTeachers() {
    if (teacherCount == 0) {
        cout << "No teachers found.\n";
        return;
    }
    cout << "\n--- Teacher List ---\n";
    for (int i = 0; i < teacherCount; i++) {
        teachers[i].showData();
    }
}

void CampusSystem::searchTeacher() {
    string id;
    cout << "Enter Teacher ID to search: ";
    cin >> id;
    for (int i = 0; i < teacherCount; i++) {
        if (teachers[i].getId() == id) {
            cout << "\n--- Teacher Found ---\n";
            teachers[i].showData();
            return;
        }
    }
    cout << "Teacher not found.\n";
}

void CampusSystem::updateTeacher() {
    string id;
    cout << "Enter Teacher ID to update: ";
    cin >> id;
    for (int i = 0; i < teacherCount; i++) {
        if (teachers[i].getId() == id) {
            string name, department, designation;
            cout << "Enter new Name: ";
            cin.ignore();
            getline(cin, name);
            cout << "Enter new Department: ";
            getline(cin, department);
            cout << "Enter new Designation: ";
            getline(cin, designation);
            teachers[i].setName(name);
            teachers[i].setDepartment(department);
            teachers[i].setDesignation(designation);
            saveTeachers();
            cout << "Teacher updated successfully.\n";
            return;
        }
    }
    cout << "Teacher not found.\n";
}

void CampusSystem::deleteTeacher() {
    string id;
    cout << "Enter Teacher ID to delete: ";
    cin >> id;
    for (int i = 0; i < teacherCount; i++) {
        if (teachers[i].getId() == id) {
            for (int j = i; j < teacherCount - 1; j++) {
                teachers[j] = teachers[j + 1];
            }
            teacherCount--;
            saveTeachers();
            cout << "Teacher deleted successfully.\n";
            return;
        }
    }
    cout << "Teacher not found.\n";
}

void CampusSystem::addCourse() {
    if (courseCount >= MAX_SIZE) {
        cout << "Error: Course limit reached.\n";
        return;
    }
    string courseId, courseName;
    int credits;
    cout << "Enter Course ID: ";
    cin >> courseId;
    if (courseExists(courseId)) {
        cout << "Error: Course with this ID already exists.\n";
        return;
    }
    cout << "Enter Course Name: ";
    cin.ignore();
    getline(cin, courseName);
    cout << "Enter Credit Hours: ";
    cin >> credits;
    courses[courseCount] = Course(courseId, courseName, credits);
    courseCount++;
    saveCourses();
    cout << "Course added successfully.\n";
}

void CampusSystem::viewCourses() {
    if (courseCount == 0) {
        cout << "No courses found.\n";
        return;
    }
    cout << "\n--- Course List ---\n";
    for (int i = 0; i < courseCount; i++) {
        courses[i].showData();
    }
}

void CampusSystem::searchCourse() {
    string id;
    cout << "Enter Course ID to search: ";
    cin >> id;
    for (int i = 0; i < courseCount; i++) {
        if (courses[i].getCourseId() == id) {
            cout << "\n--- Course Found ---\n";
            courses[i].showData();
            return;
        }
    }
    cout << "Course not found.\n";
}

void CampusSystem::assignTeacher() {
    string courseId, teacherId;
    cout << "Enter Course ID: ";
    cin >> courseId;
    cout << "Enter Teacher ID to assign: ";
    cin >> teacherId;
    if (!teacherExists(teacherId)) {
        cout << "Error: Teacher not found.\n";
        return;
    }
    for (int i = 0; i < courseCount; i++) {
        if (courses[i].getCourseId() == courseId) {
            courses[i].setAssignedTeacherId(teacherId);
            saveCourses();
            cout << "Teacher assigned to course successfully.\n";
            return;
        }
    }
    cout << "Course not found.\n";
}

void CampusSystem::enrollStudent() {
    string studentId, courseId;
    cout << "Enter Student ID: ";
    cin >> studentId;
    cout << "Enter Course ID: ";
    cin >> courseId;
    if (!studentExists(studentId)) {
        cout << "Error: Student not found.\n";
        return;
    }
    if (!courseExists(courseId)) {
        cout << "Error: Course not found.\n";
        return;
    }
    ifstream checkFile("enrollment.txt");
    string line;
    while (getline(checkFile, line)) {
        if (line == studentId + "," + courseId) {
            cout << "Error: Student is already enrolled in this course.\n";
            checkFile.close();
            return;
        }
    }
    checkFile.close();
    ofstream file("enrollment.txt", ios::app);
    file << studentId << "," << courseId << "\n";
    file.close();
    cout << "Student enrolled successfully.\n";
}

void CampusSystem::dropCourse() {
    string studentId, courseId;
    cout << "Enter Student ID: ";
    cin >> studentId;
    cout << "Enter Course ID to drop: ";
    cin >> courseId;
    ifstream file("enrollment.txt");
    string lines[MAX_SIZE];
    int lineCount = 0;
    string line;
    bool found = false;
    while (getline(file, line) && lineCount < MAX_SIZE) {
        if (line == studentId + "," + courseId) {
            found = true;
        } else {
            lines[lineCount] = line;
            lineCount++;
        }
    }
    file.close();
    if (!found) {
        cout << "Enrollment record not found.\n";
        return;
    }
    ofstream outFile("enrollment.txt");
    for (int i = 0; i < lineCount; i++) {
        outFile << lines[i] << "\n";
    }
    outFile.close();
    cout << "Course dropped successfully.\n";
}

void CampusSystem::viewEnrollment() {
    string studentId;
    cout << "Enter Student ID to view enrollment: ";
    cin >> studentId;
    ifstream file("enrollment.txt");
    string line;
    bool found = false;
    cout << "\n--- Enrolled Courses ---\n";
    while (getline(file, line)) {
        stringstream ss(line);
        string sId, cId;
        getline(ss, sId, ',');
        getline(ss, cId, ',');
        if (sId == studentId) {
            cout << "Course ID: " << cId << "\n";
            found = true;
        }
    }
    file.close();
    if (!found) {
        cout << "No enrollments found for this student.\n";
    }
}

void CampusSystem::markAttendance() {
    string studentId, courseId, date, status;
    cout << "Enter Student ID: ";
    cin >> studentId;
    cout << "Enter Course ID: ";
    cin >> courseId;
    cout << "Enter Date (DD-MM-YYYY): ";
    cin >> date;
    cout << "Enter Status (Present/Absent): ";
    cin >> status;
    if (!studentExists(studentId)) {
        cout << "Error: Student not found.\n";
        return;
    }
    if (!courseExists(courseId)) {
        cout << "Error: Course not found.\n";
        return;
    }
    ofstream file("attendance.txt", ios::app);
    file << studentId << "," << courseId << "," << date << "," << status << "\n";
    file.close();
    cout << "Attendance marked successfully.\n";
}

void CampusSystem::viewAttendance() {
    string studentId, courseId;
    cout << "Enter Student ID: ";
    cin >> studentId;
    cout << "Enter Course ID: ";
    cin >> courseId;
    ifstream file("attendance.txt");
    string line;
    bool found = false;
    cout << "\n--- Attendance Record ---\n";
    while (getline(file, line)) {
        stringstream ss(line);
        string sId, cId, date, status;
        getline(ss, sId, ',');
        getline(ss, cId, ',');
        getline(ss, date, ',');
        getline(ss, status, ',');
        if (sId == studentId && cId == courseId) {
            cout << "Date: " << date << " | Status: " << status << "\n";
            found = true;
        }
    }
    file.close();
    if (!found) {
        cout << "No attendance records found.\n";
    }
}

void CampusSystem::addGrade() {
    string studentId, courseId, grade;
    cout << "Enter Student ID: ";
    cin >> studentId;
    cout << "Enter Course ID: ";
    cin >> courseId;
    cout << "Enter Grade (A/B/C/D/F): ";
    cin >> grade;
    if (!studentExists(studentId)) {
        cout << "Error: Student not found.\n";
        return;
    }
    if (!courseExists(courseId)) {
        cout << "Error: Course not found.\n";
        return;
    }
    ofstream file("grades.txt", ios::app);
    file << studentId << "," << courseId << "," << grade << "\n";
    file.close();
    cout << "Grade added successfully.\n";
}

void CampusSystem::updateGrade() {
    string studentId, courseId, newGrade;
    cout << "Enter Student ID: ";
    cin >> studentId;
    cout << "Enter Course ID: ";
    cin >> courseId;
    cout << "Enter new Grade: ";
    cin >> newGrade;
    ifstream file("grades.txt");
    string lines[MAX_SIZE];
    int lineCount = 0;
    string line;
    bool found = false;
    while (getline(file, line) && lineCount < MAX_SIZE) {
        stringstream ss(line);
        string sId, cId, grade;
        getline(ss, sId, ',');
        getline(ss, cId, ',');
        getline(ss, grade, ',');
        if (sId == studentId && cId == courseId) {
            lines[lineCount] = studentId + "," + courseId + "," + newGrade;
            found = true;
        } else {
            lines[lineCount] = line;
        }
        lineCount++;
    }
    file.close();
    if (!found) {
        cout << "Grade record not found.\n";
        return;
    }
    ofstream outFile("grades.txt");
    for (int i = 0; i < lineCount; i++) {
        outFile << lines[i] << "\n";
    }
    outFile.close();
    cout << "Grade updated successfully.\n";
}

void CampusSystem::viewGrades() {
    string studentId;
    cout << "Enter Student ID to view grades: ";
    cin >> studentId;
    ifstream file("grades.txt");
    string line;
    bool found = false;
    cout << "\n--- Grade Report ---\n";
    while (getline(file, line)) {
        stringstream ss(line);
        string sId, cId, grade;
        getline(ss, sId, ',');
        getline(ss, cId, ',');
        getline(ss, grade, ',');
        if (sId == studentId) {
            cout << "Course ID: " << cId << " | Grade: " << grade << "\n";
            found = true;
        }
    }
    file.close();
    if (!found) {
        cout << "No grades found for this student.\n";
    }
}

void CampusSystem::showStudentMenu() {
    int choice;
    do {
        cout << "\n--- Student Menu ---\n";
        cout << "1. Add Student\n";
        cout << "2. View Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "0. Back\n";
        cout << "Choice: ";
        cin >> choice;
        if (choice == 1) addStudent();
        else if (choice == 2) viewStudents();
        else if (choice == 3) searchStudent();
        else if (choice == 4) updateStudent();
        else if (choice == 5) deleteStudent();
        else if (choice != 0) cout << "Invalid choice.\n";
    } while (choice != 0);
}

void CampusSystem::showTeacherMenu() {
    int choice;
    do {
        cout << "\n--- Teacher Menu ---\n";
        cout << "1. Add Teacher\n";
        cout << "2. View Teachers\n";
        cout << "3. Search Teacher\n";
        cout << "4. Update Teacher\n";
        cout << "5. Delete Teacher\n";
        cout << "0. Back\n";
        cout << "Choice: ";
        cin >> choice;
        if (choice == 1) addTeacher();
        else if (choice == 2) viewTeachers();
        else if (choice == 3) searchTeacher();
        else if (choice == 4) updateTeacher();
        else if (choice == 5) deleteTeacher();
        else if (choice != 0) cout << "Invalid choice.\n";
    } while (choice != 0);
}

void CampusSystem::showCourseMenu() {
    int choice;
    do {
        cout << "\n--- Course Menu ---\n";
        cout << "1. Add Course\n";
        cout << "2. View Courses\n";
        cout << "3. Search Course\n";
        cout << "4. Assign Teacher\n";
        cout << "0. Back\n";
        cout << "Choice: ";
        cin >> choice;
        if (choice == 1) addCourse();
        else if (choice == 2) viewCourses();
        else if (choice == 3) searchCourse();
        else if (choice == 4) assignTeacher();
        else if (choice != 0) cout << "Invalid choice.\n";
    } while (choice != 0);
}

void CampusSystem::showEnrollmentMenu() {
    int choice;
    do {
        cout << "\n--- Enrollment Menu ---\n";
        cout << "1. Enroll Student\n";
        cout << "2. Drop Course\n";
        cout << "3. View Enrollment\n";
        cout << "0. Back\n";
        cout << "Choice: ";
        cin >> choice;
        if (choice == 1) enrollStudent();
        else if (choice == 2) dropCourse();
        else if (choice == 3) viewEnrollment();
        else if (choice != 0) cout << "Invalid choice.\n";
    } while (choice != 0);
}

void CampusSystem::showAttendanceMenu() {
    int choice;
    do {
        cout << "\n--- Attendance Menu ---\n";
        cout << "1. Mark Attendance\n";
        cout << "2. View Attendance\n";
        cout << "0. Back\n";
        cout << "Choice: ";
        cin >> choice;
        if (choice == 1) markAttendance();
        else if (choice == 2) viewAttendance();
        else if (choice != 0) cout << "Invalid choice.\n";
    } while (choice != 0);
}

void CampusSystem::showGradeMenu() {
    int choice;
    do {
        cout << "\n--- Grade Menu ---\n";
        cout << "1. Add Grade\n";
        cout << "2. Update Grade\n";
        cout << "3. View Grades\n";
        cout << "0. Back\n";
        cout << "Choice: ";
        cin >> choice;
        if (choice == 1) addGrade();
        else if (choice == 2) updateGrade();
        else if (choice == 3) viewGrades();
        else if (choice != 0) cout << "Invalid choice.\n";
    } while (choice != 0);
}

void CampusSystem::showMainMenu() {
    int choice;
    cout << "====================================\n";
    cout << "  Campus Management & Record System \n";
    cout << "====================================\n";
    do {
        cout << "\n--- Main Menu ---\n";
        cout << "1. Student Management\n";
        cout << "2. Teacher Management\n";
        cout << "3. Course Management\n";
        cout << "4. Enrollment Management\n";
        cout << "5. Attendance Management\n";
        cout << "6. Grade Management\n";
        cout << "0. Exit\n";
        cout << "Choice: ";
        cin >> choice;
        if (choice == 1) showStudentMenu();
        else if (choice == 2) showTeacherMenu();
        else if (choice == 3) showCourseMenu();
        else if (choice == 4) showEnrollmentMenu();
        else if (choice == 5) showAttendanceMenu();
        else if (choice == 6) showGradeMenu();
        else if (choice != 0) cout << "Invalid choice. Try again.\n";
    } while (choice != 0);
    cout << "Exiting system. Goodbye!\n";
}
