#include "Course.h"
#include <iostream>
#include <sstream>
using namespace std;

Course::Course() {
    courseId = "";
    courseName = "";
    creditHours = 0;
    assignedTeacherId = "None";
}

Course::Course(string courseId, string courseName, int creditHours) {
    this->courseId = courseId;
    this->courseName = courseName;
    this->creditHours = creditHours;
    this->assignedTeacherId = "None";
}

Course::~Course() {}

void Course::setCourseId(string courseId) {
    this->courseId = courseId;
}

void Course::setCourseName(string courseName) {
    this->courseName = courseName;
}

void Course::setCreditHours(int creditHours) {
    this->creditHours = creditHours;
}

void Course::setAssignedTeacherId(string teacherId) {
    this->assignedTeacherId = teacherId;
}

string Course::getCourseId() {
    return courseId;
}

string Course::getCourseName() {
    return courseName;
}

int Course::getCreditHours() {
    return creditHours;
}

string Course::getAssignedTeacherId() {
    return assignedTeacherId;
}

void Course::showData() {
    cout << "Course ID: " << courseId
         << " | Name: " << courseName
         << " | Credits: " << creditHours
         << " | Teacher ID: " << assignedTeacherId << endl;
}

string Course::toFileString() {
    return courseId + "," + courseName + "," + to_string(creditHours) + "," + assignedTeacherId;
}

Course Course::fromFileString(string line) {
    stringstream ss(line);
    string courseId, courseName, credStr, teacherId;
    getline(ss, courseId, ',');
    getline(ss, courseName, ',');
    getline(ss, credStr, ',');
    getline(ss, teacherId, ',');
    Course c(courseId, courseName, stoi(credStr));
    c.setAssignedTeacherId(teacherId);
    return c;
}
