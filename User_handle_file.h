#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include "User.h"
#include "Member.h"
#include "Librarian.h"
#include "Book.h"

using namespace std;

class UserRepository {
public:
    // --- USER DATA PERSISTENCE ---

    // Authenticates user from pass.txt and returns a polymorphic User pointer
    static User* loadUserByEmail(const string& email, const string& password) {
    ifstream f("pass.txt");
    if (!f.is_open()) {
        cout << "[ERROR] Could not open pass.txt\n";
        return nullptr;
    }

    string line;
    while (getline(f, line)) {
        stringstream ss(line);
        string fEmail, fPassword, role;

        getline(ss, fEmail, ',');
        getline(ss, fPassword, ',');
        getline(ss, role);

        role.erase(remove(role.begin(), role.end(), '\r'), role.end());

        if (fEmail == email && fPassword == password) {
            if (role == "member")
                return new Member(email, password);
            if (role == "librarian")
                return new Librarian(email, password);
        }
    }

    return nullptr;
}


    // Appends a new member's credentials to pass.txt for future logins
    static void saveNewMember(const Member& m) {
        // ios::app ensures we don't delete existing users
        ofstream f("pass.txt", ios::app); 
        if (f.is_open()) {
            f << m.getEmail() << "," << m.getPassword() << ",member" << endl;
            f.close();
            cout << "[SUCCESS] Member credentials saved to system." << endl;
        } else {
            cout << "[ERROR] System failed to save registration data." << endl;
        }
    }

    // --- LIBRARY DATA PERSISTENCE ---

    // Loads books from books.csv into the central vector for real-time stock management
    static void loadBooks(vector<Book>& libraryBooks) {
        ifstream file("books.csv");
        if (!file.is_open()) {
            cout << "[ERROR] Could not find books.csv database." << endl;
            return;
        }

        string line;
        getline(file, line); // Skip the header row

        int idCounter = 1001;
        while (getline(file, line)) {
            stringstream ss(line);
            string title, author, genre, height, publisher;

            // Format in books.csv: Title,Author,Genre,Height,Publisher
            // We use quotes handling for CSV if titles contain commas
            if (line[0] == '"') {
                getline(ss, title, '"'); // Handle start quote
                getline(ss, title, '"'); // Get content
                getline(ss, line, ',');  // Skip comma
            } else {
                getline(ss, title, ',');
            }

            getline(ss, author, ',');
            getline(ss, genre, ',');
            getline(ss, height, ',');
            getline(ss, publisher, ',');

            // Create Book object with default stock of 5 for borrowing tests
            if (!title.empty()) {
                libraryBooks.emplace_back(
                    "B" + to_string(idCounter++), // Generated ID
                    title, 
                    author, 
                    publisher, 
                    2024,      // Default Year
                    genre, 
                    "ISBN-DATA", // Default ISBN
                    5          // Starting Stock
                );
            }
        }
        file.close();
        cout << "[INFO] Loaded " << libraryBooks.size() << " books into the library system." << endl;
    }
};