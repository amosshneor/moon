#include "moonSighting.h"


double radians(double x){
    return (x*M_PI)/180.0;
}
double degrees(double x){
    return (x*180.0)/M_PI;
}
// auxiliary function
bool renge_check(int a ,int b ,double num){
    if(num >=a && num <b) return true;
    else return false;
}

snm::snm(int num){
    sun = Real_position_of_sun(num);
    moon = Real_position_of_moon(num);
    head = Degrees(0,0,0,0) - (Degrees(180,57,28,0) + Degrees(0,3,11,0)*num);
    tail = head + Degrees(180,0,0,0);

    length1 = moon - sun; 
    width1 = moon_width();
    if((moon - head) < Degrees(180,0,0,0)) { north = true; }

    length_2_width_2();
    calculating_circle_moon();
    length_3();
    length_4();

    double local_altitude_ratio = width1.get_convert_to_decimal()*(2.0/3);
    cout << local_altitude_ratio << endl;
    if(north)
        arc_vision = length4 + Degrees(local_altitude_ratio);
    else
        arc_vision = length4 - Degrees(local_altitude_ratio);

    if((arc_vision + length1) > Degrees(22))
        visible_moon = true;





}

Degrees snm::Real_position_of_sun(int num){
    // sun
    const Degrees average_course_of_sun_in_day(0,59,8,19,48);
    const Degrees aphelion(0,0,0,9);
    const Degrees mainTine_position_of_sun_in_average_course(7,3,32,0);
    const Degrees mainTine_aphelion(86,45,8,0);

    Degrees position_of_sun_in_average_course = mainTine_position_of_sun_in_average_course + average_course_of_sun_in_day*num;
    Degrees maslul = position_of_sun_in_average_course - (mainTine_aphelion + aphelion*num);
    // note! the number is rounded. for a more accurate result, remove the rounding function
    Degrees menet_maslul(degrees(atan(sin(radians(round(maslul.get_convert_to_decimal())))/(cos(radians(round(maslul.get_convert_to_decimal()))) + 28.877))));
    Degrees Real_position = position_of_sun_in_average_course - menet_maslul;

    // לבדוק היטיב אם בחיסור בשלילים של המעלות לא יוצר באגים
    return Real_position;

}

Degrees snm::Real_position_of_moon(int num){
    // for more information see function Real_position_of_sun()
    Degrees middle_sun = Degrees(7,3,32,0) + (Degrees(0,59,8,19,48)*num);

    const Degrees average_course_of_moon_in_day(13,10,35,0);
    const Degrees mainTine_position_of_moon_in_average_course(31,14,43,0);
    const Degrees rate_middle_maslul(13,3,54,0);
    const Degrees mainTine_middle_maslul(84,28,42,0);

    Degrees middle_moon = mainTine_position_of_moon_in_average_course + 
                          average_course_of_moon_in_day*num;

    if((middle_sun.get_degrees() >= 15 && middle_sun.get_degrees() <60) ||
       (middle_sun.get_degrees() >= 120 && middle_sun.get_degrees() <=165))
        middle_moon = middle_moon + Degrees(0,15,0,0);
    if(middle_sun.get_degrees() >= 60 && middle_sun.get_degrees() <120)
        middle_moon = middle_moon + Degrees(0,30,0,0);
    if((middle_sun.get_degrees() >= 195 && middle_sun.get_degrees() <240) ||
       (middle_sun.get_degrees() >= 300 && middle_sun.get_degrees() <345))
        middle_moon = middle_moon - Degrees(0,15,0,0);
    if(middle_sun.get_degrees() >= 240 && middle_sun.get_degrees() <345)
        middle_moon = middle_moon - Degrees(0,30,0,0);

    Degrees middle_maslul = mainTine_middle_maslul + rate_middle_maslul*num;

    Degrees double_distance = (middle_moon - middle_sun)*2;

    
    // 
    for(int i = 0; i < 10; i++){
        int arr[] = {5,11,18,24,31,38,45,51,59,63};
        if(double_distance.get_degrees() > arr[i] && double_distance.get_degrees() <= arr[i+1])
        {
            middle_maslul = middle_maslul + Degrees(i+1,0,0,0);
            break;
        }
    }

    Degrees menet_maslul(degrees(atan(sin(radians(round(middle_maslul.get_convert_to_decimal())))/(cos(radians(round( middle_maslul.get_convert_to_decimal()))) + 11.123768))));
    return middle_moon - menet_maslul;
}

Degrees snm::moon_width(){
    Degrees width_maslul = moon - head;
    return Degrees(degrees(abs(asin(sin(radians(round(width_maslul.get_convert_to_decimal())))*sin(radians(5))))));
}

void snm::length_2_width_2(){  
    /*
    // שימוש בנוסחה מתמטית מדויקת
    double height_change = degrees(asin(cos(radians(length1.get_convert_to_decimal()))/58));
    double x1 = degrees(asin(sin(radians(sun.get_convert_to_decimal()))*sin(radians(23.5))));
    double x2 = degrees(acos(cos(radians(sun.get_convert_to_decimal()))*cos(radians(x1))));
    double x3 = degrees((sin(radians(x1))*sin(radians(58))));    
    double x4 = degrees(acos(cos(radians(x3))*cos(radians(x1))));
    double x5 = x2 + x4;
    double x6 = 180 - degrees((acos(-cos(radians(23.5))*cos(radians(58)) + sin(radians(23.5))*sin(radians(58))*cos(radians(x5)))));
    double x7 = degrees(asin(sin(radians(length1.get_convert_to_decimal()))*sin(radians(x6))));
    double x8 = degrees(acos(cos(radians(length1.get_convert_to_decimal()))*cos(radians(x7))));
    double x9 = degrees(asin(sin(radians(x8))*sin(radians(length1.get_convert_to_decimal()))));
    double x10 = degrees(asin(sin(radians(height_change))*sin(radians(x9)))); // width change
    double x11 = degrees(acos(cos(radians(height_change))*cos(radians(x10)))); // length change

    if(north) width2 = width1 - Degrees(x10);
    else width2 = width1 + Degrees(x10);
    length2 = length1 - Degrees(x11);
    */

    int data_length2[12] = {56,56,53,46,39,34,32,34,39,46,53,56};
    int data_width2[12] = {8,12,21,33,42,47,48,47,42,33,21,12};
    length2 = length1 - Degrees(0,data_length2[moon.get_MEZEL()],0,0);
    if(north)
        width2 = width1 - Degrees(0,data_width2[moon.get_MEZEL()],0,0);
    else
        width2 = width1 + Degrees(0,data_width2[moon.get_MEZEL()],0,0);

}

void snm::calculating_circle_moon(){
    // שימוש בנוסחה מתמטית מדויקת
    // double ratio = width1.get_convert_to_decimal()/degrees(tan(acos(cos(radians(23.5))/cos(asin(sin(radians(23.5))*sin(radians(moon.get_convert_to_decimal())))))));

    double x = moon.get_convert_to_decimal();
    float ratio = 0.0;
    if(renge_check(0,20,x) || renge_check(180,200,x) || renge_check(160,180,x) || renge_check(340,360,x))
    ratio = 2/5.0;
    else if(renge_check(20,40,x) || renge_check(200,220,x) || renge_check(140,160,x) || renge_check(320,340,x))
    ratio = 1/3.0;
    else if(renge_check(40,50,x) || renge_check(220,230,x) || renge_check(130,140,x) || renge_check(310,320,x))
    ratio = 1/4.0;
    else if(renge_check(50,60,x) || renge_check(230,240,x) || renge_check(120,130,x) || renge_check(300,310,x))
    ratio = 1/5.0;
    else if(renge_check(60,70,x) || renge_check(240,250,x) || renge_check(110,120,x) || renge_check(290,300,x))
    ratio = 1/6.0;
    else if(renge_check(70,80,x) || renge_check(250,260,x) || renge_check(100,110,x) || renge_check(280,290,x))
    ratio = 1/12.0;
    else if(renge_check(80,85,x) || renge_check(260,265,x) || renge_check(95,100,x) || renge_check(275,280,x))
    ratio = 1/24.0;

    circle_moon = width2.get_convert_to_decimal()*ratio;
}

void snm::length_3(){
    if(renge_check(270, 360 ,moon.get_convert_to_decimal()) || renge_check(0 ,90 ,moon.get_convert_to_decimal())){
        if(north)
            length3 = length2 - circle_moon;
        else
            length3 = length2 + circle_moon;
    }
    else {
        if(north)
            length3 = length2 + circle_moon;
        else
            length3 = length2 - circle_moon;
    }
}

void snm::length_4(){
    float R[6] = {7.0/6, 6.0/5, 7.0/6, 1.0, 4.0/5, 2.0/3};
    length4 = length3.get_convert_to_decimal()*R[length3.get_MEZEL()%6];
}

void snm::print(){
    
    cout << "sun: ";
    sun.print();
    cout << "-----------" << endl;
    cout << "moon: ";
    moon.print();
    cout << "-----------" << endl;
    cout << "length1: ";
    length1.print();
    cout << "-----------" << endl;
    cout << "width1 ";
    if(north)
        cout << "north: ";
    else
        cout << "south: ";
    width1.print();
    cout << "-----------" << endl;
    cout << "length2: ";
    length2.print();
    cout << "-----------" << endl;
    cout << "width2: ";
    width2.print();
    cout << "-----------" << endl;
    cout << "length3: ";
    length3.print();
    cout << "-----------" << endl;
    cout << "length4: ";
    length4.print();
    cout << "-----------" << endl;
    cout << "arc_vision: ";
    arc_vision.print();
    if(visible_moon)
    cout << "the moon will be visible";
    else
    cout << "the moon will not be visible";
    cout << endl;
}