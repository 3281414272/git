#include "Score.h"

Score::Score() : courseName(""), score(0.0) {}

Score::Score(const string& courseName, double score)
    : courseName(courseName), score(score) {
}

ostream& operator<<(ostream& out, const Score& score) {
    out << setw(20) << left << score.courseName
        << setw(10) << right << fixed << setprecision(2) << score.score;
    return out;
}

istream& operator>>(istream& in, Score& score) {
    cout << "ÇëÊäÈë¿Î³ÌÃû³Æ: ";
    in >> ws;  // Çå³ý¿Õ°××Ö·û
    getline(in, score.courseName);

    cout << "ÇëÊäÈë³É¼¨: ";
    in >> score.score;

    return in;
}

bool Score::operator==(const Score& other) const {
    return courseName == other.courseName && score == other.score;
}

bool Score::operator!=(const Score& other) const {
    return !(*this == other);
}

bool Score::operator<(const Score& other) const {
    if (courseName != other.courseName)
        return courseName < other.courseName;
    return score < other.score;
}

bool Score::operator>(const Score& other) const {
    if (courseName != other.courseName)
        return courseName > other.courseName;
    return score > other.score;
}