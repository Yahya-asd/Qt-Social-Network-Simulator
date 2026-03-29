#ifndef DATE_H
#define DATE_H

#include <string>
using namespace std;

class Date {
private:
    int day;
    int month;
    int year;

public:
    Date(int day = 1, int month = 1, int year = 2023);

    // Getters
    int getDay() const;
    int getMonth() const;
    int getYear() const;

    // Check if date is within last 24 hours of another date
    bool isWithinLast24Hours(const Date& otherDate) const;

    // Check if date is older than specified years
    bool isOlderThanYears(const Date& otherDate, int years) const;

    // Convert date to string
    string toString() const;
};

#endif // DATE_H
