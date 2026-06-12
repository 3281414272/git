#include "Student.h"
#include <iomanip>
#include <limits>

using namespace std;

Student::Student() : id(0), name(""), className("") {}

Student::Student(int id, const string& name, const string& className)
    : id(id), name(name), className(className) {
}

ostream& operator<<(ostream& out, const Student& student) {
    out << "学号: " << setw(10) << left << student.id
        << " 姓名: " << setw(15) << left << student.name
        << " 班级: " << setw(10) << left << student.className
        << " 课程数: " << student.scores.NumNodes();
    return out;
}

istream& operator>>(istream& in, Student& student) {
    cout << "请输入学号: ";
    in >> student.id;
    in.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "请输入姓名: ";
    getline(in, student.name);

    cout << "请输入班级: ";
    getline(in, student.className);

    return in;
}

bool Student::operator==(const Student& other) const {
    return id == other.id;
}

bool Student::operator!=(const Student& other) const {
    return !(*this == other);
}

bool Student::operator<(const Student& other) const {
    return id < other.id;
}

bool Student::operator>(const Student& other) const {
    return id > other.id;
}

bool Student::addScore(const Score& score) {
    // 检查是否已有该课程成绩
    Score temp;
    if (findScore(score.getCourseName(), temp)) {
        return false;  // 课程已存在
    }

    scores.Append(score);
    return true;
}

bool Student::removeScore(const string& courseName) {
    // 查找要删除的成绩
    Node<Score>* p = scores.getNode(0);
    while (p != nullptr) {
        if (p->getData().getCourseName() == courseName) {
            // 找到节点，需要定位到该节点
            scores.GoTop();
            while (scores.CurNode() != nullptr) {
                if (scores.CurData().getCourseName() == courseName) {
                    scores.DeleteCurNode();
                    return true;
                }
                scores.Skip();
            }
        }
        p = p->getNext();
    }
    return false;
}

bool Student::modifyScore(const string& courseName, double newScore) {
    Node<Score>* p = scores.getNode(0);
    while (p != nullptr) {
        if (p->getData().getCourseName() == courseName) {
            // 找到节点
            scores.GoTop();
            while (scores.CurNode() != nullptr) {
                if (scores.CurData().getCourseName() == courseName) {
                    Score temp(courseName, newScore);
                    scores.ModifyData(temp);
                    return true;
                }
                scores.Skip();
            }
        }
        p = p->getNext();
    }
    return false;
}

bool Student::findScore(const string& courseName, Score& score) const {
    Node<Score>* p = scores.getNode(0);
    while (p != nullptr) {
        if (p->getData().getCourseName() == courseName) {
            score = p->getData();
            return true;
        }
        p = p->getNext();
    }
    return false;
}

double Student::calculateAverage() const {
    if (scores.NumNodes() == 0) {
        return 0.0;
    }

    double sum = 0.0;
    Node<Score>* p = scores.getNode(0);
    while (p != nullptr) {
        sum += p->getData().getScoreValue();
        p = p->getNext();
    }

    return sum / scores.NumNodes();
}

double Student::getHighestScore() const {
    if (scores.NumNodes() == 0) {
        return 0.0;
    }

    Node<Score>* p = scores.getNode(0);
    double highest = p->getData().getScoreValue();
    p = p->getNext();

    while (p != nullptr) {
        if (p->getData().getScoreValue() > highest) {
            highest = p->getData().getScoreValue();
        }
        p = p->getNext();
    }
    return highest;
}

double Student::getLowestScore() const {
    if (scores.NumNodes() == 0) {
        return 0.0;
    }

    Node<Score>* p = scores.getNode(0);
    double lowest = p->getData().getScoreValue();
    p = p->getNext();

    while (p != nullptr) {
        if (p->getData().getScoreValue() < lowest) {
            lowest = p->getData().getScoreValue();
        }
        p = p->getNext();
    }
    return lowest;
}

void Student::showScoreReport() const {
    cout << "\n==============================================" << endl;
    cout << "学号: " << id << "\t姓名: " << name << "\t班级: " << className << endl;
    cout << "==============================================" << endl;
    cout << setw(20) << left << "课程名称"
        << setw(10) << right << "成绩" << endl;
    cout << "----------------------------------------------" << endl;

    Node<Score>* p = scores.getNode(0);
    while (p != nullptr) {
        cout << p->getData() << endl;
        p = p->getNext();
    }

    cout << "----------------------------------------------" << endl;
    cout << "课程总数: " << scores.NumNodes() << endl;
    cout << "平均成绩: " << fixed << setprecision(2) << calculateAverage() << endl;
    cout << "最高成绩: " << getHighestScore() << endl;
    cout << "最低成绩: " << getLowestScore() << endl;
    cout << "==============================================\n" << endl;
}