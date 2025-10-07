#include "types.h"
#include "utils.h"
#include <iostream>
#include <fstream>
#include "S_add_lecture_prompt.h"
#include "S_update_timetable.h"

extern  string timetable_name;
extern  vector<Lecture> temp;
extern int selectedLectureIndex;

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
            } else {
                cout << "올바른 강의 번호를 입력하세요." << endl;
                return;
            }
        }
    }
}