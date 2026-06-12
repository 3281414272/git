// Time.cpp
#include "Time.h"
#include <cstdio>
#include <sstream>
#include <iomanip>

// ConsoleMessenger: 简单地把消息写到 stdout
void ConsoleMessenger::send(const std::string &msg) {
    std::puts(msg.c_str());
}

// BufferMessenger
BufferMessenger::BufferMessenger() : buffer_() {}
void BufferMessenger::send(const std::string &msg) {
    if (!buffer_.empty()) buffer_ += '\n';
    buffer_ += msg;
}
const std::string &BufferMessenger::getBuffer() const { return buffer_; }

// Time 实现
Time::Time() : h_(0), m_(0), s_(0) {}
Time::Time(int h, int m, int s) : h_(h), m_(m), s_(s) {
    if (h_ < 0) {
        h_ = 0;
    }
    if (h_ > 23) {
        h_ = 23;
    }

    if (m_ < 0) {
        m_ = 0;
    }
    if (m_ > 59) {
        m_ = 59;
    }

    if (s_ < 0) {
        s_ = 0;
    }
    if (s_ > 59) {
        s_ = 59;
    }
}

int Time::hour() const { return h_; }
int Time::minute() const { return m_; }
int Time::second() const { return s_; }

std::string Time::toString() const {
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(2) << h_ << ':'
        << std::setfill('0') << std::setw(2) << m_ << ':'
        << std::setfill('0') << std::setw(2) << s_;
    return oss.str();
}

std::int64_t Time::toSeconds() const {
    return static_cast<std::int64_t>(h_) * 3600 + m_ * 60 + s_;
}

bool Time::operator<(const Time &other) const {
    return toSeconds() < other.toSeconds();
}
bool Time::operator==(const Time &other) const {
    return h_ == other.h_ && m_ == other.m_ && s_ == other.s_;
}

void Time::notify(IMessage *messenger, const std::string &prefix) const {
    if (!messenger) return;
    messenger->send(prefix + toString());
}
