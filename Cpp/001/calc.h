#ifndef CALC_H
#define CALC_H
#include <cstring>

class Calc
{
public:
    Calc(){}
    template<typename T>
    void swap(T* x, T* y) {
        T temp = *x;
        *x = *y;
        *y = temp;
    }
void swapstr(char* str1, char* str2) {
        char temp[80];
        strcpy(temp, str1);
        strcpy(str1, str2);
        strcpy(str2, temp);
    }
};
#endif // CALC_H