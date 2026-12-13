#pragma once

#include "Book.h"
#include <vector>
#include <fstream>
#include <sstream>

using namespace std;

class Library {
public:
    vector<Book> books;

    Library() {
        loadFromFile();
    }

    void loadFromFile() {
        books.clear();
        ifstream file(Book::fileName());
        string line;

        while (getline(file, line)) {
            stringstream ss(line);
            string idStr, title, author, issuedStr;

            getline(ss, idStr, ',');
            getline(ss, title, ',');
            getline(ss, author, ',');
            getline(ss, issuedStr, ',');

            Book b;
            b.id = stoi(idStr);
            b.title = title;
            b.author = author;
            b.isIssued = (issuedStr == "1");
            books.push_back(b);
        }
        file.close();
    }

    void saveToFile() {
        ofstream file(Book::fileName());
        for (auto &b : books) {
            file << b.toFileString() << endl;
        }
        file.close();
    }

    void addBook() {
        Book b;
        cout << "Enter Book ID: "; cin >> b.id;
        cin.ignore();
        cout << "Enter Title: "; getline(cin, b.title);
        cout << "Enter Author: "; getline(cin, b.author);
        b.isIssued = false;

        books.push_back(b);
        saveToFile();
        cout << "Book added successfully!\n";
    }

    void viewBooks() {
        if (books.empty()) {
            cout << "No books available.\n";
            return;
        }
        for (auto &b : books) b.print();
    }

    void issueBook() {
        int id;
        cout << "Enter Book ID to issue: "; cin >> id;

        for (auto &b : books) {
            if (b.id == id) {
                if (b.isIssued) {
                    cout << "Book already issued.\n";
                } else {
                    b.isIssued = true;
                    saveToFile();
                    cout << "Book issued successfully!\n";
                }
                return;
            }
        }
        cout << "Book not found.\n";
    }

    void returnBook() {
        int id;
        cout << "Enter Book ID to return: "; cin >> id;

        for (auto &b : books) {
            if (b.id == id) {
                b.isIssued = false;
                saveToFile();
                cout << "Book returned successfully!\n";
                return;
            }
        }
        cout << "Book not found.\n";
    }

    void deleteBook() {
        int id;
        cout << "Enter Book ID to delete: "; cin >> id;

        for (size_t i = 0; i < books.size(); i++) {
            if (books[i].id == id) {
                books.erase(books.begin() + i);
                saveToFile();
                cout << "Book deleted successfully!\n";
                return;
            }
        }
        cout << "Book not found.\n";
    }
};
