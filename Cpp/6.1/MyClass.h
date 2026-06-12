#ifndef MYCLASS_H
#define MYCLASS_H

class MyClass {
private:
    int num;
    static int count; 

public:
    MyClass(int n = 0);
    
    ~MyClass();
    
    void setNum(int n);
    int getNum() const;
    
    static int getCount();
    static void printInfo();
};

#endif 