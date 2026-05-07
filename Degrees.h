#pragma once
#include <iostream>
#include <cmath>
#include <iomanip>
#include "Loch.h"
using namespace std;


double roundDecimal(double);

class Degrees {
    private:
    int degrees = 0; // 360
    int part = 0; // 60
    int second = 0; // 60 
    int third = 0; // 60
    int fourth = 0; // 60

    double convert_to_decimal = 0;

    string mezel = "";
    int MEZEL;
    public:
    Degrees();
    Degrees(double);
    Degrees(int,int,int,int,int);
    Degrees(int,int,int,int);
    void Mezelot();
    Degrees operator+(const Degrees& other) const;
    Degrees operator-(const Degrees& other) const;
    Degrees operator*(int other) const;
    bool operator<(const Degrees& other) const;
    bool operator>(const Degrees& other) const;
    bool operator==(const Degrees& other) const;
    bool operator<=(const Degrees& other) const;
    bool operator>=(const Degrees& other) const;

    void Convert_To_Decimal();
    double get_convert_to_decimal() {return convert_to_decimal;};
    int get_degrees(){ return degrees;};
    int get_MEZEL(){return MEZEL;}
    void print() const;
};

