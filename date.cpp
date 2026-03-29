#include "date.h"
#include <sstream>

Date::Date(int day, int month, int year)
    : day(day), month(month), year(year)
{
}

int Date::getDay() const
{
    return day;
}

int Date::getMonth() const
{
    return month;
}

int Date::getYear() const
{
    return year;
}

bool Date::isWithinLast24Hours(const Date& otherDate) const // check if it is within the same day
{
    return day == otherDate.day && month == otherDate.month && year == otherDate.year;
}

bool Date::isOlderThanYears(const Date& otherDate, int years) const // to compaare two dates
{
    // Check if this date is older than otherDate by at least 'years'
    if (year < otherDate.year - years) {
        return true;
    } else if (year == otherDate.year - years) {
        // If same year difference, check month and day
        if (month < otherDate.month) {
            return true;
        } else if (month == otherDate.month) {
            return day <= otherDate.day;
        }
    }
    return false;
}

string Date::toString() const
{
    stringstream ss;
    ss << day << "/" << month << "/" << year;
    return ss.str();
}
