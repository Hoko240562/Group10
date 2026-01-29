#pragma once
#include <iostream>
#include <vector>
#include <string>
#include "User.h"
#include "Member.h"
#include "Librarian.h"
#include "Book.h"
#include "User_handle_file.h"

using namespace std;

class Menu {
private:
    User* currentUser;
    vector<Book> libraryBooks; // Central data storage for the session

    // --- INTERFACE DISPLAYS ---
    void displayMainMenu() {
        cout << "\n========== LIBRARY MANAGEMENT SYSTEM ==========" << endl;
        cout << "1. Login" << endl;
        cout << "2. Register New Member" << endl;
        cout << "0. Exit" << endl;
        cout << "===============================================" << endl;
    }

    void displayMemberMenu() {
        cout << "\n---------- MEMBER DASHBOARD ----------" << endl;
        cout << "1. Search for Books" << endl;
        cout << "2. Borrow a Book" << endl;
        cout << "3. View My Borrowing History" << endl;
        cout << "4. Return a Book" << endl; // NEW OPTION
        cout << "0. Logout" << endl;
        cout << "--------------------------------------" << endl;
    }

    void displayLibrarianMenu() {
        cout << "\n********** LIBRARIAN PANEL **********\n";
        cout << "1. Add New Book to Collection\n";
        cout << "2. Update Existing Book\n";
        cout << "3. Remove Book from Library\n";
        cout << "4. Generate Inventory Report\n";
        cout << "5. Update Member\n";
        cout << "6. Remove Member\n";
        cout << "7. Manage Borrowing\n";
        cout << "0. Logout\n";
        cout << "************************************\n";
        cout << "Select Option: ";
    }


    // --- LOGIC HANDLERS ---
    void login() {
        string email, pass;
        cout << "Enter Email: "; getline(cin, email);
        cout << "Enter Password: "; getline(cin, pass);

        User* found = UserRepository::loadUserByEmail(email, pass); //
        if (found) {
            currentUser = found;
            cout << "[SUCCESS] Welcome back!" << endl;
        } else {
            cout << "[ERROR] Invalid credentials. Please try again." << endl;
        }
    }

    void handleRegistration() {
        Member newMember;
        newMember.registerMember(); // Prompts for name, email, etc.
        UserRepository::saveNewMember(newMember); // Persistent save
        cout << "[INFO] Registration successful. You may now login." << endl;
    }

    void handleBorrow() {
        string bID;
        cout << "Enter the Book ID you wish to borrow: "; getline(cin, bID);

        Member* mem = dynamic_cast<Member*>(currentUser);
        if (mem) {
            // Pass libraryBooks to update the live stock
            if (mem->borrowBookAction(libraryBooks, bID)) {
                cout << "[SUCCESS] Transaction complete." << endl;
            } else {
                cout << "[FAILED] Book unavailable or ID incorrect." << endl;
            }
        }
    }

public:
    // Constructor: Initializes system and loads external book database
    Menu() : currentUser(nullptr) {
        UserRepository::loadBooks(libraryBooks); // Sync with books.csv
    }

    ~Menu() { delete currentUser; }

    void doMenu() {
        int choice;
        while (true) {
            if (currentUser == nullptr) {
                displayMainMenu();
                cout << "Select Option: "; cin >> choice; cin.ignore();
                switch (choice) {
                    case 1: login(); break;
                    case 2: handleRegistration(); break;
                    case 0: cout << "Exiting system..." << endl; return;
                    default: cout << "Invalid selection." << endl;
                }
            } 
            else if (Librarian* lib = dynamic_cast<Librarian*>(currentUser)) {
                displayLibrarianMenu();
                cout << "Select Option: "; cin >> choice; cin.ignore();
                switch (choice) {
                    case 1: lib->addBook(libraryBooks); break; //
                    case 2: lib->updateBook(libraryBooks); break; //
                    case 3: lib->removeBook(libraryBooks); break; //
                    case 4: lib->generateReport(libraryBooks); break; // FIXED: Pass parameter
                    case 0: currentUser = nullptr; cout << "Logged out." << endl; break;
                }
            } 
            else if (Member* mem = dynamic_cast<Member*>(currentUser)) {
                displayMemberMenu();
                cout << "Select Option: "; cin >> choice; cin.ignore();
                switch (choice) {
                    case 1: {
                        string kw; cout << "Enter keyword: "; getline(cin, kw);
                        mem->searchBook(libraryBooks, kw); // Search live data
                        break;
                    }
                    case 2: handleBorrow(); break;
                    case 3: mem->viewBorrowingHistory(); break; //
                    case 4: handleReturn(); break; // ADD THIS CASE
                    case 0: currentUser = nullptr; cout << "Logged out." << endl; break;
                }
            }
        }
    }
    
    void handleReturn() {
    string bID;
    cout << "Enter the Book ID you want to return: ";
    getline(cin, bID);

    Member* mem = dynamic_cast<Member*>(currentUser);
    if (mem) {
        // Calls the return logic and passes the shared libraryBooks vector
        if (mem->returnBookAction(libraryBooks, bID)) {
            cout << "[SUCCESS] Book returned successfully." << endl;
        }
    }
}
};