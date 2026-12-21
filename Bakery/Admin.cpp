
#include "Admin.h"

Admin::Admin() {
    adminID = "";
    username = "";
    password = "";
}

Admin::Admin(string id, string user, string pass) {
    adminID = id;
    username = user;
    password = pass;
}

string Admin::getID() const {
    return adminID;
}

string Admin::getUsername() const {
    return username;
}

string Admin::getPassword() const {
    return password;
}

void Admin::setID(string id) {
    adminID = id;
}

void Admin::setUsername(string user) {
    username = user;
}

void Admin::setPassword(string pass) {
    password = pass;
}

void Admin::display() const {
    cout << "Admin ID: " << adminID << endl;
    cout << "Username: " << username << endl;
}
