#ifndef STUDENTRECORD_H
#define STUDENTRECORD_H
#include <iostream>
#include <vector>
#include <string>

struct StudentRecord {
    std::string id;
    std::string username;
    std::string lastName;
    std::string firstName;
    std::string major;

public:
    StudentRecord() = default;
    StudentRecord(std::string _id, std::string _username, std::string _lastname,
        std::string _firstname, std::string _major) : id(_id), username(_username),
            lastName(_lastname), firstName(_firstname), major(_major) {}
    
    std::string toString() {
        return("Id: " + id + " Username: " + username + 
            " Last Name: " + lastName + " First Name: " + firstName +
            " Major: " + major);
    }
};

std::vector<StudentRecord> readRoster(const std::string& filename);
std::vector<std::string> readIds(const std::string& filename);

#endif