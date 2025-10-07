#include <iostream>
#include "types.h"
#include "utils.h"
#include <iostream>
#include <fstream>
#include <algorithm>

using namespace std;
        
string timetable_name;
vector<Lecture> temp;
int selectedLectureIndex = 0;
vector<Lecture> all_classes_list;

void S_lecture_management_prompt();
void S_add_lecture_prompt();
void S_delete_lecture_prompt();
void S_update_timetable(string name, vector<Lecture> list);
void S_main_prompt();

int main() {
    S_main_prompt();
    return 0;
}   

void S_main_prompt() {

    int main_btn;

    cout << "학생 메뉴" << endl;
    cout << "1) 강의추가/삭제" << endl;
    cout << "2) 시간표 관리" << endl;
    cout << "3) 대표 시간표 설정" << endl;

    cin >> main_btn;
    Lecture temp;
    temp.name = "System Programming";
    temp.num = "3152";
    temp.professor_id = "0000";

    all_classes_list.push_back(temp);

    switch (main_btn) {
    case 1: S_lecture_management_prompt();
        break;
    case 2: //S_timetable_management_prompt();
        break;
    case 3: //S_select_main_timetable_prompt();
        break;
    default: "명확한 값을 입력하세요.";
        S_main_prompt();
    }
}

void S_lecture_management_prompt() {
    int sel = 0;
    while (true) {
        cout << "> 학생팀\n"
            << "0) 돌아가기\n"
            << "1) 강의추가\n"
            << "2) 강의삭제\n"
            << "------------------------------------------------------------------"
            "--------\n"
            << "B07 Timetable: menu > ";
        cin >> sel;
        if (sel == 1) {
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

bool is_time_conflict(string time1, string time2) {
    // 시간 형식을 정수로 변환
    int t1 = stoi(time1);
    int t2 = stoi(time2);

    // 시간 중복 여부를 확인
    int t1_start = t1 / 100;
    int t1_end = t1 % 100;
    int t2_start = t2 / 100;
    int t2_end = t2 % 100;

    // 시간 중복 확인 로직
    if ((t1_start < t2_end && t1_end > t2_start) || (t2_start < t1_end && t2_end > t1_start)) {
        // 시간이 중복됨
        return true;
    }

    // 시간이 중복되지 않음
    return false;
}

bool is_addable(vector<Lecture> temp, int selectedLectureIndex, string selectedTimetable) {
    if (temp.empty()) {
        return true;
    }

    Lecture selectedLecture = all_classes_list[selectedLectureIndex - 1];
    for (int i = 0; i < temp.size(); i++) {
        Lecture temp2 = temp[i];
        if (selectedLecture.num == temp2.num) {
            for (int j = 0; j < temp2.tp_list.size(); j++) {
                for (int k = 0; k < selectedLecture.tp_list.size(); k++) {
                    if (selectedLecture.tp_list[k].day == temp2.tp_list[j].day) {
                        string t2 = selectedLecture.tp_list[k].time;
                        string t3 = temp2.tp_list[j].time;

                        // 시간 중복 확인 로직 추가
                        if (is_time_conflict(t2, t3)) {
                            return false;
                        }
                    }
                }
            }
        }
    }

    return true;
}

//bool is_addable(vector<Lecture> temp, string selectedLectureIndex) {
//    if (temp.empty()) {
//        return true;
//    }
//    Lecture temp2;
//    for (int i = 0; i < all_classes_list.size(); i++) {
//        if (all_classes_list.at(i).num == selectedLectureIndex) {
//            temp2 = all_classes_list.at(i);
//        }
//    }
//    for (int i = 0; i < temp.size(); i++) {
//        Lecture temp3;
//        for (int j = 0; j < all_classes_list.size(); i++) {
//            if (temp.at(i).num == all_classes_list.at(j).num) {
//                temp3 = all_classes_list.at(j);
//            }
//        }
//        for (int j = 0; j < temp3.tp_list.size(); j++) {
//            for (int k = 0; k < temp2.tp_list.size(); k++) {
//                if (temp2.tp_list.at(k).day == temp3.tp_list.at(j).day) {
//                    int t2 = stoi(temp2.tp_list.at(k).time);
//                    int t3 = stoi(temp3.tp_list.at(j).time);
//                    int t22 = t2 / 100;
//                    t2 %= 100;
//                    int t33 = t3 / 100;
//                    t3 %= 100;
//                    if ((t33 > t22 && t33 < t2) || (t22 > t33 && t22 < t3)) {
//                        return false;
//                    }
//                }
//            }
//        }
//    }
//
//    return true;
//}

void S_add_lecture_prompt() {
    ifstream file("C:\\Users\\이영진\\Desktop\\Gene\\건국대\\2학년 2학기\\전공기초프로젝트2\\timetables.txt");
    int selectedTimetableIndex = 0;
    cout << "------------------------------------------------------------------"
        "--------\n"
        << "시간표 존재 여부를 확인합니다.\n";
    int lineCount = 0;
    string line;
    while (getline(file, line)) {
        ++lineCount;
    }
    if (lineCount == 0) {
        cout << "시간표가 존재하지 않습니다." << endl;
        return;
    }
    else {
        cout << "시간표가 존재합니다!\n"
            << "------------------------------------------------------------------"
            "--------\n";
        while (true) {
            int sel = 0;
            cin.ignore();
            print_timetable_list();
            cout << "강의를 추가할 시간표를 선택해주세요 > \n";
            sel = check_num_input(lineCount);
            if (sel > 0) {
                selectedTimetableIndex = sel;
                string selectedTimetable;
                while (true) {
                    //<<  a번째 줄에 있는 시간표 이름 출력
                    for (int i = 1; i <= selectedTimetableIndex; i++) {
                        getline(file, selectedTimetable);
                    }

                    cout << "선택한 시간표 (" << selectedTimetable << ")의 강의 목록:\n"; // 여기서부터 출력이 원활하지가 않습니다...

                    vector<Lecture> selectedLectures;
                    for (int i = 0; i < all_classes_list.size(); i++) {
                        if (all_classes_list[i].num == selectedTimetable) {
                            selectedLectures.push_back(all_classes_list[i]);
                        }
                    }   

                    for (int i = 0; i < selectedLectures.size(); i++) {
                        cout << i + 1 << ") " << selectedLectures[i].name << " " << selectedLectures[i].num << endl;
                    }
                    cout << "------------------------------------------------------------------"
                        "--------\n"
                        << "시간표에 추가할 강의를 선택해주세요 > \n";
                    selectedLectureIndex = check_num_input(selectedLectures.size());

                    if (selectedLectureIndex == 0) {
                        return;
                    }
                    while (true) {
                        if (is_addable(selectedLectures, selectedLectureIndex, selectedTimetable)) {
                            temp.push_back(selectedLectures[selectedLectureIndex - 1]);
                            S_update_timetable(selectedTimetable, temp);
                            cout << "------------------------------------------------------------------"
                                "--------\n"
                                << "추가되었습니다!" << endl;
                        }
                        else {
                            cout << "------------------------------------------------------------------"
                                "--------\n"
                                << "올바른 강의 번호를 입력하세요 또는 강의 시간 중복이 있습니다." << endl;
                            return;
                        }
                    }
                }
            }
            else {
                continue;
            }
        }
    }
    file.close();
}

void S_delete_lecture_prompt() { //아래에 주석 해놓은 곳 전까지는 뼈대 맞게 했습니다..
    vector<Lecture>::iterator iter;
    ifstream file("C:\\Users\\이영진\\Desktop\\Gene\\건국대\\2학년 2학기\\전공기초프로젝트2\\timetables.txt");
    int selectedTimetableIndex = 0;
    cout << "------------------------------------------------------------------"
        "--------\n"
        << "시간표 존재 여부를 확인합니다.\n";
    int lineCount = 0;
    string line;
    while (getline(file, line)) {
        ++lineCount;
    }
    if (lineCount == 0) {
        cout << "시간표가 존재하지 않습니다." << endl;
        return;
    }
    else {
        cout << "시간표가 존재합니다!\n"
            << "------------------------------------------------------------------"
            "--------\n";
        while (true) {
            int sel = 0;
            cin.ignore();
            print_timetable_list();
            cout << "강의를 삭제할 시간표를 선택해주세요 > \n";
            sel = check_num_input(lineCount);
            if (sel > 0) {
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
                        print_lecture_list(); // print_lecture_list()말고 아래 코드 이용하여 수정해야할것 같아요
                        /*vector<Lecture> selectedLectures;
                    for (int i = 0; i < all_classes_list.size(); i++) {
                        if (all_classes_list[i].num == selectedTimetable) {
                            selectedLectures.push_back(all_classes_list[i]);
                        }
                    }   

                    for (int i = 0; i < selectedLectures.size(); i++) {
                        cout << i + 1 << ") " << selectedLectures[i].name << " " << selectedLectures[i].num << endl;
                    }*/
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
            else {
                continue;
            }
        }
    }
    file.close();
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