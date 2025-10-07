#ifndef TYPES_H
#define TYPES_H

#include<string>
#include<vector>

using namespace std;

enum Day { MON, TUE, WED, THU, FRI };

typedef struct TimePlace {
    Day day;
    string classroom;
    string time;
} tp;

class Lecture {
public:
    string name;
    string num;
    string professor_id;
    vector<tp> tp_list;

    Lecture(string name_, string num_, string professor_id_) : name(name_), num(num_), professor_id(professor_id_) {}
    Lecture() {}

    bool operator<(Lecture rhs) { return num < rhs.num; }
    bool operator==(Lecture rhs) { return num == rhs.num; }
};

#endif TYPES_H