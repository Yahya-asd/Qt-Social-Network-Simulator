#include "socialnetworkapp.h"
#include "memory.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <QDebug>

SocialNetworkApp::SocialNetworkApp(QObject* parent) : QObject(parent) {
    // Initialize arrays
    users = new User*[maxUsers];
    pages = new Page*[maxPages];

    userCount = 0;
    pageCount = 0;
    postIDCounter = 1;

    // Set default date
    currentDate = Date(15, 11, 2017);

    currentUser = nullptr;
}

SocialNetworkApp::~SocialNetworkApp() {
    // Clean up users
    for (int i = 0; i < userCount; i++) {
        delete users[i];
    }
    delete[] users;

    // Clean up pages
    for (int i = 0; i < pageCount; i++) {
        delete pages[i];
    }
    delete[] pages;
}
void SocialNetworkApp::Run() {
    // Check if files are empty and initialize sample data if needed
    checkAndInitializeData();
}

// Sets the current user
bool SocialNetworkApp::setCurrentUser(const string& userID) {
    User* user = findUser(userID);

    if (user) {
        currentUser = user;
        emit currentUserChanged(QString::fromStdString(user->getName()));
        emit outputGenerated(QString::fromStdString(user->getName() + " successfully set as Current User"));
        return true;
    }

    emit outputGenerated(QString::fromStdString("User with ID " + userID + " not found."));
    return false;
}

// Sets the current date
void SocialNetworkApp::setCurrentDate(int day, int month, int year) {
    currentDate = Date(day, month, year);
    emit outputGenerated(QString::fromStdString("System Date: " + currentDate.toString()));
}

// Views the friend list of the current user
void SocialNetworkApp::viewFriendList() {
    QString output;

    if (currentUser) {
        string friendListText = currentUser->displayFriendsList();
        output = QString::fromStdString(friendListText);
    } else {
        output = "No user is currently set.";
    }

    emit outputGenerated(output);
}

// Views the liked pages of the current user
void SocialNetworkApp::viewLikedPages() {
    QString output;

    if (currentUser) {
        string likedPagesText = currentUser->displayLikedPages();
        output = QString::fromStdString(likedPagesText);
    } else {
        output = "No user is currently set.";
    }

    emit outputGenerated(output);
}

// Views the timeline of the current user
void SocialNetworkApp::viewTimeline() {
    QString output;

    if (currentUser) {
        string timelineText = currentUser->displayTimeline();
        output = QString::fromStdString(timelineText);
    } else {
        output = "No user is currently set.";
    }

    emit outputGenerated(output);
}

// Views the profile of the current user
void SocialNetworkApp::viewProfile() {
    QString output;

    if (currentUser) {
        stringstream ss;
        ss << "-------------------------------------------------------------------------------------------------------------" << endl;
        ss << "Name: " << currentUser->getName() << endl;
        ss << "User ID: " << currentUser->getUniqueID() << endl;
        ss << "Friends: " << currentUser->getFriendCount() << endl;
        ss << "Liked Pages: " << currentUser->getLikedPageCount() << endl;
        ss << "-------------------------------------------------------------------------------------------------------------" << endl;

        // Display timeline
        ss << currentUser->displayTimeline();

        output = QString::fromStdString(ss.str());
    } else {
        output = "No user is currently set.";
    }

    emit outputGenerated(output);
}

// Views the home page of the current user
void SocialNetworkApp::viewHome() {
    QString output;

    if (currentUser) {
        string homePageText = currentUser->displayHomePage(currentDate);
        output = QString::fromStdString(homePageText);
    } else {
        output = "No user is currently set.";
    }

    emit outputGenerated(output);
}

// Likes a post
bool SocialNetworkApp::likePost(const string& postID) {
    QString output;

    if (!currentUser) {
        output = "No user is currently set.";
        emit outputGenerated(output);
        return false;
    }

    Post* post = findPost(postID);

    if (post) {
        if (post->addLike(currentUser)) {
            output = "Post liked successfully.";
            emit outputGenerated(output);
            return true;
        } else {
            output = "Failed to like post. You may have already liked it or it has reached maximum likes.";
            emit outputGenerated(output);
            return false;
        }
    }

    output = QString::fromStdString("Post with ID " + postID + " not found.");
    emit outputGenerated(output);
    return false;
}

// Views the list of users who liked a post
void SocialNetworkApp::viewLikedList(const string& postID) {
    QString output;

    Post* post = findPost(postID);

    if (post) {
        string likedByText = post->displayLikedBy();
        output = QString::fromStdString(likedByText);
    } else {
        output = QString::fromStdString("Post with ID " + postID + " not found.");
    }

    emit outputGenerated(output);
}

// Comments on a post
bool SocialNetworkApp::commentOnPost(const string& postID, const string& comment) {
    QString output;

    if (!currentUser) {
        output = "No user is currently set.";
        emit outputGenerated(output);
        return false;
    }

    bool success = currentUser->commentOnPost(postID, comment);

    if (success) {
        output = "Comment added successfully.";
        emit outputGenerated(output);
        return true;
    } else {
        output = QString::fromStdString("Failed to add comment. Post with ID " + postID + " not found or maximum comments reached.");
        emit outputGenerated(output);
        return false;
    }
}

// Views a post
void SocialNetworkApp::viewPost(const string& postID) {
    QString output;

    Post* post = findPost(postID);

    if (post) {
        string postText = post->displayPost();
        output = QString::fromStdString(postText);
    } else {
        output = QString::fromStdString("Post with ID " + postID + " not found.");
    }

    emit outputGenerated(output);
}

// Views the user's memories
void SocialNetworkApp::seeYourMemories() {
    QString output;

    if (currentUser) {
        string memoriesText = currentUser->seeMemories(currentDate);
        output = QString::fromStdString(memoriesText);
    } else {
        output = "No user is currently set.";
    }

    emit outputGenerated(output);
}

// Views a page
void SocialNetworkApp::viewPage(const string& pageID) {
    QString output;

    Page* page = findPage(pageID);

    if (page) {
        string pageText = page->displayPage();
        output = QString::fromStdString(pageText);
    } else {
        output = QString::fromStdString("Page with ID " + pageID + " not found.");
    }

    emit outputGenerated(output);
}

// Finds a user by ID
User* SocialNetworkApp::findUser(const string& userID) {
    for (int i = 0; i < userCount; i++) {
        if (users[i]->getUniqueID() == userID) {
            return users[i];
        }
    }
    return nullptr;
}

// Finds a page by ID
Page* SocialNetworkApp::findPage(const string& pageID) {
    for (int i = 0; i < pageCount; i++) {
        if (pages[i]->getUniqueID() == pageID) {
            return pages[i];
        }
    }
    return nullptr;
}

// Finds a post by ID
Post* SocialNetworkApp::findPost(const string& postID) {
    // Check user posts
    for (int i = 0; i < userCount; i++) {
        Post* post = users[i]->findPostByID(postID);
        if (post) {
            return post;
        }
    }

    // Check page posts
    for (int i = 0; i < pageCount; i++) {
        Post** timeline = pages[i]->getTimeline();
        int postCount = pages[i]->getPostCount();

        for (int j = 0; j < postCount; j++) {
            if (timeline[j]->getUniqueID() == postID) {
                return timeline[j];
            }
        }
    }

    return nullptr;
}

bool SocialNetworkApp::addNewUser(const string& userID, const string& userName) {
    qDebug() << "Adding user: ID =" << QString::fromStdString(userID) << ", Name =" << QString::fromStdString(userName);

    if (userCount >= maxUsers) {
        emit outputGenerated("Maximum user limit reached!");
        return false;
    }

    // Check if user already exists
    if (findUser(userID) != nullptr) {
        emit outputGenerated("User ID already exists!");
        return false;
    }

    // Create and add the user
    User* user = new User(userID, userName);
    users[userCount++] = user;

    // Save the updated user list to file
    saveUsersToFile();

    emit outputGenerated("User added successfully: " + QString::fromStdString(userName));
    return true;
}

bool SocialNetworkApp::removeUser(const string& userID) {
    qDebug() << "Removing user: ID =" << QString::fromStdString(userID);

    // Find the user
    int userIndex = -1;
    for (int i = 0; i < userCount; i++) {
        if (users[i]->getUniqueID() == userID) {
            userIndex = i;
            break;
        }
    }

    if (userIndex == -1) {
        emit outputGenerated("User not found: " + QString::fromStdString(userID));
        return false;
    }

    // Check if this is the current user
    if (currentUser == users[userIndex]) {
        // Don't allow removing the current user
        emit outputGenerated("Cannot remove the currently active user. Please switch users first.");
        return false;
    }

    // Get the user's name for the output message
    string userName = users[userIndex]->getName();

    // Delete the user object
    delete users[userIndex];

    // Shift remaining users to fill the gap
    for (int i = userIndex; i < userCount - 1; i++) {
        users[i] = users[i + 1];
    }
    userCount--;

    // Save the updated user list to file
    saveUsersToFile();

    emit outputGenerated("User removed: " + QString::fromStdString(userName));
    return true;
}

bool SocialNetworkApp::addNewPage(const string& pageID, const string& title) {
    qDebug() << "Adding page: ID =" << QString::fromStdString(pageID) << ", Title =" << QString::fromStdString(title);

    if (!currentUser) {
        emit outputGenerated("No user selected to be the page owner!");
        return false;
    }

    if (pageCount >= maxPages) {
        emit outputGenerated("Maximum page limit reached!");
        return false;
    }

    // Check if page already exists
    if (findPage(pageID) != nullptr) {
        emit outputGenerated("Page ID already exists!");
        return false;
    }

    // Create and add the page
    Page* page = new Page(pageID, title, currentUser);
    pages[pageCount++] = page;

    // Save the updated page list to file
    savePagesToFile();

    emit outputGenerated("Page added successfully: " + QString::fromStdString(title));
    return true;
}

bool SocialNetworkApp::createNewPost(const string& text) {
    qDebug() << "Creating post: " << QString::fromStdString(text);

    if (!currentUser) {
        emit outputGenerated("No user selected!");
        return false;
    }

    string postID = generateUniquePostID();
    currentUser->sharePost(postID, text, currentDate);
    emit outputGenerated("Post created successfully!");
    return true;
}

bool SocialNetworkApp::createPostWithActivity(const string& text, int activityType, const string& activityValue) {
    qDebug() << "Creating post with activity: " << QString::fromStdString(text)
    << ", Activity Type = " << activityType
    << ", Activity Value = " << QString::fromStdString(activityValue);

    if (!currentUser) {
        emit outputGenerated("No user selected!");
        return false;
    }

    string postID = generateUniquePostID();
    Activity* activity = new Activity(activityType, activityValue);
    currentUser->sharePost(postID, text, currentDate, activity);
    emit outputGenerated("Post with activity created successfully!");
    return true;
}

bool SocialNetworkApp::shareMemory(const string& postID, const string& text) {
    if (!currentUser) {
        emit outputGenerated("No user is currently set.");
        return false;
    }

    Post* post = findPost(postID);

    if (post) {
        // Create a new memory post without time check
        string newPostID = generateUniquePostID();
        Memory* memory = new Memory(newPostID, text, currentDate, currentUser, post);

        // Add to user's timeline
        currentUser->sharePost(newPostID, text, currentDate);

        emit outputGenerated("Memory shared successfully.");
        return true;
    }

    emit outputGenerated(QString::fromStdString("Post with ID " + postID + " not found."));
    return false;
}

// File operations
bool SocialNetworkApp::saveUsersToFile(const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        emit outputGenerated("Error: Could not open file for writing: " + QString::fromStdString(filename));
        return false;
    }

    // Save all users to the file
    for (int i = 0; i < userCount; i++) {
        User* user = users[i];
        file << user->getUniqueID() << "," << user->getName() << endl;
    }

    file.close();
    qDebug() << "Users saved to file:" << QString::fromStdString(filename);
    return true;
}

bool SocialNetworkApp::savePagesToFile(const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        emit outputGenerated("Error: Could not open file for writing: " + QString::fromStdString(filename));
        return false;
    }

    // Save all pages to the file
    for (int i = 0; i < pageCount; i++) {
        Page* page = pages[i];
        User* owner = page->getOwner();
        string ownerID = owner ? owner->getUniqueID() : "none";

        file << page->getUniqueID() << ","
             << page->getTitle() << ","
             << ownerID << endl;
    }

    file.close();
    qDebug() << "Pages saved to file:" << QString::fromStdString(filename);
    return true;
}

bool SocialNetworkApp::loadUsersFromFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        // File doesn't exist, not an error for loading
        qDebug() << "File not found for loading users:" << QString::fromStdString(filename);
        return false;
    }

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string userID, userName;

        getline(ss, userID, ',');
        getline(ss, userName);

        // Check if user already exists (avoid duplicates)
        if (findUser(userID) == nullptr) {
            // Create and add the user
            User* user = new User(userID, userName);
            users[userCount++] = user;
            qDebug() << "Loaded user:" << QString::fromStdString(userID) << QString::fromStdString(userName);
        }
    }

    file.close();
    return true;
}

bool SocialNetworkApp::loadPagesFromFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        // File doesn't exist, not an error for loading
        qDebug() << "File not found for loading pages:" << QString::fromStdString(filename);
        return false;
    }

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string pageID, pageTitle, ownerID;

        getline(ss, pageID, ',');
        getline(ss, pageTitle, ',');
        getline(ss, ownerID);

        // Check if page already exists (avoid duplicates)
        if (findPage(pageID) == nullptr) {
            // Find the owner
            User* owner = nullptr;
            if (ownerID != "none") {
                owner = findUser(ownerID);
            }

            // Create and add the page
            Page* page = new Page(pageID, pageTitle, owner);
            pages[pageCount++] = page;
            qDebug() << "Loaded page:" << QString::fromStdString(pageID) << QString::fromStdString(pageTitle);
        }
    }

    file.close();
    return true;
}
bool SocialNetworkApp::likePage(const string& pageID) {
    QString output;

    if (!currentUser) {
        output = "No user is currently set.";
        emit outputGenerated(output);
        return false;
    }

    Page* page = findPage(pageID);

    if (page) {
        currentUser->likePage(page);
        output = QString::fromStdString("You have liked the page: " + page->getTitle());
        emit outputGenerated(output);
        return true;
    }

    output = QString::fromStdString("Page with ID " + pageID + " not found.");
    emit outputGenerated(output);
    return false;
}
bool SocialNetworkApp::checkAndInitializeData() {
    // Check if files exist and have content
    bool usersFileEmpty = true;
    bool pagesFileEmpty = true;

    // Check users file
    ifstream usersFile("users.txt");
    if (usersFile.is_open()) {
        // Check if file is empty
        usersFile.seekg(0, ios::end);
        usersFileEmpty = (usersFile.tellg() == 0);
        usersFile.close();
    }

    // Check pages file
    ifstream pagesFile("pages.txt");
    if (pagesFile.is_open()) {
        // Check if file is empty
        pagesFile.seekg(0, ios::end);
        pagesFileEmpty = (pagesFile.tellg() == 0);
        pagesFile.close();
    }

    // If both files are empty or don't exist, initialize sample data
    if (usersFileEmpty && pagesFileEmpty) {
        initializeSampleData();

        // Save the sample data to files
        saveUsersToFile();
        savePagesToFile();

        emit outputGenerated("No existing data found. Sample data initialized and saved to files.");
        return true;
    } else {
        // Load existing data
        loadUsersFromFile();
        loadPagesFromFile();
        emit outputGenerated("Existing data loaded from files.");
        return false;
    }
}
// Implement slots
void SocialNetworkApp::onAddUserClicked(const QString& userID, const QString& userName) {
    addNewUser(userID.toStdString(), userName.toStdString());
}

void SocialNetworkApp::onRemoveUserClicked(const QString& userID) {
    // Call the actual removeUser method instead of just showing a message
    removeUser(userID.toStdString());
}

void SocialNetworkApp::onAddPageClicked(const QString& pageID, const QString& title) {
    addNewPage(pageID.toStdString(), title.toStdString());
}

void SocialNetworkApp::onCreatePostClicked(const QString& text) {
    createNewPost(text.toStdString());
}

// Generates a unique post ID
string SocialNetworkApp::generateUniquePostID() {
    return "post" + to_string(postIDCounter++);
}

// Initialize sample data for testing at the start
void SocialNetworkApp::initializeSampleData() {
    // Create users
    User* u2 = new User("u2", "Amna Akram");
    User* u3 = new User("u3", "Waheed Khan");
    User* u4 = new User("u4", "Burhan Tahir");
    User* u7 = new User("u7", "Abdullah Nadeem");
    User* u11 = new User("u11", "Ahsan Ali");
    User* u12 = new User("u12", "Ali Ahmed");

    // Add to users array
    users[userCount++] = u2;
    users[userCount++] = u3;
    users[userCount++] = u4;
    users[userCount++] = u7;
    users[userCount++] = u11;
    users[userCount++] = u12;

    // Create pages
    Page* p1 = new Page("p1", "Food Fusion", u7);
    Page* p2 = new Page("p2", "Al Jazeera English", u7);
    Page* p5 = new Page("p5", "Rumi Quotes", u7);
    Page* p9 = new Page("p9", "BBC News", u7);

    // Add to pages array
    pages[pageCount++] = p1;
    pages[pageCount++] = p2;
    pages[pageCount++] = p5;
    pages[pageCount++] = p9;

    // Setup friendships
    u7->addFriend(u3);
    u7->addFriend(u11);
    u7->addFriend(u12);

    u3->addFriend(u7);
    u11->addFriend(u7);
    u12->addFriend(u7);

    // Setup page likes
    u7->likePage(p1);
    u7->likePage(p2);
    u7->likePage(p5);
    u7->likePage(p9);

    // Create some posts

    // Waheed's post
    Date nov15(15, 11, 2017);
    Activity* activity1 = new Activity(1, "excited");
    u3->sharePost("post1", "OOP Project Started Yayy...", nov15, activity1);
    Post* post1 = u3->findPostByID("post1");
    post1->addComment("Best of Luck", u2);
    post1->addComment("Interesting", u7);

    // Ahsan's post
    u11->sharePost("post2", "Waiting for Weekend", nov15);
    Post* post2 = u11->findPostByID("post2");
    post2->addComment("Any plans for Get Together?", u4);
    post2->addComment("Yes BBQ", u7);
    post2->addComment("Lunch Buffet please", u2);

    // Ali's post
    u12->sharePost("post3", "Waiting for Result", nov15);

    // Food Fusion post
    Activity* activity2 = new Activity(3, "Kashmiri Chai (Pink Tea)");
    p1->sharePost("post4", "Try this at home...", nov15, activity2);
    Post* post4 = p1->getTimeline()[0];
    post4->addComment("Followers please try this recipe and give your feedback", u7);
    post4->addComment("Yummy", u2);
    post4->addComment("One pink tea for me", u11);

    // Al Jazeera post
    p2->sharePost("post5", "Oil drilling in Alaska's indigenous communities is on the table again.", nov15);
    Post* post5 = p2->getTimeline()[0];
    post5->addLike(u2);
    post5->addLike(u3);
    post5->addLike(u4);

    // Rumi Quotes post
    p5->sharePost("post6", "Be free of possessing things - Rumi", nov15);
    Post* post6 = p5->getTimeline()[0];
    post6->addComment("Rumi is great", u12);

    // Abdullah's posts
    Date nov14(14, 11, 2017);
    Activity* activity3 = new Activity(4, "a birthday");
    u7->sharePost("post8", "Happy Birthday to my dear Mom", nov14, activity3);
    Post* post8 = u7->findPostByID("post8");
    post8->addComment("Happy Birthday Aunty", u3);

    Date oct14(14, 10, 2017);
    Activity* activity4 = new Activity(4, "a birthday");
    u7->sharePost("post9", "Happy Birthday to my dear Father", oct14, activity4);
    Post* post9 = u7->findPostByID("post9");
    post9->addComment("Happy Birthday Uncle", u11);

    Date nov15_2015(15, 11, 2015);
    Activity* activity5 = new Activity(4, "Success");
    u7->sharePost("post10", "Got D in toughest subject... Thanks God I am Pass finally...", nov15_2015, activity5);
    Post* post10 = u7->findPostByID("post10");
    post10->addComment("Celebrations???", u11);

    // Food Fusion another post
    Date nov10(10, 11, 2017);
    Activity* activity6 = new Activity(3, "Halwa Puri");
    p1->sharePost("post11", "Sunday Special Breakfast for our followers...", nov10, activity6);

    // Increment post ID counter
    postIDCounter = 12;
}

// Slot to handle set current user action
void SocialNetworkApp::onSetCurrentUserClicked(const QString& userID) {
    setCurrentUser(userID.toStdString());
}

// Slot to handle set current date action
void SocialNetworkApp::onSetCurrentDateClicked(int day, int month, int year) {
    setCurrentDate(day, month, year);
}

// Slot to handle view home action
void SocialNetworkApp::onViewHomeClicked() {
    viewHome();
}

// Slot to handle like post action
void SocialNetworkApp::onLikePostClicked(const QString& postID) {
    likePost(postID.toStdString());
}

// Slot to handle view liked list action
void SocialNetworkApp::onViewLikedListClicked(const QString& postID) {
    viewLikedList(postID.toStdString());
}

// Slot to handle comment on post action
void SocialNetworkApp::onCommentOnPostClicked(const QString& postID, const QString& comment) {
    commentOnPost(postID.toStdString(), comment.toStdString());
}

// Slot to handle view post action
void SocialNetworkApp::onViewPostClicked(const QString& postID) {
    viewPost(postID.toStdString());
}

// Slot to handle share memory action
void SocialNetworkApp::onShareMemoryClicked(const QString& postID, const QString& text) {
    shareMemory(postID.toStdString(), text.toStdString());
}

// Slot to handle view profile action
void SocialNetworkApp::onViewProfileClicked() {
    viewProfile();
}

// Slot to handle view friend list action
void SocialNetworkApp::onViewFriendListClicked() {
    viewFriendList();
}

// Slot to handle view liked pages action
void SocialNetworkApp::onViewLikedPagesClicked() {
    viewLikedPages();
}

// Slot to handle view page action
void SocialNetworkApp::onViewPageClicked(const QString& pageID) {
    viewPage(pageID.toStdString());
}

// Slot to handle see your memories action
void SocialNetworkApp::onSeeYourMemoriesClicked() {
    seeYourMemories();
}
void SocialNetworkApp::onLikePageClicked(const QString& pageID) {
    likePage(pageID.toStdString());
}
