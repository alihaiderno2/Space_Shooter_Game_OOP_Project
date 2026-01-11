#include "User.h"
int User::totalUsers = 0;
int User::nextID = 1;

User::User(string name, string password, int highscore) : id(nextID++) {
    this->name = name;
    this->password = password;
    this->highscore = highscore;
    totalUsers++;
}

int User::getID() const {
    return id;
}

string User::getName() const {
    return name;
}

string User::getPassword() const {
    return password;
}

int User::getHighscore() const {
    return highscore;
}

void User::setHighscore(int score) {
    this->highscore = score;
}

int User::getTotalUsers() {
    return totalUsers;
}