#include <iostream>
#include <limits>
#include <string>
#include <vector>
using namespace std;

struct Book {
    int id;
    string title;
    string author;
    bool available = true;
};

vector<Book> library;

int readInt(const string& prompt) {
    int v;
    while (true) {
        cout << prompt;
        if (cin >> v) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return v;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid number, try again.\n";
    }
}

void addBook() {
    Book b;
    b.id = readInt("Id: ");
    cout << "Title: ";
    getline(cin, b.title);
    cout << "Author: ";
    getline(cin, b.author);
    library.push_back(b);
    cout << "Book added.\n";
}

void displayBooks() {
    if (library.empty()) {
        cout << "No books stored.\n";
        return;
    }
    for (const Book& b : library) {
        cout << b.id << " | " << b.title << " | " << b.author << " | "
             << (b.available ? "Available" : "Issued") << "\n";
    }
    Book* findBook(int id) {
    for (Book& b : library)
        if (b.id == id) return &b;
    return nullptr;
}
void searchBook() {
    int id = readInt("Enter id to search: ");
    Book* b = findBook(id);
    if (!b) {
        cout << "No book with id " << id << ".\n";
        return;
    }
    cout << b->id << " | " << b->title << " | " << b->author << " | "
         << (b->available ? "Available" : "Issued") << "\n";
}
}

int main() {
    int choice;
    do {
        cout << "\n=== Library Manager ===\n"
             << "1. Add book\n"
             << "2. Display all books\n"
             << "3. Search book by id\n"
             << "0. Exit\n";
        choice = readInt("Choice: ");
        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: searchBook(); break;
            case 0: cout << "Goodbye!\n"; break;
            default: cout << "Invalid option.\n";
        }
    } while (choice != 0);
    return 0;
}