#ifndef USERACCOUNT_H
#define USERACCOUNT_H

#include <string>
using namespace std;

struct UserAccount {
    string username;
    string password;
    int userId;
    string userType;
    UserAccount() : userId(-1) {}
    UserAccount(string u, string p, int id, string type)
        : username(u), password(p), userId(id), userType(type) {}
};

#endif
