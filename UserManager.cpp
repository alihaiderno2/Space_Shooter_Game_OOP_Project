# include "UserManger.h"
#include <fstream>
#include <iostream>

using namespace std;

UserManager::UserManager() {
    loadUsers();
}

void UserManager::loadUsers() {
    users.clear(); 
    ifstream file(filename);
    if (file.is_open()) {
        string u, p;
        int s;
        while (file >> u >> p >> s) {
            users.push_back(User(u, p, s)); 
        }
        file.close();
    }
}

void UserManager::saveUsers() {
    ofstream file(filename);
    if (file.is_open()) {
        for (const auto& user : users) {
            file << user.getName() << " " << user.getPassword() << " " << user.getHighscore() << endl;
        }
        file.close();
    }
}

bool UserManager::registerUser(string username, string password) {
    for (const auto& user : users) {
        if (user.getName() == username) {
            cout << "Username already exists!" << endl;
            return false;
        }
    }

    users.push_back(User(username, password, 0));
    saveUsers();
    cout << "Registration Successful!" << endl;
    return true;
}

bool UserManager::loginUser(string username, string password, User*& loggedInUser) {
    for (auto& user : users) {
        if (user.getName() == username && user.getPassword() == password) {
            cout << "Login Successful!" << endl;
            loggedInUser = &user; 
            return true;
        }
    }
    cout << "Invalid Username or Password." << endl;
    return false;
}