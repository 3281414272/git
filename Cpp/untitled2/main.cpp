#include "ScoreManager.h"
#include "FilePicker.h"
#include <iostream>
#include <limits>
#include <cctype>


using namespace std;

void displayMenu() {
    cout << "\n========== 学生成绩管理系统 ==========" << endl;
    cout << "1. 添加学生" << endl;
    cout << "2. 删除学生" << endl;
    cout << "3. 修改学生信息" << endl;
    cout << "4. 添加学生成绩" << endl;
    cout << "5. 删除学生成绩" << endl;
    cout << "6. 修改学生成绩" << endl;
    cout << "7. 查看所有学生" << endl;
    cout << "8. 查看学生详细信息" << endl;
    cout << "9. 查看班级统计" << endl;
    cout << "10. 查看总体统计" << endl;
    cout << "11. 按学号排序" << endl;
    cout << "12. 按姓名排序" << endl;
    cout << "13. 按平均成绩排序" << endl;
    cout << "14. 按成绩区间查询" << endl;
    cout << "15. 查询不及格课程" << endl;
    cout << "16. 保存到文件" << endl;
    cout << "17. 从文件加载" << endl;
    cout << "0. 退出系统" << endl;
    cout << "=====================================" << endl;
    cout << "请选择操作: ";
}

void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    ScoreManager manager;
    int choice;

    do {
        displayMenu();
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            clearInputBuffer();
            cout << "输入无效，请重新选择！" << endl;
            continue;
        }

        clearInputBuffer();

        switch (choice) {
        case 0:
            cout << "感谢使用学生成绩管理系统！" << endl;
            break;

        case 1: {  // 添加学生
            Student student;
            cout << "\n--- 添加学生 ---" << endl;
            cin >> student;

            if (manager.addStudent(student)) {
                cout << "学生添加成功！" << endl;
            }
            else {
                cout << "学生添加失败，学号可能已存在！" << endl;
            }
            break;
        }

        case 2: {  // 删除学生
            int id;
            cout << "\n--- 删除学生 ---" << endl;
            cout << "请输入要删除学生的学号: ";
            cin >> id;
            clearInputBuffer();

            if (manager.removeStudent(id)) {
                cout << "学生删除成功！" << endl;
            }
            else {
                cout << "未找到学号为 " << id << " 的学生！" << endl;
            }
            break;
        }

        case 3: {  // 修改学生信息
            int oldId;
            cout << "\n--- 修改学生信息 ---" << endl;
            cout << "请输入要修改学生的学号: ";
            cin >> oldId;
            clearInputBuffer();

            Student* oldStudent = manager.findStudent(oldId);
            if (oldStudent == nullptr) {
                cout << "未找到学号为 " << oldId << " 的学生！" << endl;
            }
            else {
                cout << "当前学生信息:" << endl;
                cout << *oldStudent << endl;

                Student newStudent;
                cout << "\n请输入新的学生信息:" << endl;
                cin >> newStudent;

                if (manager.modifyStudent(oldId, newStudent)) {
                    cout << "学生信息修改成功！" << endl;
                }
                else {
                    cout << "修改失败，新学号可能已存在！" << endl;
                }
            }
            break;
        }

        case 4: {  // 添加学生成绩
            int studentId;
            cout << "\n--- 添加学生成绩 ---" << endl;
            cout << "请输入学生学号: ";
            cin >> studentId;
            clearInputBuffer();

            Score score;
            cin >> score;

            if (manager.addScoreToStudent(studentId, score)) {
                cout << "成绩添加成功！" << endl;
            }
            else {
                cout << "成绩添加失败，课程已存在或学号不存在！" << endl;
            }
            break;
        }

        case 5: {  // 删除学生成绩
            int studentId;
            string courseName;
            cout << "\n--- 删除学生成绩 ---" << endl;
            cout << "请输入学生学号: ";
            cin >> studentId;
            clearInputBuffer();

            cout << "请输入课程名称: ";
            getline(cin, courseName);

            if (manager.removeScoreFromStudent(studentId, courseName)) {
                cout << "成绩删除成功！" << endl;
            }
            else {
                cout << "成绩删除失败，可能不存在该课程！" << endl;
            }
            break;
        }

        case 6: {  // 修改学生成绩
            int studentId;
            string courseName;
            double newScore;
            cout << "\n--- 修改学生成绩 ---" << endl;
            cout << "请输入学生学号: ";
            cin >> studentId;
            clearInputBuffer();

            cout << "请输入课程名称: ";
            getline(cin, courseName);

            cout << "请输入新成绩: ";
            cin >> newScore;
            clearInputBuffer();

            if (manager.modifyStudentScore(studentId, courseName, newScore)) {
                cout << "成绩修改成功！" << endl;
            }
            else {
                cout << "成绩修改失败，可能不存在该课程！" << endl;
            }
            break;
        }

        case 7:  // 查看所有学生
            manager.showAllStudents();
            break;

        case 8: {  // 查看学生详细信息
            int studentId;
            cout << "\n--- 查看学生详细信息 ---" << endl;
            cout << "请输入学生学号: ";
            cin >> studentId;
            clearInputBuffer();

            manager.showStudentDetails(studentId);
            break;
        }

        case 9: {  // 查看班级统计
            string className;
            cout << "\n--- 查看班级统计 ---" << endl;
            cout << "请输入班级名称: ";
            getline(cin, className);

            manager.showClassStatistics(className);
            break;
        }

        case 10:  // 查看总体统计
            manager.showAllStatistics();
            break;

        case 11: {  // 按学号排序
            char order;
            cout << "\n--- 按学号排序 ---" << endl;
            cout << "排序顺序 (A-升序/D-降序): ";
            cin >> order;
            clearInputBuffer();

            manager.sortByStudentId(toupper(order) == 'A');
            cout << "排序完成！" << endl;
            manager.showAllStudents();
            break;
        }

        case 12: {  // 按姓名排序
            char order;
            cout << "\n--- 按姓名排序 ---" << endl;
            cout << "排序顺序 (A-升序/D-降序): ";
            cin >> order;
            clearInputBuffer();

            manager.sortByStudentName(toupper(order) == 'A');
            cout << "排序完成！" << endl;
            manager.showAllStudents();
            break;
        }

        case 13: {  // 按平均成绩排序
            char order;
            cout << "\n--- 按平均成绩排序 ---" << endl;
            cout << "排序顺序 (A-升序/D-降序): ";
            cin >> order;
            clearInputBuffer();

            manager.sortByAverageScore(toupper(order) == 'A');
            cout << "排序完成！" << endl;
            manager.showAllStudents();
            break;
        }

        case 14: {  // 按成绩区间查询
            double minScore, maxScore;
            cout << "\n--- 按成绩区间查询 ---" << endl;
            cout << "请输入最低成绩: ";
            cin >> minScore;
            cout << "请输入最高成绩: ";
            cin >> maxScore;
            clearInputBuffer();

            if (minScore > maxScore) {
                swap(minScore, maxScore);
            }

            manager.searchByScoreRange(minScore, maxScore);
            break;
        }

        case 15:  // 查询不及格课程
            manager.searchFailedCourses();
            break;

        case 16: { // 保存到文件
            cout << "\n--- 保存到文件 ---" << endl;
            string filename = saveFileDialog();
            if (!filename.empty()) {
                manager.saveToFile(filename);
            }
            else {
                cout << "取消保存。\n";
            }
            break;
        }

        case 17: { // 从文件加载
            cout << "\n--- 从文件加载 ---" << endl;
            string filename = openFileDialog();
            if (!filename.empty()) {
                manager.loadFromFile(filename);
            }
            else {
                cout << "取消加载。\n";
            }
            break;
        }

        default:
            cout << "无效的选择，请重新输入！" << endl;
        }

    } while (choice != 0);

    return 0;
}