#pragma once
#define _USE_MATH_DEFINES
#include <iostream>
#include <cmath>
#include <iomanip> 
#include "Loch.h"
#include "Degrees.h"
using namespace std;



double radians(double);
double degrees(double);

// acronym snm: Sighting the New Moon
class snm {
    private:
    Degrees sun, moon;
    Degrees head, tail; 
    Degrees length1, length2, length3, length4;
    Degrees width1, width2;
    Degrees circle_moon;
    Degrees arc_vision;
    bool north = false;
    bool visible_moon = false;


    public:
    snm(int);
    Degrees Real_position_of_sun(int);
    Degrees Real_position_of_moon(int);
    Degrees moon_width();
    void length_2_width_2();
    void calculating_circle_moon();
    void length_3();
    void length_4();
    void print();

};
