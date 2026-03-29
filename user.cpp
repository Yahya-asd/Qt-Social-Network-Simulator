#include "user.h"
#include "memory.h"
#include <sstream>

User::User(const string& uniqueID, const string& name)
    : uniqueID(uniqueID), name(name), friendCount(0), likedPageCount(0), postCount(0)
{
    friendsList = new User*[maxFriends];
    likedPages = new Page*[maxLikedPages];
    timeline = new Post*[maxPosts];
}

User::~User() {
    delete[] friendsList;
    delete[] likedPages;

    // Delete posts
    for (int i = 0; i < postCount; i++) {
        delete timeline[i];
    }
    delete[] timeline;
}

string User::getUniqueID() const {
    return uniqueID;
}

string User::getName() const {
    return name;
}

User** User::getFriendsList() const {
    return friendsList;
}

int User::getFriendCount() const {
    return friendCount;
}

Page** User::getLikedPages() const {
    return likedPages;
}

int User::getLikedPageCount() const {
    return likedPageCount;
}

Post** User::getTimeline() const {
    return timeline;
}

int User::getPostCount() const {
    return postCount;
}

bool User::addFriend(User* user) {
    // Check if user is already a friend
    for (int i = 0; i < friendCount; i++) {
        if (friendsList[i] == user) {
            return false;
        }
    }

    // Check if friend list is full
    if (friendCount >= maxFriends) {
        return false;
    }

    // Add user to friends list
    friendsList[friendCount++] = user;
    return true;
}

bool User::likePage(Page* page) {
    // Check if page is already liked
    for (int i = 0; i < likedPageCount; i++) {
        if (likedPages[i] == page) {
            return false;
        }
    }

    // Check if liked pages list is full
    if (likedPageCount >= maxLikedPages) {
        return false;
    }

    // Like the page
    likedPages[likedPageCount++] = page;
    page->addLike();
    return true;
}

void User::sharePost(const string& postID, const string& text, const Date& date) {
    // Check if timeline is full
    if (postCount >= maxPosts) {
        return;
    }

    // Create and add post to timeline
    Post* post = new Post(postID, text, date, this);
    timeline[postCount++] = post;
}

void User::sharePost(const string& postID, const string& text, const Date& date, Activity* activity) {
    // Check if timeline is full
    if (postCount >= maxPosts) {
        return;
    }

    // Create and add post with activity to timeline
    Post* post = new Post(postID, text, date, this, activity);
    timeline[postCount++] = post;
}

bool User::commentOnPost(const string& postID, const string& text) {
    // Find post in timeline
    Post* post = findPostByID(postID);

    if (post) {
        return post->addComment(text, this);
    }

    // Look for post in friends' timelines
    for (int i = 0; i < friendCount; i++) {
        post = friendsList[i]->findPostByID(postID);
        if (post) {
            return post->addComment(text, this);
        }
    }

    // Look for post in liked pages' timelines
    for (int i = 0; i < likedPageCount; i++) {
        Post** pageTimeline = likedPages[i]->getTimeline();
        int pagePostCount = likedPages[i]->getPostCount();

        for (int j = 0; j < pagePostCount; j++) {
            if (pageTimeline[j]->getUniqueID() == postID) {
                return pageTimeline[j]->addComment(text, this);
            }
        }
    }

    return false;
}

Post* User::findPostByID(const string& postID) const {
    for (int i = 0; i < postCount; i++) {
        if (timeline[i]->getUniqueID() == postID) {
            return timeline[i];
        }
    }
    return nullptr;
}

string User::displayFriendsList() const {
    stringstream ss;

    ss << "-------------------------------------------------------------------------------------------------------------" << endl;
    ss << name << " - Friend List" << endl;

    for (int i = 0; i < friendCount; i++) {
        ss << friendsList[i]->getUniqueID() << " - " << friendsList[i]->getName() << endl;
    }

    ss << "---------------------------------------------------------------------------------------------------------------" << endl;

    return ss.str();
}

string User::displayLikedPages() const {
    stringstream ss;

    ss << "-------------------------------------------------------------------------------------------------------------" << endl;
    ss << name << " - Liked Pages" << endl;

    for (int i = 0; i < likedPageCount; i++) {
        ss << likedPages[i]->getUniqueID() << " - " << likedPages[i]->getTitle() << endl;
    }

    ss << "---------------------------------------------------------------------------------------------------------------" << endl;

    return ss.str();
}

string User::displayTimeline() const {
    stringstream ss;

    ss << "-------------------------------------------------------------------------------------------------------------" << endl;
    ss << name << " - Time Line" << endl;

    for (int i = 0; i < postCount; i++) {
        ss << timeline[i]->displayPost();
    }

    ss << "---------------------------------------------------------------------------------------------------------------" << endl;

    return ss.str();
}

string User::displayHomePage(const Date& currentDate) const {
    stringstream ss;

    ss << "-------------------------------------------------------------------------------------------------------------" << endl;
    ss << name << " - Home Page" << endl;

    // Display friends' posts from last 24 hours
    for (int i = 0; i < friendCount; i++) {
        Post** friendTimeline = friendsList[i]->getTimeline();
        int friendPostCount = friendsList[i]->getPostCount();

        for (int j = 0; j < friendPostCount; j++) {
            if (friendTimeline[j]->getSharedDate().isWithinLast24Hours(currentDate)) {
                ss << "--- " << friendsList[i]->getName() << " ";

                // If this post has an activity
                if (friendTimeline[j]->getActivity() != nullptr) {
                    ss << "is " << friendTimeline[j]->getActivity()->toString();
                } else {
                    ss << "shared";
                }

                ss << endl;
                ss << " \"" << friendTimeline[j]->getDescription() << "\"" << endl;

                // Display comments
                ss << friendTimeline[j]->displayComments();
            }
        }
    }

    // Display liked pages' posts from last 24 hours
    for (int i = 0; i < likedPageCount; i++) {
        Post** pageTimeline = likedPages[i]->getTimeline();
        int pagePostCount = likedPages[i]->getPostCount();

        for (int j = 0; j < pagePostCount; j++) {
            if (pageTimeline[j]->getSharedDate().isWithinLast24Hours(currentDate)) {
                ss << "--- " << likedPages[i]->getTitle() << " ";

                // If this post has an activity
                if (pageTimeline[j]->getActivity() != nullptr) {
                    ss << "is " << pageTimeline[j]->getActivity()->toString();
                } else {
                    ss << "shared";
                }

                ss << endl;
                ss << " \"" << pageTimeline[j]->getDescription() << "\"" << endl;

                // Display comments
                ss << pageTimeline[j]->displayComments();
            }
        }
    }

    ss << "---------------------------------------------------------------------------------------------------------------" << endl;

    return ss.str();
}

string User::seeMemories(const Date& currentDate) const {
    stringstream ss;

    ss << "We hope you enjoy looking back and sharing your memories on Facebook, from the most recent to those" << endl;
    ss << "long ago." << endl;
    ss << "On this Day" << endl;

    bool foundMemory = false;

    // Check for posts from same day in previous years
    for (int i = 0; i < postCount; i++) {
        Date postDate = timeline[i]->getSharedDate();

        // Check if post is from the same day and month but different year
        if (postDate.getDay() == currentDate.getDay() &&
            postDate.getMonth() == currentDate.getMonth() &&
            postDate.getYear() < currentDate.getYear()) {

            int yearsAgo = currentDate.getYear() - postDate.getYear();

            ss << yearsAgo << " Years Ago" << endl;
            ss << timeline[i]->displayPost();

            foundMemory = true;
        }
    }

    if (!foundMemory) {
        ss << "No memories found for today." << endl;
    }

    ss << "---------------------------------------------------------------------------------------------------------------" << endl;

    return ss.str();
}
