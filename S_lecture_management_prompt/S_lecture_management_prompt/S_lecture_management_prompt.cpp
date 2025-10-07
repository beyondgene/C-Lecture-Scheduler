#include <iostream>
#include "types.h"
#include "utils.h"
#include "S_lecture_management_prompt.h"

using namespace std;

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