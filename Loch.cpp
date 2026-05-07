#include "Loch.h"

/* 
void PRINT()
{
cout << "lesson: " << lesson;
if (lesson == 339)
    lesson = 1;
else
    lesson += 1;
}
*/

MoladTime::MoladTime() : day(0), hour(0), minute(0) {}
MoladTime::MoladTime(int day, int hour, int minute) {
    this->day = day;
    this->hour = hour;
    this->minute = minute;
}

MoladTime MoladTime::Time_conversion(long long totalMinutes)const{
    long long day = totalMinutes / (24*1080);
    int hour = (totalMinutes % (24*1080)) / 1080;
    int minute = (totalMinutes % (24*1080)) % 1080;
    return MoladTime(day, hour, minute);
}

MoladTime MoladTime::operator+(const MoladTime& other) const {
    long long totalMinutes = (day + other.day) * (24*1080) + (hour + other.hour) * 1080 + (minute + other.minute);
    return Time_conversion(totalMinutes);
}
MoladTime MoladTime::operator-(const MoladTime& other) const {
    long long totalMinutes = (day - other.day) * (24*1080) + (hour - other.hour) * 1080 + (minute - other.minute);
    return Time_conversion(totalMinutes);
}
MoladTime MoladTime::operator*(int multiplier) const{
    long long totalMinutes = (day * multiplier) * (24*1080) + (hour * multiplier) * 1080 + (minute * multiplier);
    return Time_conversion(totalMinutes);
    }
MoladTime MoladTime::operator%(int a) const {
    int totalMinutes = (day * (24*1080) + hour * 1080 + minute);
    MoladTime sharit = Time_conversion(totalMinutes);
    sharit.day = day % a;
    return sharit;
}


void MoladTime::print() const {
    cout << day << ":" << hour << ":" << minute << endl;
}


/////


hodsh ::hodsh() {
    name_hodsh = "default";
    Maleh = false;
    rosh_in_week = 1;
    last_in_week = 1;
    for (int i = 0; i < 30; i++) {
        days[i] = Day(i+1, 1);
    }
}

hodsh ::hodsh(string name_hodsh, bool Maleh, int last_in_week) {
    this->name_hodsh = name_hodsh;
    this->Maleh = Maleh;
    if (last_in_week == 7)
        this->rosh_in_week = 1;
    else
        this->rosh_in_week = last_in_week + 1; 

    int day_in_month = 29;
    if (Maleh)
        day_in_month = 30;

    int x = rosh_in_week;
    for (int i = 1; i <= day_in_month; i++) {
        days[i-1] = Day(i, x);
        if (x == 7)
            x = 1;
        else
            x++;
    }
    if(x == 1)
        this->last_in_week = 7;
    else
        this->last_in_week = x - 1;

}

void hodsh::Day::print() {
    cout << day_in_week <<": " << day_in_month << " ";
    // PRINT();
    cout << endl;
}

void hodsh::print() {
    cout << "Name: " << name_hodsh << endl;
    cout << "Maleh: " << (Maleh ? "Yes" : "No") << endl;
    cout << "Days: " << endl;
    int day_in_month = 29;
    if (Maleh)
        day_in_month = 30;
    
        for (int i = 0; i < day_in_month; i++) {
        days[i].print();
    }
}

//////////

Shne::Shne(int year) { // year > 0
    this->year = year;
    this->machzor = year / 19;
    if(year % 19 == 0) {
        this->year_in_machzor = 19;
        this->machzor = (year / 19) - 1;
    }
    else
        this->year_in_machzor = year % 19;

    
    int meuberot[] = {3, 6, 8, 11, 14, 17, 19};
    int sum_meuberot = 0;
    for(int i = 0; i < 7; i++) {
        if (year_in_machzor > meuberot[i]) {
            sum_meuberot++;
        }
        if (year_in_machzor == meuberot[i]) {
            this->meuberet = true;
            break;
        } else {
            this->meuberet = false;    
        }
    }

    int sum_month = 12;
    if(meuberet)
        sum_month = 13;
    
    for (int i = 0; i < sum_month; i++) {
        if (i == 0) {
        moled_month[i] = (moled_1 + sharit_machzor*machzor + 
                        sharit_shnet_levana13*sum_meuberot +
                        sharit_shnet_levana12*(year_in_machzor - sum_meuberot - 1))%7;
    }
    else {
        moled_month[i] = (moled_month[i-1] + sharit_hodsh_levana)%7;
    }
}

// סך חודשים מהמולד הראשון
sum_month_from_moled_1 = machzor*235 + sum_meuberot*13 + 
                         (year_in_machzor - sum_meuberot - 1)*12;

// קביעת ראש חודש תשרי
// דחייה א
if (moled_month[0].day == 1 || moled_month[0].day == 4 || moled_month[0].day == 6) {
    rosh_hodsh_tishri = moled_month[0].day + 1;
}
// דחייה ב
else if (moled_month[0].hour >= 18) {
    if (moled_month[0].day == 0)
        rosh_hodsh_tishri = 2;
    else if (moled_month[0].day == 2) 
        rosh_hodsh_tishri = 3;
    else if (moled_month[0].day == 3)
        rosh_hodsh_tishri = 5;
    else if (moled_month[0].day == 5)
        rosh_hodsh_tishri = 7;
}
// דחייה ג
else if (moled_month[0].day == 3 && moled_month[0].hour >= 9 && moled_month[0].minute >= 204 && !meuberet) {
    rosh_hodsh_tishri = 5;
}
// דחייה ד
else if (moled_month[0].day == 2 && moled_month[0].hour >= 15 && moled_month[0].minute >= 589 &&
       (year_in_machzor == (meuberot[0] +1) ||
        year_in_machzor == (meuberot[1] +1) ||
        year_in_machzor == (meuberot[2] +1) ||
        year_in_machzor == (meuberot[3] +1) ||  
        year_in_machzor == (meuberot[4] +1) ||  
        year_in_machzor == (meuberot[5] +1) ||  
        year_in_machzor == (meuberot[6] +1))) {
    rosh_hodsh_tishri = 3;
}
else {
    if (moled_month[0].day == 0)
        rosh_hodsh_tishri = 7;
    else
        rosh_hodsh_tishri = moled_month[0].day;
}

MoladTime rosh(rosh_hodsh_tishri,0,0);
if(rosh_hodsh_tishri != moled_month[0].day){
    diff = rosh - moled_month[0];
}
}

void Shne::print() {
    cout << "Year: " << year << endl;
    cout << "Machzor: " << machzor << endl;
    cout << "Year in Machzor: " << year_in_machzor << endl;
    cout << "Meuberet: " << (meuberet ? "Yes" : "No") << endl;
    cout << "rosh_hodsh_tishri: " << rosh_hodsh_tishri << endl;
    cout << sum_month_from_moled_1 << endl;
    moled_month[0].print();
    diff.print();

    }

void Shne::print_moled_month() {
    cout << "Moled Month: " << endl;
    int a = 12;
    if(meuberet) {
        a = 13;
    }
    for (int i = 0; i < a; i++) {
        cout << "Moled Month " << i+1 << ": " << endl;
        moled_month[i].print();
    }
}

void Shne::print_moled_month(int i) {
    if(i == 13 && meuberet) {
        cout << "Moled Month " << i << ": " << endl;
        moled_month[i-1].print();
    } else if(i == 13 && !meuberet) {
        cout << "This year is not a leap year." << endl;
    } else if(i < 1 || i > 13) {
        cout << "Invalid month number." << endl;
    } else {
    cout << "Moled Month " << i << ": " << endl;
    moled_month[i-1].print();
}

}

//////////////

Loch_Shne ::Loch_Shne(int year) : s1(year) {

    sum_month_from_moled_1 = s1.get_sum_month_from_moled_1();

    // קביעת השנה האם היא חסרה או כסדרה או שלמה
    chasra = false;
    ksadra = false;
    shalma = false;
    Shne s2(year + 1);

    int difference;

    if(s1.get_rosh_hodsh_tishri() == s2.get_rosh_hodsh_tishri())
    {
        difference = 6;
    }
    else if (s1.get_rosh_hodsh_tishri() < s2.get_rosh_hodsh_tishri())
    {
        difference = s2.get_rosh_hodsh_tishri() - 1 - s1.get_rosh_hodsh_tishri();
    }
    else if (s1.get_rosh_hodsh_tishri() > s2.get_rosh_hodsh_tishri())
    {
        difference = (7 - s1.get_rosh_hodsh_tishri()) + (s2.get_rosh_hodsh_tishri() - 1);
    }
    
    if(!s1.get_meuberet()){
        if (difference == 2)
            chasra = true;
        else if (difference == 3)
            ksadra = true;
        else if (difference == 4)
            shalma = true;
    }
    else {
        if (difference == 4)
            chasra = true;
        else if (difference == 5)
            ksadra = true;
        else if (difference == 6)
            shalma = true;
    }

    //////////
    

    if(chasra){
        days_in_month_Meuberet[2] = 29;
        days_in_month_Pshuta[2] = 29;
    }
    else if(shalma){
        days_in_month_Meuberet[1] = 30;
        days_in_month_Pshuta[1] = 30;
    }
    int rosh_hshana;
if (s1.get_rosh_hodsh_tishri() == 1){
    rosh_hshana = 7;
}
else {
    rosh_hshana = s1.get_rosh_hodsh_tishri() - 1;
}

    if(s1.get_meuberet()){
        hodshim[0] = hodsh(shne_Meuberet[0], days_in_month_Meuberet[0] == 30, rosh_hshana);
        for (int i = 1; i < 13; i++) { 
            hodshim[i] = hodsh(shne_Meuberet[i], days_in_month_Meuberet[i] == 30, hodshim[i-1].get_last());
        }
    }
    else {
        hodshim[0] = hodsh(shne_Pshuta[0], days_in_month_Pshuta[0] == 30, rosh_hshana);
        for (int i = 1; i < 12; i++) {
            hodshim[i] = hodsh(shne_Pshuta[i], days_in_month_Pshuta[i] == 30, hodshim[i-1].get_last());
        }
    }

}


int Loch_Shne::get_days_in_month(int a){
if (s1.get_meuberet())
    return days_in_month_Meuberet[a-1];
else
    return days_in_month_Pshuta[a-1];
}

int Loch_Shne::sum_days_from_rosh_hodsh_tishri(int a){
    int sum_days = 0;
    if(s1.get_meuberet()){
        for(int i = 1; i < a; i++){
            sum_days += days_in_month_Meuberet[i-1];
        }
    }
    else {
        for(int i = 1; i < a; i++){
            sum_days += days_in_month_Pshuta[i-1];
        }
    }
    return sum_days;
}

void Loch_Shne::print() {
    if(s1.get_meuberet()){
        s1.print();
        s1.print_moled_month();
        for(int i = 0; i <= 12; i++) {
            hodshim[i].print();
        }
    }
    else {
        s1.print();
        s1.print_moled_month();
        for(int i = 0; i <= 11; i++) {
            hodshim[i].print();
        }
    }

}


int sum_days_from_ikar(int year, int month, int day){
    //   החישוב הוא עד לאותו יום - לא כולל אותו היום

    const MoladTime mainTine(5,0,0); // 4938 ליל ג' ניסן
    const MoladTime mainTine_Molad(3,1,721);
    const MoladTime difference = mainTine - mainTine_Molad;
    Shne q(year);
    if((!q.get_meuberet() && month == 13) || month > 13 || month <=0)
    return -1;
    
    Loch_Shne a(year);
    if(a.get_days_in_month(month) == 29 && day == 30)
    return -1;
        
    Shne b(4938); // שנת העיקר
    

    int c =  a.get_sum_month_from_moled_1() - b.get_sum_month_from_moled_1() - 7;

    MoladTime d = hodsh_levana*c - difference + a.get_diff();
    int sum_all = d.get_day() + a.sum_days_from_rosh_hodsh_tishri(month) + day - 1;
    
    return sum_all;
}