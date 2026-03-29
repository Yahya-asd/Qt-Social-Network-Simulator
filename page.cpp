#include "page.h"
#include "user.h"
#include "post.h"
#include <sstream>

Page::Page(const string& uniqueID, const string& title, User* owner)
    : uniqueID(uniqueID), title(title), owner(owner), likeCount(0), postCount(0)
{
    timeline = new Post*[maxPosts];
}

Page::~Page() {
    // Delete posts
    for (int i = 0; i < postCount; i++) {
        delete timeline[i];
    }
    delete[] timeline;
}

string Page::getUniqueID() const {
    return uniqueID;
}

string Page::getTitle() const {
    return title;
}

User* Page::getOwner() const {
    return owner;
}

int Page::getLikeCount() const {
    return likeCount;
}

Post** Page::getTimeline() const {
    return timeline;
}

int Page::getPostCount() const {
    return postCount;
}

void Page::addLike() {
    likeCount++;
}

void Page::sharePost(const string& postID, const string& text, const Date& date) {
    // Check if timeline is full
    if (postCount >= maxPosts) {
        return;
    }

    // Create and add post to timeline
    Post* post = new Post(postID, text, date, nullptr);
    timeline[postCount++] = post;
}

void Page::sharePost(const string& postID, const string& text, const Date& date, Activity* activity) {
    // Check if timeline is full
    if (postCount >= maxPosts) {
        return;
    }

    // Create and add post with activity to timeline
    Post* post = new Post(postID, text, date, nullptr, activity);
    timeline[postCount++] = post;
}

string Page::displayPage() const {
    stringstream ss;

    ss << "-------------------------------------------------------------------------------------------------------------" << endl;
    ss << "Page Title: " << title << endl;
    ss << "Page ID: " << uniqueID << endl;

    if (owner != nullptr) {
        ss << "Owner: " << owner->getName() << endl;
    }

    ss << "Number of likes: " << likeCount << endl;

    // Display timeline
    ss << "Page Timeline:" << endl;
    ss << displayTimeline();

    ss << "---------------------------------------------------------------------------------------------------------------" << endl;

    return ss.str();
}

string Page::displayTimeline() const {
    stringstream ss;

    for (int i = 0; i < postCount; i++) {
        ss << timeline[i]->displayPost();
    }

    return ss.str();
}
