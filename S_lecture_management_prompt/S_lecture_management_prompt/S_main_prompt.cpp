#include <iostream>
#include "types.h"
#include "utils.h"
#include <iostream>
#include <fstream>
#include <algorithm>

using namespace std;

extern  string timetable_name;
extern  vector<Lecture> temp;
extern int selectedLectureIndex;

void S_lecture_management_prompt();
void S_add_lecture_prompt();
void S_delete_lecture_prompt();
void S_update_timetable(string name, vector<Lecture> list);
void S_main_prompt();

int main() {
    S_main_prompt();
    return 0;
}

void S_lecture_management_prompt() {
    int sel;
    while (true) {
        cout << ">안녕하세요\n"
            << "0) ㅎ\n"
            << "1) ㅎ\n"
            << "2) ㅎ\n"
            << "------------------------------------------------------------------"
            "--------\n"
            << "B07 Timetable: menu > ";

        if ((sel = check_num_input(2)) == 1) {
            S_add_lecture_prompt();
        }
        else if (sel == 2) {
            S_delete_lecture_prompt();
        }
        else {
            return;
        }
    }
}

bool is_addable() {
    if (selectedLectureIndex >= 1 && selectedLectureIndex <= temp.size()) {
        return false;
    }
    else {
        return true;
    }
}

void S_add_lecture_prompt() {
    print_lecture_list();
    print_timetable_list();

    int timetablenum;
    cout << "위의 강의 시간표들중에 원하는 시간표를 선택해주세요";
    cin >> timetablenum;
    check_num_input(timetablenum);

    ifstream file("timetables.txt");
    string selectedTimetable;

    for (int i = 1; i <= timetablenum; i++) {
        getline(file, selectedTimetable);
    }
    file.close();


    while (true) {
        cout << "추가할 강의의 번호를 입력하세요 (0으로 돌아가기): ";
        cin >> selectedLectureIndex;
        check_num_input(selectedLectureIndex);

        if (selectedLectureIndex == 0) {
            return;
        }
        while (true) {
            if (is_addable() == true) {
                temp.push_back(temp[selectedLectureIndex - 1]);
                S_update_timetable("timetables.txt", temp);
                cout << "강의가 성공적으로 추가되었습니다." << endl;
            }
            else {
                cout << "올바른 강의 번호를 입력하세요." << endl;
                return;
            }
        }
    }
}

void S_delete_lecture_prompt() {
    int sel;
    vector<Lecture>::iterator iter;

    print_lecture_list();
    print_timetable_list();

    int timetablenum;
    cout << "위의 강의 시간표들중에 원하는 시간표를 선택해주세요";
    cin >> timetablenum;
    check_num_input(timetablenum);

    ifstream file("timetables.txt");
    string selectedTimetable;

    for (int i = 1; i <= timetablenum; i++) {
        getline(file, selectedTimetable);
    }
    file.close();

    while (true) {
        cout << "삭제할 강의가 있는지 확인합니다.\n";
        if (temp.empty()) {
            cout << "! 삭제할 강의가 존재하지 않습니다.\n"
                << "------------------------------------------------------------"
                "--------------\n";
            return;
        }
        cout << "삭제할 강의가 존재합니다.\n"
            << "------------------------------------------------------------"
            "--------------\n";

        while (true) {
            print_lecture_list();
            cout << "삭제할 번호를 입력해주세요 > ";
            if ((sel = check_num_input(temp.size())) > 0) {
                iter = find(temp.begin(), temp.end(),
                    temp[sel - 1]);
            }
            else {
                return;
            }
        }

        while (true) {
            cout << "1) 예\n"
                << "0) 아니오 \n"
                << "정말 삭제하시겠습니까? > ";
            if ((sel = check_num_input(1)) == 1) {
                temp.erase(iter);
                cout << "삭제가 완료되었습니다.\n"
                    << "------------------------------------------------------------"
                    "--------------\n";
                break;
            }
            else {
                return;
            }
        }
    }
}

void S_update_timetable(string name, vector<Lecture> list) {

    ifstream infile("timetables.txt");
    if (!infile) {
        cout << "시간표 파일을 열 수 없습니다." << endl;
        return;
    }

    ofstream outfile("temp_timetables.txt");
    if (!outfile) {
        cout << "임시 파일을 생성할 수 없습니다." << endl;
        return;
    }

    string line;

    while (getline(infile, line)) {
        if (line.find(name) == 0) {
            outfile << name << " ";
            for (Lecture lecture : list) {
                outfile << lecture.name << " " << lecture.num << " ";
            }
            outfile << endl;
        }
        else {
            outfile << line << endl;
        }
    }

    infile.close();
    outfile.close();

    if (rename("temp_timetables.txt", "timetables.txt") != 0) {
        cout << "시간표 파일을 업데이트하는데 문제가 발생했습니다." << endl;
    }
    else {
        cout << "시간표가 업데이트되었습니다." << endl;
    }
}

void S_main_prompt() {

    int main_btn;

    cout << "Student Main" << endl;
    cout << "1) no.. " << endl;
    cout << "2) Time Table Management" << endl;
    cout << "3) Main Time Table Setting" << endl;

    cin >> main_btn;

    switch (main_btn) {
    case 1: S_lecture_management_prompt();
        break;
    case 2: //S_timetable_management_prompt();
        break;
    case 3: //S_select_main_timetable_prompt();
        break;
    default: "Please enter the correct value.";
        S_main_prompt();
    }
}