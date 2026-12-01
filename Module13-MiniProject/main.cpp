#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

using namespace std;

// Book class
class Book {
public:
    int number;
    string title;
    string author;
    bool available;

    void display() const {
        cout << "\nBook Number: " << number << endl;
        cout << "Title: " << title << endl;
        cout << "Author: " << author << endl;
        cout << "Status: " << (available ? "Available" : "Borrowed") << endl;
    }
};

// Input validation
int readNumber(const string& prompt) {
    string input;
    int number;

    while (true) {
        cout << prompt;
        getline(cin, input);
        stringstream ss(input);

        if (ss >> number) {
            ss >> ws;
            if (ss.eof()) {
                return number;
            }
        }

        cout << "Please enter a valid number.\n";
    }
}

string readText(const string& prompt) {
    string input;

    while (true) {
        cout << prompt;
        getline(cin, input);

        size_t first = input.find_first_not_of(" \t\r\n");
        size_t last = input.find_last_not_of(" \t\r\n");

        if (first != string::npos) {
            input = input.substr(first, last - first + 1);

            if (input.find('|') == string::npos) {
                return input;
            }
        }

        cout << "Input cannot be empty or contain '|'. Try again.\n";
    }
}

// Library class
class Library {
private:
    vector<Book> books;
    string filename;

    string toLower(string value) const {
        transform(value.begin(), value.end(), value.begin(),
            [](unsigned char c) {
                return static_cast<char>(tolower(c));
            });
        return value;
    }

public:
    Library(const string& file) {
        filename = file;
    }

    // File I/O
    void load() {
        ifstream file(filename);

        if (!file) {
            ofstream createFile(filename);
            return;
        }

        string line;

        while (getline(file, line)) {
            stringstream ss(line);
            string numberText, title, author, availableText;

            if (!getline(ss, numberText, '|') ||
                !getline(ss, title, '|') ||
                !getline(ss, author, '|') ||
                !getline(ss, availableText)) {
                continue;
            }

            try {
                size_t used = 0;
                int number = stoi(numberText, &used);

                if (used != numberText.size() ||
                    (availableText != "0" && availableText != "1")) {
                    continue;
                }

                Book book;
                book.number = number;
                book.title = title;
                book.author = author;
                book.available = (availableText == "1");

                books.push_back(book);
            }
            catch (...) {
                continue;
            }
        }
    }

    void save() const {
        ofstream file(filename);

        if (!file) {
            cout << "Could not save book records.\n";
            return;
        }

        for (const Book& book : books) {
            file << book.number << "|"
                 << book.title << "|"
                 << book.author << "|"
                 << (book.available ? 1 : 0) << "\n";
        }
    }

    // Display books
    void listBooks() const {
        if (books.empty()) {
            cout << "No books found.\n";
            return;
        }

        for (const Book& book : books) {
            book.display();
        }
    }

    // Search books
    void searchBooks() const {
        string search = toLower(readText("Enter book number, title, or author: "));
        bool found = false;

        for (const Book& book : books) {
            string number = to_string(book.number);

            if (number.find(search) != string::npos ||
                toLower(book.title).find(search) != string::npos ||
                toLower(book.author).find(search) != string::npos) {
                book.display();
                found = true;
            }
        }

        if (!found) {
            cout << "No matching books found.\n";
        }
    }

    Book* findByNumber(int number) {
        for (Book& book : books) {
            if (book.number == number) {
                return &book;
            }
        }

        return nullptr;
    }

    // Add books
    void addBook() {
        Book book;
        book.number = readNumber("Enter book number: ");

        if (book.number <= 0) {
            cout << "Book number must be greater than zero.\n";
            return;
        }

        if (findByNumber(book.number) != nullptr) {
            cout << "A book with that number already exists.\n";
            return;
        }

        book.title = readText("Enter title: ");
        book.author = readText("Enter author: ");
        book.available = true;

        books.push_back(book);
        save();

        cout << "Book added successfully.\n";
    }

    // Remove books
    void removeBook() {
        int number = readNumber("Enter the book number to remove: ");

        auto it = find_if(books.begin(), books.end(),
            [number](const Book& book) {
                return book.number == number;
            });

        if (it == books.end()) {
            cout << "Book not found.\n";
            return;
        }

        books.erase(it);
        save();

        cout << "Book removed successfully.\n";
    }

    // Borrow books
    void borrowBook() {
        int number = readNumber("Enter the book number to borrow: ");
        Book* book = findByNumber(number);

        if (book == nullptr) {
            cout << "Book not found.\n";
        }
        else if (!book->available) {
            cout << "This book is already borrowed.\n";
        }
        else {
            book->available = false;
            save();

            cout << "Book borrowed successfully.\n";
        }
    }

    // Return books
    void returnBook() {
        int number = readNumber("Enter the book number to return: ");
        Book* book = findByNumber(number);

        if (book == nullptr) {
            cout << "Book not found.\n";
        }
        else if (book->available) {
            cout << "This book is already available.\n";
        }
        else {
            book->available = true;
            save();

            cout << "Book returned successfully.\n";
        }
    }
};

// Admin menu
void adminMenu(Library& library) {
    int choice;

    do {
        cout << "\n--- Admin Menu ---\n";
        cout << "1. View all books\n";
        cout << "2. Search books\n";
        cout << "3. Add book\n";
        cout << "4. Remove book\n";
        cout << "5. Log out\n";

        choice = readNumber("Choose an option: ");

        switch (choice) {
            case 1:
                library.listBooks();
                break;
            case 2:
                library.searchBooks();
                break;
            case 3:
                library.addBook();
                break;
            case 4:
                library.removeBook();
                break;
            case 5:
                cout << "Logging out.\n";
                break;
            default:
                cout << "Invalid option.\n";
        }

    } while (choice != 5);
}

// Regular user menu
void userMenu(Library& library) {
    int choice;

    do {
        cout << "\n--- Regular User Menu ---\n";
        cout << "1. View all books\n";
        cout << "2. Search books\n";
        cout << "3. Borrow a book\n";
        cout << "4. Return a book\n";
        cout << "5. Log out\n";

        choice = readNumber("Choose an option: ");

        switch (choice) {
            case 1:
                library.listBooks();
                break;
            case 2:
                library.searchBooks();
                break;
            case 3:
                library.borrowBook();
                break;
            case 4:
                library.returnBook();
                break;
            case 5:
                cout << "Logging out.\n";
                break;
            default:
                cout << "Invalid option.\n";
        }

    } while (choice != 5);
}

// Main menu
int main() {
    Library library("books.txt");
    library.load();

    int choice;

    do {
        cout << "\n=== Library Management System ===\n";
        cout << "1. Admin\n";
        cout << "2. Regular User\n";
        cout << "3. Exit\n";

        choice = readNumber("Choose an option: ");

        switch (choice) {
            case 1:
                adminMenu(library);
                break;
            case 2:
                userMenu(library);
                break;
            case 3:
                cout << "Goodbye!\n";
                break;
            default:
                cout << "Invalid option.\n";
        }

    } while (choice != 3);

    return 0;
}
