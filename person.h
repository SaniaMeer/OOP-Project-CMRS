#ifndef PERSON_H
#define PERSON_H

#include <string>
using namespace std;

class Person {
private:
    string name;
    string id;

public:
    Person();
    Person(string name, string id);
    virtual ~Person();

    void setName(string name);
    void setId(string id);
    string getName();
    string getId();

    virtual void showData() = 0;
};

#endif
