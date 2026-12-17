
#include <iostream>
#include <string>
#include <limits>
using namespace std;

const int MAX_BOOKS = 100;

// Book data structure
struct Book {
    int id;
    string title;
    string author;
    bool available;
};

// Global storage
Book books[MAX_BOOKS];
int bookCount = 0;

// Add a new book
void addBook() {
    if (bookCount >= MAX_BOOKS) {
        cout << "\nLibrary storage is full!\n";
        return;
    }

    int id;

    cout << "\nEnter Book ID: ";
    if (!(cin >> id)) {
        cout << "Invalid ID!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    // Check for duplicate IDs
    for (int i = 0; i < bookCount; i++) {
        if (books[i].id == id) {
            cout << "Book ID already exists!\n";
            return;
        }
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    books[bookCount].id = id;

    cout << "Enter Book Title: ";
    getline(cin, books[bookCount].title);

    cout << "Enter Author Name: ";
    getline(cin, books[bookCount].author);

    books[bookCount].available = true;

    bookCount++;

    cout << "\nBook added successfully!\n";
}

// Display all books
void displayBooks() {
    if (bookCount == 0) {
        cout << "\nNo books available in the library.\n";
        return;
    }

    cout << "\n========== LIBRARY BOOKS ==========\n";

    for (int i = 0; i < bookCount; i++) {
        cout << "\nBook ID: " << books[i].id;
        cout << "\nTitle: " << books[i].title;
        cout << "\nAuthor: " << books[i].author;
        cout << "\nAvailability: "
             << (books[i].available ? "Available" : "Issued");
        cout << "\n----------------------------------\n";
    }
}


// Search for a book using its ID
void searchBook() {
    if (bookCount == 0) {
        cout << "\nLibrary is empty!\n";
        return;
    }

    int searchId;

    cout << "\nEnter Book ID to search: ";

    if (!(cin >> searchId)) {
        cout << "Invalid ID!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    // Search through the books array
    for (int i = 0; i < bookCount; i++) {

        if (books[i].id == searchId) {

            cout << "\n========== BOOK FOUND ==========\n";
            cout << "Book ID: " << books[i].id << endl;
            cout << "Title: " << books[i].title << endl;
            cout << "Author: " << books[i].author << endl;

            cout << "Availability: "
                 << (books[i].available ? "Available" : "Issued")
                 << endl;

            return;
        }
    }

    cout << "\nBook not found!\n";
}


// Issue a book using its ID
void issueBook() {
    if (bookCount == 0) {
        cout << "\nLibrary is empty!\n";
        return;
    }

    int searchId;

    cout << "\nEnter Book ID to issue: ";

    if (!(cin >> searchId)) {
        cout << "Invalid ID!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    for (int i = 0; i < bookCount; i++) {

        if (books[i].id == searchId) {

            if (books[i].available == false) {
                cout << "\nThis book is already issued!\n";
                return;
            }

            books[i].available = false;

            cout << "\nBook issued successfully!\n";
            return;
        }
    }

    cout << "\nBook not found!\n";
}


// Main function
int main() {
    int choice;

    while (true) {
        cout << "\n========== LIBRARY MANAGER ==========\n";
        cout << "1. Add Book\n";
        cout << "2. Display All Books\n";
        cout << "3. Search Book by ID\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input! Enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1:
                addBook();
                break;

            case 2:
                displayBooks();
                break;
            case 3:
                searchBook();
                break;

            case 0:
                cout << "\nExiting Library Manager...\n";
                return 0;

            default:
                cout << "\nInvalid choice! Try again.\n";
        }
    }

    return 0;
}
