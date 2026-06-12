#ifndef _003_H_
#define _003_H_
#include <iostream>

class Time {
private:
	int h;
	int m;
	int s;
public:
	Time(int hour = 0, int minute = 0, int second = 0);
	void setTime(int h, int m, int s);
	void show() const;
	int getHour() const { return h; }
	int getMinute() const { return m; }
	int getSecond() const { return s; }
};

#endif // _003_H_

