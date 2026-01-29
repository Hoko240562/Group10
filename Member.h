#pragma once
#include <string>
#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include "User.h"
#include "Borrow.h"
#include "Book.h"

using namespace std;

class Member : public User
{
private:
    string memberID;
    string address;
    string membershipType;
    Date membershipDate;
    vector<Borrow> borrowingHistory; // Tracks all books borrowed by this member

public:
    // --- CONSTRUCTORS ---
    Member()
        : User(), memberID(""), address(""), membershipType(""), membershipDate{0,0,0} {}

    Member(const string& userID, const string& name, const string& email,
           const string& phone, const string& password,
           const string& id, const string& add, const string& type, Date d)
        : User(userID, name, email, phone, password),
          memberID(id), address(add), membershipType(type), membershipDate(d) {}

    // Constructor used for login session
    Member(const string& email, const string& password)
        : User("", "", email, "", password),
          memberID(""), address(""), membershipType(""), membershipDate{0,0,0} {}

    // --- GETTERS / SETTERS ---
    string getMemberID() const { return memberID; }
    void setMemberID(const string& id) { memberID = id; }
    // (Other getters/setters as needed)

    // --- CORE FUNCTIONALITY ---

    // Registers a new member with English prompts
    void registerMember() override
    {
        cout << "\n=== MEMBER REGISTRATION ===\n";
        cout << "Enter Email: "; getline(cin, email);
        cout << "Enter Password: "; getline(cin, password);
        cout << "Enter Full Name: "; getline(cin, name);
        cout << "Enter Phone Number: "; getline(cin, phoneNumber);
        cout << "Enter Address: "; getline(cin, address);
        
        // Default membership details
        memberID = "M" + to_string(rand() % 9000 + 1000); 
        membershipType = "Standard";
        membershipDate = {29, 1, 2026}; 
    }

    // Searches for books within the system's memory vector
    bool searchBook(const vector<Book>& libraryBooks, const string& keyword)
    {
        bool found = false;
        cout << "\n--- SEARCH RESULTS ---" << endl;
        for (const auto& b : libraryBooks) {
            if (b.getTitle().find(keyword) != string::npos || 
                b.getAuthor().find(keyword) != string::npos) {
                cout << "ID: " << b.getBookID() << " | Title: " << b.getTitle() 
                     << " | Author: " << b.getAuthor() << " | Stock: " << b.getStock() << endl;
                found = true;
            }
        }
        if (!found) cout << "No books found matching: " << keyword << endl;
        return found;
    }

    // Logic for borrowing a book and updating stock
    bool borrowBookAction(vector<Book>& allBooks, const string& bID)
    {
        for (auto& b : allBooks) {
            if (b.getBookID() == bID) {
                if (b.checkAvailability()) { // Check if stock > 0
                    b.decreaseStock(); // Update library stock
                    
                    // Generate borrow record
                    Date today = {29, 1, 2026}; 
                    Date due = {5, 2, 2026}; 
                    Borrow record("BRW" + bID, this->userID, bID, today, due, {0,0,0}, "Borrowed");
                    
                    borrowingHistory.push_back(record); // Save to history
                    return true;
                } else {
                    cout << "[ERROR] This book is out of stock!" << endl;
                    return false;
                }
            }
        }
        cout << "[ERROR] Book ID not found!" << endl;
        return false;
    }

    // Displays the list of books currently borrowed
    void viewBorrowingHistory()
    {
        cout << "\n--- BORROWING HISTORY ---" << endl;
        if (borrowingHistory.empty()) {
            cout << "No records found." << endl;
            return;
        }
        for (const auto& b : borrowingHistory) {
            cout << b.toString() << endl; // Uses utility from Borrow.h
        }
    }

    // --- OVERRIDES ---
    bool login(const string& email, const string& password) override {
        return (this->email == email && this->password == password);
    }

    void logout() override {
        cout << "[INFO] Member " << name << " has logged out." << endl;
    }

    string getInfo() override {
        return "Member: " + name + " (ID: " + memberID + ")";
    }

    bool changePassword(const string& oldP, const string& newP) override {
        if (password == oldP) { password = newP; return true; }
        return false;
    }

    // Placeholder for required interface
    bool searchBook(const string& keyword) override { return false; } 
    
	    // Logic for returning a book and updating library stock
	bool returnBookAction(vector<Book>& allBooks, const string& bID) {
	    for (auto& record : borrowingHistory) {
	        // Find the active borrow record for this book
	        if (record.getBookID() == bID && record.getStatus() == "Borrowed") {
	            
	            // 1. Update the borrow record status
	            record.returnBook(); 
	
	            // 2. Increase the book's stock in the central library list
	            for (auto& libBook : allBooks) {
	                if (libBook.getBookID() == bID) {
	                    libBook.increaseStock(); 
	                    break;
	                }
	            }
	
	            // 3. Display fine if the book is overdue
	            double fine = record.calculateOverdueFine(); 
	            if (fine > 0) {
	                cout << "[NOTICE] Overdue fine calculated: $" << fine << endl;
	            }
	
	            return true;
	        }
	    }
	    cout << "[ERROR] No active borrow record found for Book ID: " << bID << endl;
	    return false;
	}
	
};