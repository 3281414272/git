#pragma once

#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

// 成绩类
class Score {
public:
    Score();  // 默认构造函数
    Score(const string& courseName, double score);  // 带参数构造函数

    // 输入输出重载
    friend ostream& operator<<(ostream& out, const Score& score);
    friend istream& operator>>(istream& in, Score& score);

    // 重载比较运算符
    bool operator==(const Score& other) const;
    bool operator!=(const Score& other) const;
    bool operator<(const Score& other) const;
    bool operator>(const Score& other) const;

    // 获取函数
    string getCourseName() const { return courseName; }
    double getScoreValue() const { return score; }

    // 设置函数
    void setCourseName(const string& name) { courseName = name; }
    void setScore(double s) { score = s; }

private:
    string courseName;  // 课程名称
    double score;       // 成绩
};
