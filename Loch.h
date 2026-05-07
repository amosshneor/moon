#pragma once
#include <iostream>
#include <fstream>
using namespace std;

// static int lesson = 207;
// static ofstream fil_loch("loch.txt");

// void PRINT();


class MoladTime {
private:
    long long day;
    int hour;
    int minute;
public:
    MoladTime();
    MoladTime(int dey, int hour, int minute);
    MoladTime Time_conversion(long long totalMinutes) const;
    MoladTime operator+(const MoladTime& other) const;
    MoladTime operator-(const MoladTime& other) const;
    MoladTime operator*(int multiplier) const;
    MoladTime operator%(int a) const;

    int get_day() { return day; };

    /*    
    bool operator==(const MoladTime& other) const;
    bool operator!=(const MoladTime& other) const;

    bool operator<(const MoladTime& other) const;
    bool operator>(const MoladTime& other) const;
    bool operator<=(const MoladTime& other) const;
    bool operator>=(const MoladTime& other) const;
    */

    void print() const;
    friend class Shne;
};

  // הלכות קידוש החודש פרק ו //

    // הלכה ג
    const MoladTime hodsh_levana(29 ,12 ,793);
    // הלכה ד
    const MoladTime shnet_levana12 = hodsh_levana*12; // 354:8:876
    const MoladTime shnet_levana13 = hodsh_levana*13; // 383:21:589
    const MoladTime shnet_hachama_shmuel(365, 6 ,0);
    //const MoladTime shnet_hachama_rev_ada(365, 5, 997, 48);
    // לבדוק עד כמה אמור להיות שימוש ב4 פרמטרים, באם לא נחוץ אין טעם לממש
    const MoladTime yitrat_hachama_al_levana = shnet_hachama_shmuel - shnet_levana12; // 10:21:204
    // הלכה ה
    const MoladTime sharit_hodsh_levana = hodsh_levana % 7; // 1:12:793
    const MoladTime sharit_shnet_levana12 = shnet_levana12 % 7; // 4:8:876
    const MoladTime sharit_shnet_levana13 = shnet_levana13 % 7; // 5:21:589
    // הלכה ח
    const MoladTime moled_1(2, 5, 204); 
    // הלכה י-יב
    const MoladTime yitrat_hachama_in_machzor = yitrat_hachama_al_levana*19 - hodsh_levana*7;
    const MoladTime sharit_machzor = (sharit_shnet_levana12*12 + sharit_shnet_levana13*7)%7; 

///////////

class hodsh {
public:

    class Day {
        private:
        int day_in_month;
        int day_in_week;

        public:
        Day() {};
        Day(int day_in_month, int day_in_week) : day_in_month(day_in_month), day_in_week(day_in_week) {};
        void print();
    };

private:
    string name_hodsh;
    bool Maleh; 
    int rosh_in_week;
    int last_in_week;
    Day days[30];
public:
    hodsh();
    hodsh(string, bool, int);
    int get_last() { return last_in_week; };
    void print();
};

///////////

class Shne {
private:
    int year;
    int machzor;
    int year_in_machzor;
    bool meuberet = false;
    MoladTime moled_month[13];
    int rosh_hodsh_tishri; // 2, 3, 5, 7 only.

    int sum_month_from_moled_1;
    MoladTime diff;

public:
    Shne(int year);
    void print_moled_month();
    void print_moled_month(int);
    void print();
    int get_rosh_hodsh_tishri() const { return rosh_hodsh_tishri; };
    bool get_meuberet() const { return meuberet; };
    int get_sum_month_from_moled_1() const { return sum_month_from_moled_1;};
    MoladTime get_diff(){return diff;};

};

///////////

class Loch_Shne {
private:
    Shne s1;
    bool chasra, ksadra, shalma;
    hodsh hodshim[13];
    
    const string shne_Pshuta[12] = {"tishri", "cheshvan", "kislev", "tevet", "shevat", "adar", "nisan", "iyar", "sivan", "tamuz", "av", "elul"};
    const string shne_Meuberet[13] = {"tishri", "cheshvan", "kislev", "tevet", "shevat", "adar_1", "adar_2", "nisan", "iyar", "sivan", "tamuz", "av", "elul"};
    
    int days_in_month_Meuberet[13] = {30, 29, 30, 29, 30, 30, 29, 30, 29, 30, 29, 30, 29}; // for meuberet year 
    int days_in_month_Pshuta[12] = {30, 29, 30, 29, 30, 29, 30, 29, 30, 29, 30, 29}; // for pshuta year

    int sum_month_from_moled_1;
public:
    Loch_Shne(int year);
    void print();
    int sum_days_from_rosh_hodsh_tishri(int);
    int get_sum_month_from_moled_1(){ return sum_month_from_moled_1;};
    int get_days_in_month(int);
     MoladTime get_diff(){return s1.get_diff();};
};

int sum_days_from_ikar(int,int,int);

