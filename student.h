#ifndef STUDENT_H
#define STUDENT_H

#include "Person.h"
#include <string>
using namespace std;

class Student : public Person {
private:
    string program;
    int semester;

public:
    Student();
    Student(string name, string id, string program, int semester);
    ~Student();

    void setProgram(string program);
    void setSemester(int semester);
    string getProgram();
    int getSemester();

    void showData() override;
    string toFileString();
    static Student fromFileString(string line);
};

#endif
