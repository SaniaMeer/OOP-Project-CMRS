#ifndef COURSE_H
#define COURSE_H

#include <string>
using namespace std;

class Course {
private:
    string courseId;
    string courseName;
    int creditHours;
    string assignedTeacherId;

public:
    Course();
    Course(string courseId, string courseName, int creditHours);
    ~Course();

    void setCourseId(string courseId);
    void setCourseName(string courseName);
    void setCreditHours(int creditHours);
    void setAssignedTeacherId(string teacherId);
    string getCourseId();
    string getCourseName();
    int getCreditHours();
    string getAssignedTeacherId();

    void showData();
    string toFileString();
    static Course fromFileString(string line);
};

#endif
