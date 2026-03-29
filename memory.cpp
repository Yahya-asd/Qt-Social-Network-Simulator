#include "memory.h"
#include <sstream>

Memory::Memory(const string& id, const string& text, const Date& date, User* author, Post* original)
    : Post(id, text, date, author), originalPost(original)
{
}

Memory::~Memory() {
    // No need to delete originalPost as it's managed elsewhere
}

string Memory::displayPost() const {
    stringstream ss;

    ss << "-----------------------------------------------------------" << endl;
    ss << "Memory ID: " << getUniqueID() << endl;
    ss << "\"" << getDescription() << "\"" << endl;

    if (getActivity() != nullptr) {
        ss << "Activity: " << getActivity()->toString() << endl;
    }

    ss << "Shared Date: " << getSharedDate().toString() << endl;
    ss << "Original Post Date: " << originalPost->getSharedDate().toString() << endl;
    ss << "Likes: " << getLikeCount() << endl;

    // Display comments
    if (getCommentCount() > 0) {
        ss << "Comments:" << endl;
        ss << displayComments();
    }

    ss << "-----------------------------------------------------------" << endl;

    return ss.str();
}

Post* Memory::getOriginalPost() const {
    return originalPost;
}
