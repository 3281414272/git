#include "ScoreManager.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <algorithm>

using namespace std;

ScoreManager::ScoreManager() {}

bool ScoreManager::addStudent(const Student& student) {
    if (findStudent(student.getId()) != nullptr) {
        return false;  // 学号已存在
    }

    students.Append(student);
    return true;
}

bool ScoreManager::removeStudent(int studentId) {
    Node<Student>* p = students.getNode(0);
    while (p != nullptr) {
        if (p->getData().getId() == studentId) {
            // 定位到该学生节点
            students.GoTop();
            while (students.CurNode() != nullptr) {
                if (students.CurData().getId() == studentId) {
                    students.DeleteCurNode();
                    return true;
                }
                students.Skip();
            }
        }
        p = p->getNext();
    }
    return false;
}

bool ScoreManager::modifyStudent(int studentId, const Student& newStudent) {
    Student* student = findStudent(studentId);
    if (student == nullptr) {
        return false;
    }

    // 检查新学号是否与现有学号冲突（除了自己）
    if (studentId != newStudent.getId()) {
        if (findStudent(newStudent.getId()) != nullptr) {
            return false;  // 学号冲突
        }
    }

    *student = newStudent;
    return true;
}

Student* ScoreManager::findStudent(int studentId) {
    Node<Student>* p = students.getNode(0);
    while (p != nullptr) {
        if (p->getData().getId() == studentId) {
            return &(p->getData());
        }
        p = p->getNext();
    }
    return nullptr;
}

Student* ScoreManager::findStudentByName(const string& name) {
    Node<Student>* p = students.getNode(0);
    while (p != nullptr) {
        if (p->getData().getName() == name) {
            return &(p->getData());
        }
        p = p->getNext();
    }
    return nullptr;
}

bool ScoreManager::addScoreToStudent(int studentId, const Score& score) {
    Student* student = findStudent(studentId);
    if (student == nullptr) {
        return false;
    }
    return student->addScore(score);
}

bool ScoreManager::removeScoreFromStudent(int studentId, const string& courseName) {
    Student* student = findStudent(studentId);
    if (student == nullptr) {
        return false;
    }
    return student->removeScore(courseName);
}

bool ScoreManager::modifyStudentScore(int studentId, const string& courseName, double newScore) {
    Student* student = findStudent(studentId);
    if (student == nullptr) {
        return false;
    }
    return student->modifyScore(courseName, newScore);
}

void ScoreManager::showAllStudents() const {
    if (students.NumNodes() == 0) {
        cout << "没有学生记录！" << endl;
        return;
    }

    cout << "\n================ 所有学生信息 ================" << endl;
    cout << "学生总数: " << students.NumNodes() << endl;
    cout << "----------------------------------------------" << endl;

    int count = 1;
    Node<Student>* p = students.getNode(0);
    while (p != nullptr) {
        cout << count++ << ". " << p->getData() << endl;
        p = p->getNext();
    }

    cout << "==============================================\n" << endl;
}

void ScoreManager::showStudentDetails(int studentId) const {
    Node<Student>* p = students.getNode(0);
    while (p != nullptr) {
        if (p->getData().getId() == studentId) {
            p->getData().showScoreReport();
            return;
        }
        p = p->getNext();
    }
    cout << "未找到学号为 " << studentId << " 的学生！" << endl;
}

void ScoreManager::showClassStatistics(const string& className) const {
    cout << "\n================ 班级统计信息 ================" << endl;
    cout << "班级: " << className << endl;
    cout << "----------------------------------------------" << endl;

    int classCount = 0;
    double totalAverage = 0.0;
    Node<Student>* p = students.getNode(0);
    bool found = false;

    while (p != nullptr) {
        if (p->getData().getClassName() == className) {
            found = true;
            classCount++;
            totalAverage += p->getData().calculateAverage();
            cout << p->getData() << endl;
        }
        p = p->getNext();
    }

    if (found) {
        cout << "----------------------------------------------" << endl;
        cout << "班级人数: " << classCount << endl;
        cout << "班级平均分: " << fixed << setprecision(2)
            << totalAverage / classCount << endl;
    }
    else {
        cout << "班级 " << className << " 没有学生！" << endl;
    }

    cout << "==============================================\n" << endl;
}

void ScoreManager::showAllStatistics() const {
    cout << "\n================ 总体统计信息 ================" << endl;
    cout << "学生总数: " << students.NumNodes() << endl;

    if (students.NumNodes() == 0) {
        cout << "没有学生记录！" << endl;
        cout << "==============================================\n" << endl;
        return;
    }

    // 统计班级
    LinkList<string> classes;
    Node<Student>* p = students.getNode(0);
    while (p != nullptr) {
        if (!classes.contains(p->getData().getClassName())) {
            classes.Append(p->getData().getClassName());
        }
        p = p->getNext();
    }

    // 显示每个班级统计
    Node<string>* classNode = classes.getNode(0);
    while (classNode != nullptr) {
        cout << "\n班级: " << classNode->getData() << endl;
        int count = 0;
        double total = 0.0;

        Node<Student>* studentNode = students.getNode(0);
        while (studentNode != nullptr) {
            if (studentNode->getData().getClassName() == classNode->getData()) {
                count++;
                total += studentNode->getData().calculateAverage();
            }
            studentNode = studentNode->getNext();
        }

        if (count > 0) {
            cout << "  人数: " << count << endl;
            cout << "  平均分: " << fixed << setprecision(2)
                << total / count << endl;
        }
        classNode = classNode->getNext();
    }

    cout << "\n总平均分: " << fixed << setprecision(2)
        << calculateOverallAverage() << endl;
    cout << "==============================================\n" << endl;
}

void ScoreManager::sortByStudentId(bool ascending) {
    if (ascending) {
        // 按学号升序排序
        students.Sort([](const Student& a, const Student& b) {
            return a.getId() < b.getId();
            });
    }
    else {
        // 按学号降序排序
        students.Sort([](const Student& a, const Student& b) {
            return a.getId() > b.getId();
            });
    }
}

void ScoreManager::sortByStudentName(bool ascending) {
    if (ascending) {
        // 按姓名升序排序
        students.Sort([](const Student& a, const Student& b) {
            return a.getName() < b.getName();
            });
    }
    else {
        // 按姓名降序排序
        students.Sort([](const Student& a, const Student& b) {
            return a.getName() > b.getName();
            });
    }
}

void ScoreManager::sortByAverageScore(bool ascending) {
    if (ascending) {
        // 按平均成绩升序排序
        students.Sort([](const Student& a, const Student& b) {
            return a.calculateAverage() < b.calculateAverage();
            });
    }
    else {
        // 按平均成绩降序排序
        students.Sort([](const Student& a, const Student& b) {
            return a.calculateAverage() > b.calculateAverage();
            });
    }
}

bool ScoreManager::saveToFile(const string& filename) const {
    ofstream outfile(filename);
    if (!outfile) {
        cout << "无法打开文件 " << filename << " 进行保存！" << endl;
        return false;
    }

    int n = students.NumNodes();
    outfile << n << endl;  // 先写学生总数

    Node<Student>* p = students.getNode(0);
    while (p != nullptr) {
        const Student& s = p->getData();
        // 保存简洁数据：id name className
        outfile << s.getId() << "\n";
        outfile << s.getName() << "\n";
        outfile << s.getClassName() << "\n";

        // 保存成绩数量
        int scoreCount = s.getScores().NumNodes();
        outfile << scoreCount << "\n";

        // 保存每门课程成绩（假设 Score 有 courseName 和 value）
        Node<Score>* q = s.getScores().getNode(0);
        while (q != nullptr) {
            const Score& sc = q->getData();
            outfile << sc.getCourseName() << "\n";
            outfile << sc.getScoreValue() << "\n";
            q = q->getNext();
        }

        p = p->getNext();
    }

    outfile.close();
    cout << "数据已保存到 " << filename << endl;
    return true;
}

bool ScoreManager::loadFromFile(const string& filename) {
    ifstream infile(filename);
    if (!infile) {
        cout << "无法打开文件 " << filename << " 进行加载！" << endl;
        return false;
    }

    // 清空现有数据
    while (students.NumNodes() > 0) {
        students.GoTop();
        students.DeleteCurNode();
    }

    int n;
    infile >> n;
    infile.ignore(); // 忽略换行

    for (int i = 0; i < n; i++) {
        string line;
        int id;
        string name, className;

        getline(infile, line); id = stoi(line);
        getline(infile, name);
        getline(infile, className);

        Student student(id, name, className);

        // 读取成绩数量
        int scoreCount;
        getline(infile, line); scoreCount = stoi(line);

        for (int j = 0; j < scoreCount; j++) {
            string courseName;
            double scoreValue;
            getline(infile, courseName);
            getline(infile, line); scoreValue = stod(line);

            student.addScore(Score(courseName, scoreValue));
        }

        students.Append(student);
    }

    infile.close();
    cout << "已从 " << filename << " 加载数据" << endl;
    return true;
}

void ScoreManager::searchByScoreRange(double minScore, double maxScore) const {
    cout << "\n================ 成绩区间查询 ================" << endl;
    cout << "查询区间: " << minScore << " - " << maxScore << endl;
    cout << "----------------------------------------------" << endl;

    bool found = false;
    Node<Student>* p = students.getNode(0);

    while (p != nullptr) {
        bool hasMatch = false;
        cout << p->getData().getName() << " (" << p->getData().getId() << "): ";

        Node<Score>* q = p->getData().getScores().getNode(0);
        while (q != nullptr) {
            double score = q->getData().getScoreValue();
            if (score >= minScore && score <= maxScore) {
                cout << q->getData().getCourseName() << "(" << score << ") ";
                hasMatch = found = true;
            }
            q = q->getNext();
        }

        if (!hasMatch) {
            cout << "无符合条件课程";
        }
        cout << endl;
        p = p->getNext();
    }

    if (!found) {
        cout << "没有找到在指定区间内的成绩！" << endl;
    }
    cout << "==============================================\n" << endl;
}

void ScoreManager::searchFailedCourses() const {
    cout << "\n================ 不及格课程查询 ================" << endl;
    const double PASS_SCORE = 60.0;

    bool found = false;
    Node<Student>* p = students.getNode(0);

    while (p != nullptr) {
        bool hasFailed = false;
        Node<Score>* q = p->getData().getScores().getNode(0);

        while (q != nullptr) {
            if (q->getData().getScoreValue() < PASS_SCORE) {
                if (!hasFailed) {
                    cout << p->getData().getName() << " (" << p->getData().getId() << "): ";
                    hasFailed = found = true;
                }
                cout << q->getData().getCourseName() << "(" << q->getData().getScoreValue() << ") ";
            }
            q = q->getNext();
        }

        if (hasFailed) {
            cout << endl;
        }
        p = p->getNext();
    }

    if (!found) {
        cout << "没有不及格课程！" << endl;
    }
    cout << "==============================================\n" << endl;
}

double ScoreManager::calculateClassAverage(const string& className) const {
    int count = 0;
    double total = 0.0;

    Node<Student>* p = students.getNode(0);
    while (p != nullptr) {
        if (p->getData().getClassName() == className) {
            count++;
            total += p->getData().calculateAverage();
        }
        p = p->getNext();
    }

    return (count > 0) ? (total / count) : 0.0;
}

double ScoreManager::calculateOverallAverage() const {
    if (students.NumNodes() == 0) {
        return 0.0;
    }

    double total = 0.0;
    Node<Student>* p = students.getNode(0);
    while (p != nullptr) {
        total += p->getData().calculateAverage();
        p = p->getNext();
    }

    return total / students.NumNodes();
}

int ScoreManager::getFailedCount(const string& courseName, double passingScore) const {
    int count = 0;

    Node<Student>* p = students.getNode(0);
    while (p != nullptr) {
        Score score;
        if (p->getData().findScore(courseName, score)) {
            if (score.getScoreValue() < passingScore) {
                count++;
            }
        }
        p = p->getNext();
    }

    return count;
}