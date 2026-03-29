#ifndef SOCIALNETWORKAPP_H
#define SOCIALNETWORKAPP_H

#include <QObject>
#include <QString>
#include "user.h"
#include "page.h"
#include "date.h"

class SocialNetworkApp : public QObject {
    Q_OBJECT

public:
    explicit SocialNetworkApp(QObject* parent = nullptr);
    ~SocialNetworkApp();

    void Run();

    // User management
    bool setCurrentUser(const string& userID);
    void setCurrentDate(int day, int month, int year);

    // View functions
    void viewFriendList();
    void viewLikedPages();
    void viewTimeline();
    void viewProfile();
    void viewHome();
    void viewPost(const string& postID);
    void viewPage(const string& pageID);
    void viewLikedList(const string& postID);
    void seeYourMemories();

    // Action functions
    bool likePost(const string& postID);
    bool commentOnPost(const string& postID, const string& comment);
    bool shareMemory(const string& postID, const string& text);
    bool likePage(const string& pageID);

    // User and page management
    bool addNewUser(const string& userID, const string& userName);
    bool removeUser(const string& userID);
    bool addNewPage(const string& pageID, const string& title);

    // Post creation
    bool createNewPost(const string& text);
    bool createPostWithActivity(const string& text, int activityType, const string& activityValue);

    // Helper functions
    User* findUser(const string& userID);
    Page* findPage(const string& pageID);
    Post* findPost(const string& postID);

    // File operations
    bool saveUsersToFile(const string& filename = "users.txt");
    bool savePagesToFile(const string& filename = "pages.txt");
    bool loadUsersFromFile(const string& filename = "users.txt");
    bool loadPagesFromFile(const string& filename = "pages.txt");
    bool checkAndInitializeData();


    // Generate unique post ID
    string generateUniquePostID();

    // Initialize sample data
    void initializeSampleData();

public slots:
    // Slots to handle UI actions
    void onSetCurrentUserClicked(const QString& userID);
    void onSetCurrentDateClicked(int day, int month, int year);
    void onViewHomeClicked();
    void onLikePostClicked(const QString& postID);
    void onViewLikedListClicked(const QString& postID);
    void onCommentOnPostClicked(const QString& postID, const QString& comment);
    void onViewPostClicked(const QString& postID);
    void onShareMemoryClicked(const QString& postID, const QString& text);
    void onViewProfileClicked();
    void onViewFriendListClicked();
    void onViewPageClicked(const QString& pageID);
    void onSeeYourMemoriesClicked();
    void onViewLikedPagesClicked();
    void onLikePageClicked(const QString& pageID);

    // User and page management slots
    void onAddUserClicked(const QString& userID, const QString& userName);
    void onRemoveUserClicked(const QString& userID);
    void onAddPageClicked(const QString& pageID, const QString& title);
    void onCreatePostClicked(const QString& text);

signals:
    // Signals to update UI
    void outputGenerated(const QString& output);
    void currentUserChanged(const QString& userName);

private:
    User** users;                   // Array of User pointers
    int userCount;                  // Number of users in the array
    static const int maxUsers = 100; // Maximum number of users

    Page** pages;                   // Array of Page pointers
    int pageCount;                  // Number of pages in the array
    static const int maxPages = 100; // Maximum number of pages

    User* currentUser;              // Currently logged-in user
    Date currentDate;               // Current system date

    int postIDCounter;              // Counter for generating unique post IDs
};

#endif // SOCIALNETWORKAPP_H
