#pragma once

#include <string>
#include <iostream>

using namespace std;

class Book {
public:
    int id;
    string title;
    string author;
    bool isIssued;

    static string fileName() {
        return "books.txt";
    }

    string toFileString() {
        return to_string(id) + "," + title + "," + author + "," + to_string(isIssued);
    }

    void print() {
        cout << id << " | " << title << " | " << author
             << " | " << (isIssued ? "Issued" : "Available") << endl;
    }
};
