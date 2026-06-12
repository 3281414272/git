#pragma once

#include "Score.h"
#include "LinkList.h"
#include <string>
#include <iostream>

class Student {
public:
    Student();  // 默认构造函数
    Student(int id, const string& name, const string& className);

    // 输入输出重载
    friend ostream& operator<<(ostream& out, const Student& student);
    friend istream& operator>>(istream& in, Student& student);

    // 重载比较运算符
    bool operator==(const Student& other) const;
    bool operator!=(const Student& other) const;
    bool operator<(const Student& other) const;
    bool operator>(const Student& other) const;

    // 成绩管理
    bool addScore(const Score& score);
    bool removeScore(const string& courseName);
    bool modifyScore(const string& courseName, double newScore);
    bool findScore(const string& courseName, Score& score) const;
    double calculateAverage() const;
    double getHighestScore() const;
    double getLowestScore() const;

    // 获取函数
    int getId() const { return id; }
    string getName() const { return name; }
    string getClassName() const { return className; }
    LinkList<Score>& getScores() { return scores; }
    const LinkList<Score>& getScores() const { return scores; }

    // 设置函数
    void setId(int newId) { id = newId; }
    void setName(const string& newName) { name = newName; }
    void setClassName(const string& newClassName) { className = newClassName; }

    // 显示成绩单
    void showScoreReport() const;

private:
    int id;                 // 学号
    string name;           // 姓名
    string className;      // 班级
    LinkList<Score> scores; // 成绩链表
};

