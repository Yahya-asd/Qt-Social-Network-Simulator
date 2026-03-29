# Qt-Social-Network-Simulator
A C++ desktop application simulating a social network ecosystem, built using the Qt Widgets framework and CMake. Features object-oriented design for managing users, pages, posts, and interactive comments.



# Social Network Simulator 🌐

A desktop application built with C++ and the Qt framework that simulates the core architecture of a social media platform. This project was developed to practice advanced Object-Oriented Programming (OOP) design, cross-entity relationships, and GUI integration using industry-standard build tools.

## 🚀 Features

* **Entity Management:** Distinct classes for `User` and `Page`, allowing both types of entities to interact within the network.
* **Interactive Timelines:** Users can author `Post` objects and attach `Activity` statuses (e.g., "feeling happy", "thinking about C++").
* **Polymorphic-Style Comments:** The `Comment` system is designed to track whether a reply was authored by a standard `User` or a business `Page`.
* **Chronological Tracking:** Custom `Date` class implementation to calculate timestamps, checking if events occurred within the last 24 hours or comparing yearly differences.

## 🛠️ Technical Stack
* **Language:** C++17
* **Framework:** Qt 6 (Widgets Module)
* [cite_start]**Build System:** CMake (Version 3.16+) [cite: 1]
* [cite_start]**Compiler Profile:** Configured for MinGW 64-bit environments[cite: 10].

## 💻 Compilation & Execution

This project uses CMake, making it highly portable. To build and run the application locally:

### Option 1: Using Qt Creator (Recommended)
1. Clone the repository.
2. Open the `CMakeLists.txt` file in Qt Creator.
3. Configure the project using a Qt 6 desktop kit (e.g., MinGW 64-bit).
4. Click **Build** and then **Run**.

### Option 2: Command Line (CMake)
Ensure you have CMake and your Qt 6 environment variables set up.
```bash
mkdir build
cd build
cmake ..
cmake --build .
./SocialNetworkApp1
