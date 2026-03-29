#ifndef ACTIVITY_H
#define ACTIVITY_H

#include <string>
using namespace std;

class Activity {
private:
    int type;
    string value;

public:
    Activity(int type, const string& value);

    int getType() const;
    string getValue() const;
    string toString() const;
};

#endif // ACTIVITY_H
