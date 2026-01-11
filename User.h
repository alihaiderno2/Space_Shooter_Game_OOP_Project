#pragma once
#include <iostream>
#include <string>
using namespace std;
class User {
    const int id;
    string name;
    string password;
    int highscore;
    static int totalUsers;
    static int nextID; 

public:
    User(string name = "", string password = "", int highscore = 0);

    int getID() const;
    string getName() const;
    string getPassword() const;
    int getHighscore() const;

    void setHighscore(int score);
    
    static int getTotalUsers();
};