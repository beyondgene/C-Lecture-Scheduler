#include "types.h"
#include "utils.h"
#include "S_delete_lecture_prompt.h"
#include "S_update_timetable.h"
#include <iostream>
#include <fstream>
#include <algorithm>

extern vector<Lecture> temp;

void delete_lecture_prompt() {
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