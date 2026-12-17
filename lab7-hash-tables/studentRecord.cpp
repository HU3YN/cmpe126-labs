#include <iostream>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include "studentRecord.h"

using namespace std;

vector<StudentRecord> readRoster(const string& filename) {
    ifstream in(filename);
    if(!in) throw runtime_error("Could not open " + filename);

    vector<StudentRecord> students;
    string line;
    getline(in, line);              // skip the header line
    int lineNumber = 1;

    while(getline(in, line)) {
        lineNumber++;
        if(!line.empty() && line.back() == '\r')
            line.pop_back();
        if(line.empty()) continue;

        stringstream ss(line);
        string id, username, lastName, firstName, major;
        if(!getline(ss, id, ',') || !getline(ss, username, ',') ||
            !getline(ss, lastName, ',') || !getline(ss, firstName, ',') ||
            !getline(ss, major, ',')) {
                throw runtime_error(filename + " line " + to_string(lineNumber) +
                    ": expected five fields.");
        }
        students.emplace_back(id, username, lastName, firstName, major);
    }
    return students;
}

vector<string> readIds(const string & filename) {
    ifstream in(filename);
    if(!in) throw runtime_error("Could not open " + filename);

    vector<string> ids;
    string line;
    while(getline(in, line)) {
        if(!line.empty() && line.back() == '\r')
            line.pop_back();
        if(line.empty()) continue;

        ids.emplace_back(line);
    }
    return ids;
}