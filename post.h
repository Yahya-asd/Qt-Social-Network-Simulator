#ifndef POST_H
#define POST_H

#include <string>
#include "date.h"
#include "activity.h"
#include "comment.h"

using namespace std;

// Forward declarations to avoid circular dependencies
class User;
class Page;
class Comment;

class Post {
private:
    string uniqueID;
    string description;
    Date sharedDate;
    User* author;
    Activity* activity;

    User** likedBy;
    int likeCount;
    static const int maxLikes = 10;

    Comment** comments;
    int commentCount;
    static const int maxComments = 10;

public:
    Post(const string& id, const string& text, const Date& date, User* author);
    Post(const string& id, const string& text, const Date& date, User* author, Activity* activity);
    virtual ~Post();

    // Getters
    string getUniqueID() const;
    string getDescription() const;
    Date getSharedDate() const;
    User* getAuthor() const;
    Activity* getActivity() const;
    User** getLikedBy() const;
    int getLikeCount() const;
    Comment** getComments() const;
    int getCommentCount() const;

    // Like operations
    bool addLike(User* user);

    // Comment operations
    bool addComment(const string& text, User* commenter);
    bool addComment(const string& text, Page* commenter);

    // Display operations
    virtual string displayPost() const;
    string displayComments() const;
    string displayLikedBy() const;
};

#endif // POST_H
