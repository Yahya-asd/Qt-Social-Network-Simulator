#ifndef USER_H
#define USER_H

#include <string>
#include "page.h"
#include "activity.h"
#include "date.h"
#include "post.h"

using namespace std;

// Forward declarations to avoid circular dependencies
class Page;
class Post;

class User {
private:
    string uniqueID;
    string name;

    User** friendsList;
    int friendCount;
    static const int maxFriends = 10;

    Page** likedPages;
    int likedPageCount;
    static const int maxLikedPages = 10;

    Post** timeline;
    int postCount;
    static const int maxPosts = 20;

public:
    User(const string& uniqueID, const string& name);
    ~User();

    // Getters
    string getUniqueID() const;
    string getName() const;
    User** getFriendsList() const;
    int getFriendCount() const;
    Page** getLikedPages() const;
    int getLikedPageCount() const;
    Post** getTimeline() const;
    int getPostCount() const;

    // Friend operations
    bool addFriend(User* user);

    // Page operations
    bool likePage(Page* page);

    // Post operations
    void sharePost(const string& postID, const string& text, const Date& date);
    void sharePost(const string& postID, const string& text, const Date& date, Activity* activity);
    bool commentOnPost(const string& postID, const string& text);
    Post* findPostByID(const string& postID) const;

    // Display operations
    string displayFriendsList() const;
    string displayLikedPages() const;
    string displayTimeline() const;
    string displayHomePage(const Date& currentDate) const;
    string seeMemories(const Date& currentDate) const;
};

#endif // USER_H
