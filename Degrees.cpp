#include "Degrees.h"

Degrees::Degrees(){ }
Degrees::Degrees(int a, int b, int c, int d, int e){
  this->fourth = e%60;
  int flag = e/60;
  this->third = (flag + d)%60;
  flag = (d + flag)/60;
  this->second = (c + flag)%60;
  flag = (c + flag)/60;
  this->part = (b + flag)%60;
  flag = (b + flag)/60;
  this->degrees = (a + flag)%360;

  Convert_To_Decimal();
  Mezelot();
  }

Degrees::Degrees(int a, int b, int c, int d){
  Degrees x(a,b,c,d,0);
  this->degrees = x.degrees;
  this->part = x.part;
  this->second = x.second;
  this->third = x.third;
  this->fourth = x.fourth;

  this->mezel = x.mezel;
  Convert_To_Decimal();  
}

double roundDecimal(double x1){
  double x2 = x1 - floor(x1);
  if((1-x2) < 0.000000001) return floor(x1) + 1;
  else return floor(x1) + x2;
}

Degrees::Degrees(double a){
  this->convert_to_decimal = a;

  this->degrees = (int(floor(a)))%360;
  double flag = (a - int(floor(a)))*60;
  this->part = int(flag);
  flag = roundDecimal((flag - part)*60);
  this->second = int(flag);
  flag = roundDecimal((flag - second)*60);
  this->third = int(flag);
  flag = roundDecimal((flag - third)*60);
  this->fourth = int(flag);

  Mezelot();
}


void Degrees::Mezelot() {
  string mezelot[] = {"tala", "shor", "taomim", "sarten", "ariya", "betula", "mozaniyim", "akarve", "keshet", "gedi", "dali", "dagim"};
  MEZEL = (this->degrees/30)%12;
  this-> mezel = mezelot[(this->degrees/30)%12];
 }
 
Degrees Degrees::operator+(const Degrees& other) const {
  int fourth =(this->fourth + other.fourth)%60;
  int flag = (this->fourth + other.fourth)/60;
  int third = (this->third + other.third + flag)%60;
  flag = (this->third + other.third + flag)/60;
  int second = (this->second + other.second + flag)%60;
  flag = (this->second + other.second + flag)/60;
  int part = (this->part + other.part + flag)%60;
  flag = (this->part + other.part + flag)/60;
  int degrees = (this->degrees + other.degrees + flag)%360;
  return Degrees(degrees,part,second,third,fourth);
  }
  
Degrees Degrees::operator-(const Degrees& other) const {
  int fourth = (this->fourth - other.fourth + 60)%60;
  int flag = (this->fourth - other.fourth < 0)?1:0;
  int third = (this->third - other.third - flag + 60)%60;
  flag = (this->third - other.third - flag < 0)?1:0;
  int second = (this->second - other.second - flag + 60)%60;
  flag = (this->second - other.second - flag < 0)?1:0;
  int part = (this->part - other.part - flag + 60)%60;
  flag = (this->part - other.part - flag < 0)?1:0;
  int degrees = (this->degrees - other.degrees - flag + 360)%360;
  return Degrees(degrees,part,second,third,fourth);
  }

Degrees Degrees::operator*(int other) const {
  int fourth = this->fourth * other;
  int third = this->third * other;
  int second = this->second * other;
  int part = this->part * other;
  int degrees = this->degrees * other;
  return Degrees(degrees,part,second,third,fourth);
}

bool Degrees::operator<(const Degrees& other) const {
  if(this->degrees != other.degrees)
    return this->degrees < other.degrees;
  else if (this->part != other.part)
    return this->part < other.part;
  else if (this->second != other.second)
    return this->second < other.second;
  else if (this->third != other.third)
    return this->third < other.third;
  else if (this->fourth != other.fourth)
    return this->fourth < other.fourth;
  else
    return false;
}
bool Degrees::operator>(const Degrees& other) const{
  if(*this == other)
  return false;
  else
  return !(*this < other);

}
bool Degrees::operator==(const Degrees& other) const{
    return this->degrees == other.degrees &&
            this->part == other.part &&
            this->second == other.second &&
            this->third == other.third &&
            this->fourth == other.fourth;
}
bool Degrees::operator<=(const Degrees& other) const{
  return (*this < other) || (*this == other);
}
bool Degrees::operator>=(const Degrees& other) const{
  return (*this > other) || (*this == other);
}

void Degrees::Convert_To_Decimal(){ 
  convert_to_decimal= this->degrees/pow(60,0) +
                      this->part/pow(60,1) + 
                      this->second/pow(60,2) +
                      this->third/pow(60,3) +
                      this->fourth/pow(60,4);
}

void Degrees::print() const{
  if(third != 0)
    cout << this->degrees << "° " << this->part << "' " << this->second << "'' " << this->third << "'''" << fourth<< " | ";
  else
    cout << this->degrees << "° " << this->part << "' " << this->second << "\" | ";

  cout << fixed << setprecision(10) << this->convert_to_decimal << "° " << " | ";

  cout << "mezel: " << this->mezel << endl;
  }
