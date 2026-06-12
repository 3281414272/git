#ifndef QUADRATICEQUATION_H
#define QUADRATICEQUATION_H

class QuadraticEquation {
private:
    double a; 
    double b;
    double c; 

public:

    QuadraticEquation(double a, double b, double c);

    double getDiscriminant() const;

    double getRoot1() const;
    double getRoot2() const;


};
#endif