#include "post.h"
#include "user.h"
#include "page.h"
#include <sstream>

Post::Post(const string& id, const string& text, const Date& date, User* author)
    : uniqueID(id), description(text), sharedDate(date), author(author), activity(nullptr),
    likeCount(0), commentCount(0)
{
    likedBy = new User*[maxLikes];
    comments = new Comment*[maxComments];
}

Post::Post(const string& id, const string& text, const Date& date, User* author, Activity* activity)
    : uniqueID(id), description(text), sharedDate(date), author(author), activity(activity),
    likeCount(0), commentCount(0)
{
    likedBy = new User*[maxLikes];
    comments = new Comment*[maxComments];
}

Post::~Post() {
    delete[] likedBy;

    // Delete comments
    for (int i = 0; i < commentCount; i++) {
        delete comments[i];
    }
    delete[] comments;

    // Delete activity if exists
    if (activity != nullptr) {
        delete activity;
    }
}

string Post::getUniqueID() const {
    return uniqueID;
}

string Post::getDescription() const {
    return description;
}

Date Post::getSharedDate() const {
    return sharedDate;
}

User* Post::getAuthor() const {
    return author;
}

Activity* Post::getActivity() const {
    return activity;
}

User** Post::getLikedBy() const {
    return likedBy;
}

int Post::getLikeCount() const {
    return likeCount;
}

Comment** Post::getComments() const {
    return comments;
}

int Post::getCommentCount() const {
    return commentCount;
}

bool Post::addLike(User* user) {
    // Check if post already has maximum likes
    if (likeCount >= maxLikes) {
        return false;
    }

    // Check if user already liked this post
    for (int i = 0; i < likeCount; i++) {
        if (likedBy[i] == user) {
            return false;
        }
    }

    // Add user to likedBy array
    likedBy[likeCount++] = user;
    return true;
}

bool Post::addComment(const string& text, User* commenter) {
    // Check if post already has maximum comments
    if (commentCount >= maxComments) {
        return false;
    }

    // Create and add comment
    Comment* comment = new Comment(text, commenter);
    comments[commentCount++] = comment;
    return true;
}

bool Post::addComment(const string& text, Page* commenter) {
    // Check if post already has maximum comments
    if (commentCount >= maxComments) {
        return false;
    }

    // Create and add comment
    Comment* comment = new Comment(text, commenter);
    comments[commentCount++] = comment;
    return true;
}

string Post::displayPost() const {
    stringstream ss;

    ss << "-----------------------------------------------------------" << endl;
    ss << "Post ID: " << uniqueID << endl;

    // Handle post description
    ss << "\"" << description << "\"" << endl;

    // Handle activity if present
    if (activity != nullptr) {
        ss << "Activity: " << activity->toString() << endl;
    }

    // Display shared date
    ss << "Shared Date: " << sharedDate.toString() << endl;

    // Display likes
    ss << "Likes: " << likeCount << endl;

    // Display comments
    if (commentCount > 0) {
        ss << "Comments:" << endl;
        ss << displayComments();
    }

    ss << "-----------------------------------------------------------" << endl;

    return ss.str();
}

string Post::displayComments() const {
    stringstream ss;

    for (int i = 0; i < commentCount; i++) {
        ss << comments[i]->toString() << endl;
    }

    return ss.str();
}

string Post::displayLikedBy() const {
    stringstream ss;

    ss << "Post Liked By:" << endl;
    for (int i = 0; i < likeCount; i++) {
        ss << likedBy[i]->getUniqueID() << " - " << likedBy[i]->getName() << endl;
    }

    return ss.str();
}
