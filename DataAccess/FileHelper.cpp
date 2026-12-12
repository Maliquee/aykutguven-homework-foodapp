#include "FileHelper.h"
#include <sstream>
using namespace std;

vector<string> FileHelper::split(const string& line, char delimiter) {
    vector<string> parts;
    stringstream stream(line);
    string part;
    while (getline(stream, part, delimiter))
        parts.push_back(part);
    return parts;
}
