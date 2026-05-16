#ifndef CAMPUSSYSTEM_H
#define CAMPUSSYSTEM_H

#include "Student.h"
#include "Teacher.h"
#include "Course.h"
using namespace std;

const int MAX_SIZE = 100;

class CampusSystem {
private:
    static CampusSystem* instance;

    Student students[MAX_SIZE];
    int studentCount;

    Teacher teachers[MAX_SIZE];
    int teacherCount;

    Course courses[MAX_SIZE];
    int courseCount;

    CampusSystem();

    void loadStudents();
    void loadTeachers();
    void loadCourses();

    void saveStudents();
    void saveTeachers();
    void saveCourses();

    bool studentExists(string id);
    bool teacherExists(string id);
    bool courseExists(string id);

public:
    static CampusSystem* getInstance();
    ~CampusSystem();

    void addStudent();
    void viewStudents();
    void searchStudent();
    void updateStudent();
    void deleteStudent();

    void addTeacher();
    void viewTeachers();
    void searchTeacher();
    void updateTeacher();
    void deleteTeacher();

    void addCourse();
    void viewCourses();
    void searchCourse();
    void assignTeacher();

    void enrollStudent();
    void dropCourse();
    void viewEnrollment();

    void markAttendance();
    void viewAttendance();

    void addGrade();
    void updateGrade();
    void viewGrades();

    void showStudentMenu();
    void showTeacherMenu();
    void showCourseMenu();
    void showEnrollmentMenu();
    void showAttendanceMenu();
    void showGradeMenu();
    void showMainMenu();
};

#endif
