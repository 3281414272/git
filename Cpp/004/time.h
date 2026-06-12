// Time.h
// 三文件结构示例：时间类 + IMessage 接口 + 两个消息实现
#ifndef TIME_H
#define TIME_H

#include <string>
#include <cstdint>

// IMessage: 抽象消息发送接口
class IMessage {
public:
    virtual ~IMessage() {}
    virtual void send(const std::string &msg) = 0;
};

// ConsoleMessenger: 将消息输出到 stdout
class ConsoleMessenger : public IMessage {
public:
    void send(const std::string &msg) override;
};

// BufferMessenger: 将消息存入内部缓冲，用于测试/断言
class BufferMessenger : public IMessage {
public:
    BufferMessenger();
    void send(const std::string &msg) override;
    const std::string &getBuffer() const;
private:
    std::string buffer_;
};

// Time: 小型时间类
class Time {
public:
    Time();
    Time(int h, int m, int s);

    int hour() const;
    int minute() const;
    int second() const;

    std::string toString() const; // HH:MM:SS
    std::int64_t toSeconds() const; // 自午夜起的秒数

    bool operator<(const Time &other) const;
    bool operator==(const Time &other) const;

    // 使用 IMessage 发送自身表示
    void notify(IMessage *messenger, const std::string &prefix = "Time: ") const;

private:
    int h_, m_, s_;
};

#endif // TIME_H
