#include "Admin.h"
using namespace std;

Admin::Admin(int id, const string& name, const string& email, const string& password)
    : User(id, name, email, password) {}

string Admin::getRole() const { return "Admin"; }
