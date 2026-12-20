
#ifndef ADMIN_H
#define ADMIN_H

#include <iostream>
#include <string>
using namespace std;

class Admin {
private:
    string adminID;
    string username;
    string password;

public:
    
    Admin();
    Admin(string id, string user, string pass);

    string getID() const;
    string getUsername() const;
    string getPassword() const;

    void setID(string id);
    void setUsername(string user);
    void setPassword(string pass);

    void display() const;
};

#endif

