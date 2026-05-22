#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

class Book {
private:
    int bookID;
    char title[50];
    char author[50];
    bool issued;

public:
    void addBook() {
        cout << "Enter Book ID: ";
        cin >> bookID;

        cin.ignore();

        cout << "Enter Book Title: ";
        cin.getline(title, 50);

        cout << "Enter Author Name: ";
        cin.getline(author, 50);

        issued = false;
    }

    void displayBook() const {
        cout << "\nBook ID: " << bookID;
        cout << "\nTitle: " << title;
        cout << "\nAuthor: " << author;
        cout << "\nStatus: " << (issued ? "Issued" : "Available") << endl;
    }

    int getBookID() const {
        return bookID;
    }

    char* getTitle() {
        return title;
    }

    char* getAuthor() {
        return author;
    }

    bool isIssued() const {
        return issued;
    }

    void issueBook() {
        issued = true;
    }

    void returnBook() {
        issued = false;
    }
};

// Add Book
void addBookRecord() {
    Book book;

    ofstream outFile("library.dat", ios::binary | ios::app);

    book.addBook();

    outFile.write(reinterpret_cast<char*>(&book), sizeof(book));

    outFile.close();

    cout << "\nBook Added Successfully!\n";
}

// Display All Books
void displayAllBooks() {
    Book book;

    ifstream inFile("library.dat", ios::binary);

    if (!inFile) {
        cout << "File not found!\n";
        return;
    }

    while (inFile.read(reinterpret_cast<char*>(&book), sizeof(book))) {
        book.displayBook();
        cout << "------------------------\n";
    }

    inFile.close();
}

// Search Book by Title or Author
void searchBook() {
    Book book;
    char keyword[50];
    bool found = false;

    cin.ignore();

    cout << "Enter Title or Author to Search: ";
    cin.getline(keyword, 50);

    ifstream inFile("library.dat", ios::binary);

    while (inFile.read(reinterpret_cast<char*>(&book), sizeof(book))) {

        if (strstr(book.getTitle(), keyword) ||
            strstr(book.getAuthor(), keyword)) {

            book.displayBook();
            cout << "------------------------\n";
            found = true;
        }
    }

    if (!found)
        cout << "No matching book found!\n";

    inFile.close();
}

// Issue or Return Book
void modifyBook(int id, int option) {
    Book book;

    fstream file("library.dat", ios::binary | ios::in | ios::out);

    bool found = false;

    while (file.read(reinterpret_cast<char*>(&book), sizeof(book)) && !found) {

        if (book.getBookID() == id) {

            if (option == 1) {

                if (!book.isIssued()) {
                    book.issueBook();
                    cout << "Book Issued Successfully!\n";
                }
                else {
                    cout << "Book Already Issued!\n";
                }

            }
            else if (option == 2) {

                if (book.isIssued()) {
                    book.returnBook();
                    cout << "Book Returned Successfully!\n";
                }
                else {
                    cout << "Book was not issued!\n";
                }
            }

            int pos = -1 * sizeof(book);

            file.seekp(pos, ios::cur);

            file.write(reinterpret_cast<char*>(&book), sizeof(book));

            found = true;
        }
    }

    if (!found)
        cout << "Book ID not found!\n";

    file.close();
}

// Main Function
int main() {

    int choice, id;

    do {

        cout << "\n====== LIBRARY MANAGEMENT SYSTEM ======\n";

        cout << "1. Add Book\n";
        cout << "2. Display All Books\n";
        cout << "3. Search Book\n";
        cout << "4. Issue Book\n";
        cout << "5. Return Book\n";
        cout << "6. Exit\n";

        cout << "Enter Your Choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            addBookRecord();
            break;

        case 2:
            displayAllBooks();
            break;

        case 3:
            searchBook();
            break;

        case 4:
            cout << "Enter Book ID to Issue: ";
            cin >> id;
            modifyBook(id, 1);
            break;

        case 5:
            cout << "Enter Book ID to Return: ";
            cin >> id;
            modifyBook(id, 2);
            break;

        case 6:
            cout << "Exiting Program...\n";
            break;

        default:
            cout << "Invalid Choice!\n";
        }

    } while (choice != 6);

    return 0;
}
