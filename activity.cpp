#include "activity.h"

Activity::Activity(int type, const string& value)
    : type(type), value(value)
{
}

int Activity::getType() const
{
    return type;
}

string Activity::getValue() const
{
    return value;
}

string Activity::toString() const
{
    string result;

    switch (type) {
    case 1: // Feeling
        result = "feeling " + value;
        break;
    case 2: // Thinking
        result = "thinking about " + value;
        break;
    case 3: // Making
        result = "making " + value;
        break;
    case 4: // Celebrating
        result = "celebrating " + value;
        break;
    default:
        result = "doing " + value;
        break;
    }

    return result;
}
