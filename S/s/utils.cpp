#include "types.h"
#include "utils.h"
#include <iostream>
#include <regex>
#include <fstream>
#include <algorithm>

extern vector<Lecture> all_classes_list;

void print_lecture_list() { // 어디까지 출력할 지 정하기
    sort(all_classes_list.begin(), all_classes_list.end());
    cout << "0) 돌아가기\n";
    for (int i = 0; i < all_classes_list.size(); i++) {
        cout << i + 1 << ") " << all_classes_list[i].name << ' '
            << all_classes_list[i].num << ' ' << all_classes_list[i].professor_id << '\n';
    }
}

std::string ltrim(std::string const& str)  // 문자열 좌측 공백 제거
{
    return std::regex_replace(str, std::regex("^\\s+"), "");
}
std::string rtrim(std::string const& str)  // 문자열 우측 공백 제거
{
    return std::regex_replace(str, std::regex("\\s+$"), "");
}
std::string trim(std::string const& str)  // 문자열 좌우 공백 제거
{
    return ltrim(rtrim(str));
}

int check_num_input(int num) {
    string str;
    regex re("\\d+$");
    int ret = 0;
    bool is_num = true;
    getline(cin, str);
    trim(str);
    if (regex_match(str, re)) {
        ret = stoi(str);
    }
    else {
        is_num = false;
    }

    cout << "------------------------------------------------------------"
        "--------------\n";
    if (is_num) {
        if (0 <= ret && ret <= num) {
            return ret;
        }
        cout << "! " << ret << "번 항목이 존재하지 않습니다.\n"
            << "------------------------------------------------------------"
            "--------------\n";
        return -1;
    }
    else {
        cout << "! 잘못 입력했습니다. 범위(0~" << num
            << ") 안에서 다시 선택해주세요\n"
            << "-------------------------------------------------------------"
            "-------\n";
        return -1;
    }
}

int check_name(string name) {
    regex re("^[A-Z][a-z]{0,19}( [A-Z][a-z]{0,19}){0,2}$");

    if (regex_match(name, re)) {
        return 0;
    }
    else {
        return -1;
    }
}

int check_num(string num) {
    regex re("\\d{4}$");
    if (num.length() != 4) {
        return -1;
    }
    if (regex_match(num, re)) {
        return 0;
    }
    return -2;
}


int check_time(string time) {
    regex re("[0-4]((0[1-9])|(1[0-8])){2}$");

    if (regex_match(time, re)) {
        string sub1, sub2;
        sub1 = time.substr(1, 2);
        sub2 = time.substr(3, 4);
        if (stoi(sub1) >= stoi(sub2)) return -1;
        else
            return 0;
    }
    return -1;
}

void print_timetable_list() {
    ifstream file("C:\\Users\\이영진\\Desktop\\Gene\\건국대\\2학년 2학기\\전공기초프로젝트2\\timetables.txt");
    if (file.is_open()) {
        int lineNumber = 1;
        string line;
        while (getline(file, line)) {
            if (!line.empty()) {
                cout << lineNumber << ". " << line << endl;
                lineNumber++;
            }
        }
        file.close();
    }
    else {
        cout << "Unable to open file";
    }
}