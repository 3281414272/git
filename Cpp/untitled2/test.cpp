#include <iostream>
#include <string>
#include <limits>
#include "ScoreManager.h"
#include "LinkList.h"
#include "Student.h"
#include "Score.h"

using namespace std;

// 辅助函数：打印测试标题
void printTestHeader(const string& testName) {
    cout << "\n========================================" << endl;
    cout << "TEST: " << testName << endl;
    cout << "========================================" << endl;
}

// ---------------------------------------------------------
// 1. LinkList 底层容器可靠性测试
// 对应报告 3.2.2 节：测试链表的异常抛出机制 (throw -1)
// ---------------------------------------------------------
void testLinkListReliability() {
    printTestHeader("LinkList类 可靠性测试 (异常捕获)");

    LinkList<int> list;
    cout << "[状态] 创建空链表" << endl;

    // 测试1: 空链表删除异常
    try {
        cout << "[操作] 尝试 DeleteCurNode()... ";
        list.DeleteCurNode();
        cout << "\n[失败] 未捕获预期异常！" << endl;
    }
    catch (int e) {
        if (e == -1) cout << "[成功] 捕获异常: 无法删除空节点 (Error Code: " << e << ")" << endl;
        else cout << "\n[失败] 捕获了错误的异常代码: " << e << endl;
    }

    // 测试2: 越界定位异常
    try {
        list.Append(10);
        list.GoTop();
        cout << "[操作] 链表长度为1，尝试 Skip(5)... ";
        list.Skip(5); // 应该越界
        cout << "\n[失败] 未捕获预期异常！" << endl;
    }
    catch (int e) {
        if (e == -1) cout << "[成功] 捕获异常: 游标定位越界 (Error Code: " << e << ")" << endl;
    }

    // 测试3: 空节点数据访问
    LinkList<int> emptyList;
    try {
        cout << "[操作] 尝试访问空链表的 CurData()... ";
        int val = emptyList.CurData();
        cout << "\n[失败] 未捕获预期异常，返回值为: " << val << endl;
    }
    catch (int e) {
        cout << "[成功] 捕获异常: 无法读取空节点数据 (Error Code: " << e << ")" << endl;
    }
}

// ---------------------------------------------------------
// 2. Student类 逻辑可靠性测试
// 测试单个学生对象的成绩管理逻辑（如重复课程）
// ---------------------------------------------------------
void testStudentReliability() {
    printTestHeader("Student类 逻辑可靠性测试");

    Student stu(101, "测试生", "软件1班");
    Score s1("C++程序设计", 90.0);
    Score s2("C++程序设计", 85.0); // 同名课程

    // 测试1: 重复添加同一门课程
    cout << "[操作] 添加课程 'C++程序设计' (90.0)... ";
    if (stu.addScore(s1)) cout << "[成功] 添加成功" << endl;
    else cout << "[失败] 添加失败" << endl;

    cout << "[操作] 再次添加课程 'C++程序设计' (85.0)... ";
    if (!stu.addScore(s2)) {
        cout << "[成功] 系统正确拦截了重复课程" << endl;
    }
    else {
        cout << "[失败] 系统允许了重复课程添加，逻辑错误！" << endl;
    }

    // 测试2: 删除不存在的课程
    cout << "[操作] 删除不存在的课程 'Java'... ";
    if (!stu.removeScore("Java")) {
        cout << "[成功] 系统正确返回失败状态" << endl;
    }
    else {
        cout << "[失败] 系统报告删除了不存在的课程" << endl;
    }
}

// ---------------------------------------------------------
// 3. ScoreManager 系统级可靠性测试
// 对应报告 3.2 节：测试业务逻辑的一致性（学号冲突、级联操作等）
// ---------------------------------------------------------
void testManagerReliability() {
    printTestHeader("ScoreManager 系统级可靠性测试");

    ScoreManager manager;
    Student s1(202501, "张三", "CS01");
    Student s2(202501, "李四", "CS02"); // 学号冲突

    // 测试1: 学号唯一性约束
    cout << "[操作] 添加学生 张三 (202501)... ";
    manager.addStudent(s1);
    cout << "完成" << endl;

    cout << "[操作] 添加学生 李四 (202501 - 学号冲突)... ";
    if (!manager.addStudent(s2)) {
        cout << "[成功] 添加失败，学号唯一性校验通过" << endl;
    }
    else {
        cout << "[失败] 系统允许了重复学号！" << endl;
    }

    // 测试2: 成绩操作的健壮性（针对不存在的学生）
    cout << "[操作] 给不存在的学号 (99999) 添加成绩... ";
    Score sc("数据结构", 88);
    if (!manager.addScoreToStudent(99999, sc)) {
        cout << "[成功] 操作被拒绝，未发生崩溃" << endl;
    }
    else {
        cout << "[失败] 操作显示成功，逻辑错误" << endl;
    }

    // 测试3: 修改学生信息时的学号冲突检测
    Student s3(202502, "王五", "CS01");
    manager.addStudent(s3); // 现在有 202501 和 202502
    cout << "[操作] 尝试将 王五(202502) 的学号改为 202501 (已存在)... ";
    Student s3_new(202501, "王五", "CS01");
    if (!manager.modifyStudent(202502, s3_new)) {
        cout << "[成功] 修改失败，冲突检测通过" << endl;
    }
    else {
        cout << "[失败] 系统允许修改为已存在的学号！" << endl;
    }
}

// ---------------------------------------------------------
// 主函数：运行所有测试
// ---------------------------------------------------------
int main() {
    cout << "开始执行学生成绩管理系统可靠性测试..." << endl;

    testLinkListReliability();
    testStudentReliability();
    testManagerReliability();

    cout << "\n========================================" << endl;
    cout << "所有测试执行完毕。" << endl;
    return 0;
}