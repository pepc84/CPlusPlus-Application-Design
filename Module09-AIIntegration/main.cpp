
#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <algorithm>
#include <cctype>
using namespace std;

// Classes
class Book
{
public:
    int number;     
    string title;   
    string author;  
    int sales;      

    void display()
    {
        cout << number << ". " << title << " - " << author << " - "
             << sales << " million copies sold\n";
    }
};

// AI integration
string interpretRequest(string request)
{
    // Strings
    transform(request.begin(), request.end(), request.begin(),
        [](unsigned char c) { return tolower(c); });

    // Search terms
    string phrases[] = {
        "search for", "find", "books", "book",
        "by", "with", "in the title", "title",
        "author", "please", "the"
    };

    for (string phrase : phrases)
    {
        size_t position;
        while ((position = request.find(phrase)) != string::npos)
            request.erase(position, phrase.length());
    }

    // Strings
    request.erase(remove(request.begin(), request.end(), '"'),
                  request.end());

    size_t first = request.find_first_not_of(" ");
    if (first == string::npos)
        return "";

    size_t last = request.find_last_not_of(" ");
    return request.substr(first, last - first + 1);
}

// Classes
class Library
{
public:
    static const int MAX = 20;
    Book books[MAX];  // Arrays
    int count = 0;

    // File I/O
    void load(string fileName)
    {
        ifstream file(fileName);
        while (count < MAX && file >> books[count].number && file.ignore()
               && getline(file, books[count].title, '|')
               && getline(file, books[count].author, '|') && file >> books[count].sales)
            count++;
    }

    // Arrays
    void list()
    {
        for (int i = 0; i < count; i++)
            books[i].display();
    }

    // File I/O
    bool add(string fileName, string title, string author, int sales)
    {
        if (count == MAX)
            return false;

        books[count].number = (count == 0) ? 1 : books[count - 1].number + 1;
        books[count].title = title;
        books[count].author = author;
        books[count].sales = sales;

        ofstream file(fileName, ios::app);
        file << '\n' << books[count].number << '|' << title << '|' << author << '|' << sales;
        count++;
        return true;
    }

    // Binary search
    Book* search(int number)
    {
        int low = 0, high = count - 1;
        while (low <= high)
        {
            int mid = (low + high) / 2;
            if (books[mid].number == number)
                return &books[mid];
            if (books[mid].number < number)
                low = mid + 1;
            else
                high = mid - 1;
        }
        return nullptr;
    }

    // AI integration
    void aiSearch(string request)
    {
        cout << "\nProcessing request...\n";

        // Search by number
        size_t numberPosition = request.find_first_of("0123456789");

        if (request.find("number") != string::npos &&
            numberPosition != string::npos)
        {
            int number = stoi(request.substr(numberPosition));
            Book* found = search(number);

            if (found != nullptr)
            {
                cout << "\nMatching book:\n";
                found->display();
            }
            else
                cout << "No matching books found.\n";

            return;
        }

        // Strings
        string query = interpretRequest(request);

        if (query.empty())
        {
            cout << "Please enter a search request.\n";
            return;
        }

        cout << "Interpreted search: " << query << "\n\n";

        // Search records
        int matches = 0;

        for (int i = 0; i < count; i++)
        {
            string title = books[i].title;
            string author = books[i].author;

            transform(title.begin(), title.end(), title.begin(),
                [](unsigned char c) { return tolower(c); });

            transform(author.begin(), author.end(), author.begin(),
                [](unsigned char c) { return tolower(c); });

            if (title.find(query) != string::npos ||
                author.find(query) != string::npos)
            {
                books[i].display();
                matches++;
            }
        }

        if (matches == 0)
            cout << "No matching books found.\n";
        else
            cout << "\nFound " << matches << " matching book(s).\n";
    }
};

// Data types
int readNumber(string prompt)
{
    int value = 0;
    cout << prompt;
    if (!(cin >> value))
    {
        cin.clear();
        value = 0;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return value;
}

// Strings
string readText(string prompt)
{
    string text;
    do
    {
        cout << prompt;
        getline(cin, text);
    } while (text.empty() || text.find('|') != string::npos);
    return text;
}

int main()
{
    Library library;
    library.load("books.txt");
    cout << "Loaded " << library.count << " books from books.txt\n";

    int choice = 0;
    while (choice != 5)
    {
        cout << "\n1. List books\n2. Search by number\n3. Add a book\n"
             << "4. AI-powered search\n5. Exit\n";
        choice = readNumber("Choice: ");

        if (choice == 1)
            library.list();
        else if (choice == 2)
        {
            // Pointers
            Book* found = library.search(readNumber("Book number: "));
            if (found != nullptr)
            {
                cout << "Found: ";
                found->display();
            }
            else
                cout << "Not found\n";
        }
        else if (choice == 3)
        {
            string title = readText("Title: ");
            string author = readText("Author: ");
            int sales = readNumber("Copies sold (millions): ");

            if (library.add("books.txt", title, author, sales))
                cout << "Added as book " << library.books[library.count - 1].number
                     << " and saved to books.txt\n";
            else
                cout << "The library is full\n";
        }
        else if (choice == 4)
        {
            // AI integration
            string request = readText("Search request: ");
            library.aiSearch(request);
        }
        else if (choice == 5)
            cout << "Goodbye!\n";
        else
            cout << "Pick 1 to 5\n";
    }

    return 0;
}
