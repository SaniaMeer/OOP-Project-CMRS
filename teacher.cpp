#include "Teacher.h"
#include <iostream>
#include <sstream>
using namespace std;

Teacher::Teacher() : Person() {
    department = "";
    designation = "";
}

Teacher::Teacher(string name, string id, string department, string designation) : Person(name, id) {
    this->department = department;
    this->designation = designation;
}

Teacher::~Teacher() {}

void Teacher::setDepartment(string department) {
    this->department = department;
}

void Teacher::setDesignation(string designation) {
    this->designation = designation;
}

string Teacher::getDepartment() {
    return department;
}

string Teacher::getDesignation() {
    return designation;
}

void Teacher::showData() {
    cout << "ID: " << getId()
         << " | Name: " << getName()
         << " | Department: " << department
         << " | Designation: " << designation << endl;
}

string Teacher::toFileString() {
    return getId() + "," + getName() + "," + department + "," + designation;
}

Teacher Teacher::fromFileString(string line) {
    stringstream ss(line);
    string id, name, department, designation;
    getline(ss, id, ',');
    getline(ss, name, ',');
    getline(ss, department, ',');
    getline(ss, designation, ',');
    return Teacher(name, id, department, designation);
}
