#ifndef COMMENT_H
#define COMMENT_H
#include"forwarddeclarations.h"
#include <string>

using namespace std;


class Comment {
private:
    string text;
    User* userCommenter;
    Page* pageCommenter;

public:
    Comment(const string& text, User* commenter);
    Comment(const string& text, Page* commenter);
    ~Comment();

    string getText() const;
    User* getUserCommenter() const;
    Page* getPageCommenter() const;

    bool isUserComment() const;
    bool isPageComment() const;

    string toString() const;
};

#endif // COMMENT_H
