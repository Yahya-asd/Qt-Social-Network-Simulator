#include "comment.h"
#include "user.h"
#include "page.h"
#include <sstream>

Comment::Comment(const string& text, User* commenter)
    : text(text), userCommenter(commenter), pageCommenter(nullptr)
{
}

Comment::Comment(const string& text, Page* commenter)
    : text(text), userCommenter(nullptr), pageCommenter(commenter)
{
}

Comment::~Comment() {
    // No need to delete pointers as they are managed elsewhere
}

string Comment::getText() const {
    return text;
}

User* Comment::getUserCommenter() const {
    return userCommenter;
}

Page* Comment::getPageCommenter() const {
    return pageCommenter;
}

bool Comment::isUserComment() const {
    return userCommenter != nullptr;
}

bool Comment::isPageComment() const {
    return pageCommenter != nullptr;
}

string Comment::toString() const {
    string result;

    if (userCommenter != nullptr) {
        result = userCommenter->getName() + " wrote: \"" + text + "\"";
    } else if (pageCommenter != nullptr) {
        result = pageCommenter->getTitle() + " wrote: \"" + text + "\"";
    } else { // Invalid case
        result = "Unknown wrote: \"" + text + "\"";
    }

    return result;
}
