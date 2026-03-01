

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>

class Calendar {
private:
    bool isLeapYear(int year) {
        return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    }
    
    int getDaysInMonth(int year, int month) {
        static int days[] = {31, 28, 31, 30, 31, 30, 
                             31, 31, 30, 31, 30, 31};
        if(month == 2 && isLeapYear(year)) return 29;
        return days[month - 1];
    }
    
    int getFirstDayOfMonth(int year, int month) {
        // Zeller's Congruence
        if(month < 3) {
            month += 12;
            year--;
        }
        int q = 1;
        int k = year % 100;
        int j = year / 100;
        int h = (q + 13*(month+1)/5 + k + k/4 + j/4 + 5*j) % 7;
        return (h + 5) % 7; // Convert to 0=Sunday, 6=Saturday
    }
    
public:
    void printMonth(int year, int month) {
        std::vector<std::string> months = {
            "January", "February", "March", "April", "May", "June",
            "July", "August", "September", "October", "November", "December"
        };
        
        std::cout << "\n" << std::string(28, '=') << "\n";
        std::cout << std::setw(14) << months[month-1] << " " << year << "\n";
        std::cout << std::string(28, '=') << "\n";
        std::cout << "Sun Mon Tue Wed Thu Fri Sat\n";
        
        int firstDay = getFirstDayOfMonth(year, month);
        int daysInMonth = getDaysInMonth(year, month);
        
        // Print leading spaces
        for(int i = 0; i < firstDay; i++) {
            std::cout << "    ";
        }
        
        // Print days
        for(int day = 1; day <= daysInMonth; day++) {
            std::cout << std::setw(3) << day << " ";
            if((firstDay + day) % 7 == 0) {
                std::cout << "\n";
            }
        }
        std::cout << "\n";
    }
    
    void printYear(int year) {
        std::cout << "\n" << std::string(50, '=') << "\n";
        std::cout << std::setw(30) << "CALENDAR " << year << "\n";
        std::cout << std::string(50, '=') << "\n";
        
        for(int month = 1; month <= 12; month++) {
            printMonth(year, month);
        }
    }
    
    void findDayOfWeek(int year, int month, int day) {
        // Using Zeller's Congruence
        int m = month;
        int y = year;
        if(m < 3) {
            m += 12;
            y--;
        }
        int q = day;
        int k = y % 100;
        int j = y / 100;
        int h = (q + 13*(m+1)/5 + k + k/4 + j/4 + 5*j) % 7;
        
        std::vector<std::string> days = {
            "Saturday", "Sunday", "Monday", "Tuesday", 
            "Wednesday", "Thursday", "Friday"
        };
        
        std::cout << day << "/" << month << "/" << year 
                  << " is " << days[h] << "\n";
    }
};

int main() {
    Calendar cal;
    cal.printMonth(2024, 2); // February 2024
    cal.findDayOfWeek(2024, 12, 25); // Christmas 2024
    return 0;
}

// # Calendar Generator

// ## Overview
// A comprehensive calendar generation tool that creates monthly/yearly calendars and calculates day of week.

// ## Features
// - Generate calendar for any month/year
// - Print full year calendar
// - Find day of week for any date
// - Leap year handling
// - Zeller's Congruence algorithm
// - Formatted output

// ## Compilation
// ```bash
// g++ -std=c++11 calendar_gen.cpp -o calendar
// ./calendar