#ifndef TEACHER_H
#define TEACHER_H

#include "Person.h"
#include <string>
using namespace std;

class Teacher : public Person {
private:
    string department;
    string designation;

public:
    Teacher();
    Teacher(string name, string id, string department, string designation);
    ~Teacher();

    void setDepartment(string department);
    void setDesignation(string designation);
    string getDepartment();
    string getDesignation();

    void showData() override;
    string toFileString();
    static Teacher fromFileString(string line);
};

#endif
