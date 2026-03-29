#ifndef PAGE_H
#define PAGE_H

#include <string>
#include "date.h"
#include "activity.h"

using namespace std;

// Forward declarations to avoid circular dependencies
class User;
class Post;

class Page {
private:
    string uniqueID;
    string title;
    User* owner;
    int likeCount;

    Post** timeline;
    int postCount;
    static const int maxPosts = 20;

public:
    Page(const string& uniqueID, const string& title, User* owner);
    ~Page();

    // Getters
    string getUniqueID() const;
    string getTitle() const;
    User* getOwner() const;
    int getLikeCount() const;
    Post** getTimeline() const;
    int getPostCount() const;

    // Like operations
    void addLike();

    // Post operations
    void sharePost(const string& postID, const string& text, const Date& date);
    void sharePost(const string& postID, const string& text, const Date& date, Activity* activity);

    // Display operations
    string displayPage() const;
    string displayTimeline() const;
};

#endif // PAGE_H
