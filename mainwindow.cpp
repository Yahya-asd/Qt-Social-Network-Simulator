#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Create SocialNetworkApp instance
    app = new SocialNetworkApp(this);

    // Connect signals from app to slots in this class
    connect(app, &SocialNetworkApp::outputGenerated, this, &MainWindow::updateOutput);
    connect(app, &SocialNetworkApp::currentUserChanged, this, &MainWindow::updateCurrentUser);

    // Initialize the application
    app->Run();

    // Update UI with initial message
    updateOutput("Welcome to Social Network Application!");
}
void MainWindow::on_btnLikePage_clicked() {
    QString pageID = ui->txtPageID->text();

    if (pageID.isEmpty()) {
        QMessageBox::warning(this, "Warning", "Please enter a page ID!");
        return;
    }

    app->onLikePageClicked(pageID);
}
MainWindow::~MainWindow()
{
    delete ui;
    // app is a child QObject, so it will be deleted automotically
}

// Updates the output text area with new text
void MainWindow::updateOutput(const QString& output)
{
    // Set custom styling for the output text
    ui->txtOutput->setText(output);
}

// Updates the current user label
void MainWindow::updateCurrentUser(const QString& userName)
{
    ui->lblCurrentUser->setText("Current User: " + userName);
}

// Sets the current user
void MainWindow::on_btnSetUser_clicked()
{
    QString userID = ui->txtUserID->text();
    if (userID.isEmpty()) {
        QMessageBox::warning(this, "Warning", "Please enter a user ID!");
        return;
    }

    app->onSetCurrentUserClicked(userID);
}

// Sets the current date
void MainWindow::on_btnSetDate_clicked()
{
    int day = ui->spinDay->value();
    int month = ui->spinMonth->value();
    int year = ui->spinYear->value();

    app->onSetCurrentDateClicked(day, month, year);
}

// Views home page
void MainWindow::on_btnViewHome_clicked()
{
    app->onViewHomeClicked();
}

// Views profile
void MainWindow::on_btnViewProfile_clicked()
{
    app->onViewProfileClicked();
}

// Views friend list
void MainWindow::on_btnViewFriendList_clicked()
{
    app->onViewFriendListClicked();
}

// Views liked pages
void MainWindow::on_btnViewLikedPages_clicked()
{
    app->onViewLikedPagesClicked();
}

// Likes a post
void MainWindow::on_btnLikePost_clicked()
{
    QString postID = ui->txtPostID->text();
    if (postID.isEmpty()) {
        QMessageBox::warning(this, "Warning", "Please enter a post ID!");
        return;
    }

    app->onLikePostClicked(postID);
}

// Views users who liked a post
void MainWindow::on_btnViewLikedList_clicked()
{
    QString postID = ui->txtPostID->text();
    if (postID.isEmpty()) {
        QMessageBox::warning(this, "Warning", "Please enter a post ID!");
        return;
    }

    app->onViewLikedListClicked(postID);
}

// Comments on a post
void MainWindow::on_btnCommentPost_clicked()
{
    QString postID = ui->txtPostID->text();
    QString comment = ui->txtComment->text();

    if (postID.isEmpty()) {
        QMessageBox::warning(this, "Warning", "Please enter a post ID!");
        return;
    }

    if (comment.isEmpty()) {
        QMessageBox::warning(this, "Warning", "Please enter a comment!");
        return;
    }

    app->onCommentOnPostClicked(postID, comment);
}

// Views a post
void MainWindow::on_btnViewPost_clicked()
{
    QString postID = ui->txtPostID->text();
    if (postID.isEmpty()) {
        QMessageBox::warning(this, "Warning", "Please enter a post ID!");
        return;
    }

    app->onViewPostClicked(postID);
}

// Shares a memory
void MainWindow::on_btnShareMemory_clicked()
{
    QString postID = ui->txtPostID->text();
    QString text = ui->txtMemoryText->text();

    if (postID.isEmpty()) {
        QMessageBox::warning(this, "Warning", "Please enter a post ID!");
        return;
    }

    if (text.isEmpty()) {
        QMessageBox::warning(this, "Warning", "Please enter memory text!");
        return;
    }

    app->onShareMemoryClicked(postID, text);
}

// Sees memories
void MainWindow::on_btnViewMemories_clicked()
{
    app->onSeeYourMemoriesClicked();
}

// Views a page
void MainWindow::on_btnViewPage_clicked()
{
    QString pageID = ui->txtPageID->text();
    if (pageID.isEmpty()) {
        QMessageBox::warning(this, "Warning", "Please enter a page ID!");
        return;
    }

    app->onViewPageClicked(pageID);
}

// Adds a new user
void MainWindow::on_btnAddUser_clicked()
{
    QString userID = ui->txtNewUserID->text();
    QString userName = ui->txtNewUserName->text();

    qDebug() << "Add user button clicked - ID:" << userID << "Name:" << userName;

    if (userID.isEmpty() || userName.isEmpty()) {
        QMessageBox::warning(this, "Warning", "Please enter both User ID and Name!");
        return;
    }

    // Call the app's method to add the user
    bool success = app->addNewUser(userID.toStdString(), userName.toStdString());

    if (success) {
        // Clear input fields
        ui->txtNewUserID->clear();
        ui->txtNewUserName->clear();
    }
}

// Removes a user
void MainWindow::on_btnRemove_clicked()  // Or on_btnRemoveUser_clicked()
{
    QString userID = ui->txtUserIDToRemove->text();

    qDebug() << "Remove user button clicked - ID:" << userID;

    if (userID.isEmpty()) {
        QMessageBox::warning(this, "Warning", "Please enter User ID to remove!");
        return;
    }

    // Call the app's method to remove the user
    app->removeUser(userID.toStdString());
}

// Adds a new page
void MainWindow::on_btnAddPage_clicked()
{
    QString pageID = ui->txtNewPageID->text();
    QString pageTitle = ui->txtPageTitle->text();

    qDebug() << "Add page button clicked - ID:" << pageID << "Title:" << pageTitle;

    if (pageID.isEmpty() || pageTitle.isEmpty()) {
        QMessageBox::warning(this, "Warning", "Please enter both Page ID and Title!");
        return;
    }

    // Call the app's method to add the page
    app->addNewPage(pageID.toStdString(), pageTitle.toStdString());
}

// Creates a new post
void MainWindow::on_btnCreatePost_clicked()
{
    QString postText = ui->txtPostText->text();

    qDebug() << "Create post button clicked - Text:" << postText;

    if (postText.isEmpty()) {
        QMessageBox::warning(this, "Warning", "Please enter post text!");
        return;
    }

    // Call the app's method to create a post
    app->createNewPost(postText.toStdString());
}
