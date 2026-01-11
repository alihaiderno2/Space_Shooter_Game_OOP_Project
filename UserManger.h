#pragma once
#include "User.h"
#include <vector>
#include <string>

class UserManager {
private:
    vector<User> users;
    const string filename = "users.txt";

    void loadUsers(); 

public:
    UserManager();
    bool loginUser(string username, string password, User*& loggedInUser);
    
    bool registerUser(string username, string password);
    
    void saveUsers();
};