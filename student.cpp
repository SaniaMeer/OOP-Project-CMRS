#include "Student.h"
#include <iostream>
#include <sstream>
using namespace std;

Student::Student() : Person() {
    program = "";
    semester = 0;
}

Student::Student(string name, string id, string program, int semester) : Person(name, id) {
    this->program = program;
    this->semester = semester;
}

Student::~Student() {}

void Student::setProgram(string program) {
    this->program = program;
}

void Student::setSemester(int semester) {
    this->semester = semester;
}

string Student::getProgram() {
    return program;
}

int Student::getSemester() {
    return semester;
}

void Student::showData() {
    cout << "ID: " << getId()
         << " | Name: " << getName()
         << " | Program: " << program
         << " | Semester: " << semester << endl;
}

string Student::toFileString() {
    return getId() + "," + getName() + "," + program + "," + to_string(semester);
}

Student Student::fromFileString(string line) {
    stringstream ss(line);
    string id, name, program, semStr;
    getline(ss, id, ',');
    getline(ss, name, ',');
    getline(ss, program, ',');
    getline(ss, semStr, ',');
    return Student(name, id, program, stoi(semStr));
}
