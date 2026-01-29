#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include "User.h"
#include "Book.h"

using namespace std;

class Librarian : public User {
private:
    string librarianID;
    string employeeID;
    string shiftTimings;

    // Helper method to find book index in the shared vector
    int findBookIndexByID(const vector<Book>& libraryBooks, const string& bID) const {
        for (size_t i = 0; i < libraryBooks.size(); ++i) {
            if (libraryBooks[i].getBookID() == bID) {
                return (int)i;
            }
        }
        return -1;
    }

public:
    // --- CONSTRUCTORS ---
    Librarian() : User(), librarianID(""), employeeID(""), shiftTimings("") {}

    Librarian(const string& email, const string& password)
        : User("", "", email, "", password), librarianID("LIB101"), employeeID("EMP001"), shiftTimings("9AM-5PM") {}

    // --- BOOK MANAGEMENT (Operating on shared memory) ---

    // Adds a book to the central library list
    bool addBook(vector<Book>& libraryBooks) {
        string id, title, author, publisher, category, isbn;
        int year, stock;

        cout << "\n--- ADD NEW BOOK ---" << endl;
        cout << "Enter Book ID: "; getline(cin, id);

        if (id.empty()) return false;
        if (findBookIndexByID(libraryBooks, id) != -1) {
            cout << "[ERROR] Book ID already exists!" << endl;
            return false;
        }

        cout << "Enter Title: "; getline(cin, title);
        cout << "Enter Author: "; getline(cin, author);
        cout << "Enter Publisher: "; getline(cin, publisher);
        cout << "Enter Category: "; getline(cin, category);
        cout << "Enter ISBN: "; getline(cin, isbn);
        cout << "Enter Publication Year: "; cin >> year;
        cout << "Enter Initial Stock: "; cin >> stock;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        // Create and push back to shared vector
        libraryBooks.emplace_back(id, title, author, publisher, year, category, isbn, stock);
        cout << "[SUCCESS] Book added to system." << endl;
        return true;
    }

    // Removes a book from the central library list
    bool removeBook(vector<Book>& libraryBooks) {
        string id;
        cout << "Enter Book ID to remove: "; getline(cin, id);

        int idx = findBookIndexByID(libraryBooks, id);
        if (idx == -1) {
            cout << "[ERROR] Book not found!" << endl;
            return false;
        }

        libraryBooks.erase(libraryBooks.begin() + idx);
        cout << "[SUCCESS] Book removed from system." << endl;
        return true;
    }

    // Updates existing book details in the central library list
    bool updateBook(vector<Book>& libraryBooks) {
        string id;
        cout << "Enter Book ID to update: "; getline(cin, id);

        int idx = findBookIndexByID(libraryBooks, id);
        if (idx == -1) {
            cout << "[ERROR] Book not found!" << endl;
            return false;
        }

        Book& b = libraryBooks[idx]; // Reference to the actual book
        string input;
        int numInput;

        cout << "New Title (leave blank to skip): "; getline(cin, input);
        if (!input.empty()) b.setTitle(input);

        cout << "New Stock Quantity (-1 to skip): "; cin >> numInput;
        if (numInput >= 0) b.setStock(numInput);
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "[SUCCESS] Book updated." << endl;
        return true;
    }

    // --- REPORTING ---

    // Displays all books currently in the system
    // Inside class Librarian in Librarian.h
	void generateReport(const vector<Book>& libraryBooks) { 
	    cout << "\n========== GLOBAL LIBRARY REPORT ==========" << endl;
	    for (const auto& b : libraryBooks) {
	        cout << b.getBookInfo() << endl; // Calls info from Book.h
	    }
	}

    // --- USER OVERRIDES (English) ---
    string getInfo() override {
        return "Librarian: " + name + " (ID: " + librarianID + ")";
    }

    bool login(const string& email, const string& password) override {
        return (this->email == email && this->password == password);
    }

    void logout() override {
        cout << "[INFO] Librarian logged out." << endl;
    }

    bool changePassword(const string& oldP, const string& newP) override {
        if (password == oldP) { password = newP; return true; }
        return false;
    }

    // Required by User interface
    bool searchBook(const string& keyword) override { return false; }
    void registerMember() override { cout << "Librarians cannot register via this menu." << endl; }
};

    // --- MEMBER MANAGEMENT ---
    bool updateMember() {
    ifstream fin("members.txt");
    if (!fin.is_open()) {
        cout << "[ERROR] Cannot open members.txt\n";
        return false;
    }

    vector<string> lines;
    string line, email, name, phone;
    bool found = false;

    cout << "Enter member email to update: ";
    getline(cin, email);

    while (getline(fin, line)) {
        stringstream ss(line);
        getline(ss, email, ',');
        getline(ss, name, ',');
        getline(ss, phone);

        if (email == email) {
            found = true;
            cout << "New name: ";
            getline(cin, name);
            cout << "New phone: ";
            getline(cin, phone);

            lines.push_back(email + "," + name + "," + phone);
        } else {
            lines.push_back(line);
        }
    }
    fin.close();

    if (!found) {
        cout << "[ERROR] Member not found\n";
        return false;
    }

    ofstream fout("members.txt");
    for (const auto& l : lines)
        fout << l << endl;
    fout.close();

    cout << "[SUCCESS] Member updated\n";
    return true;
};

