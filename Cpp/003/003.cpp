#include "003.h"
Time::Time(int hour, int minute, int second) 
{
	h=hour;
	m=minute; 
	s=second;
}
void Time::setTime(int hour, int minute, int second) 
{
	h=hour;
	m=minute; 
	s=second;
}
void Time::show() const {
	std::cout << (h < 10 ? "0" : "") << h << ":"
		<< (m < 10 ? "0" : "") << m << ":"
		<< (s < 10 ? "0" : "") << s << std::endl;
}
int Time::getHour() const { return h; }
int Time::getMinute() const { return m; }
int Time::getSecond() const { return s; }