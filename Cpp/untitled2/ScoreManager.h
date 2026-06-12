#pragma once

#include "Student.h"
#include "LinkList.h"
#include <string>

class ScoreManager {
public:
    ScoreManager();

    // 学生管理
    bool addStudent(const Student& student);
    bool removeStudent(int studentId);
    bool modifyStudent(int studentId, const Student& newStudent);
    Student* findStudent(int studentId);
    Student* findStudentByName(const string& name);

    // 成绩管理
    bool addScoreToStudent(int studentId, const Score& score);
    bool removeScoreFromStudent(int studentId, const string& courseName);
    bool modifyStudentScore(int studentId, const string& courseName, double newScore);

    // 显示功能
    void showAllStudents() const;
    void showStudentDetails(int studentId) const;
    void showClassStatistics(const string& className) const;
    void showAllStatistics() const;

    // 排序功能
    void sortByStudentId(bool ascending = true);
    void sortByStudentName(bool ascending = true);
    void sortByAverageScore(bool ascending = true);

    // 文件操作
    bool saveToFile(const string& filename) const;
    bool loadFromFile(const string& filename);

    // 查询功能
    void searchByScoreRange(double minScore, double maxScore) const;
    void searchFailedCourses() const;

    // 工具函数
    int getStudentCount() const { return students.NumNodes(); }
    bool isEmpty() const { return students.NumNodes() == 0; }

private:
    LinkList<Student> students;  // 学生链表

    // 辅助函数
    double calculateClassAverage(const string& className) const;
    double calculateOverallAverage() const;
    int getFailedCount(const string& courseName, double passingScore = 60.0) const;
};

