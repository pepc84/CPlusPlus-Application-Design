
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <limits>
#include <algorithm>
#include <cctype>
using namespace std;

// This one file builds three programs:
//   g++ main.cpp                 -> console app (menu)
//   em++ main.cpp                -> web app (WebAssembly page)
//   g++ -DSERVER main.cpp ...    -> server on the VPS (talks to Gemini)
//
// AI search flow (Module 9 starter architecture):
//   User Request -> Prepare Data -> AI Service (Gemini) -> Receive Result
//   -> Validate Result -> Display to User
//
// Gemini only turns the request into search filters. It must pick the
// author and genre from the lists in books.txt, so it cannot invent books.
// The C++ Library does the actual search of the book records.

// Classes
class Book
{
public:
    int number;
    string title;
    string author;
    int sales;
    string genre;

    void display()
    {
        cout << number << ". " << title << " - " << author << " - "
             << sales << " million copies sold";
        if (!genre.empty())
            cout << " - " << genre;
        cout << "\n";
    }
};

// Strings
string lowercase(string text)
{
    transform(text.begin(), text.end(), text.begin(),
        [](unsigned char c) { return tolower(c); });
    return text;
}

// AI integration
// The search filters that Gemini fills in
struct SearchCriteria
{
    string author = "none";
    string genre = "none";
    vector<string> titleWords;
};

// Classes
class Library
{
public:
    static const int MAX = 20;
    Book books[MAX];  // Arrays
    int count = 0;

    // File I/O
    // Line format: number|title|author|sales  or  number|title|author|genre|sales
    void load(string fileName)
    {
        ifstream file(fileName);
        string line;
        while (count < MAX && getline(file, line))
        {
            vector<string> fields;
            stringstream parts(line);
            string field;
            while (getline(parts, field, '|'))
                fields.push_back(field);

            if (!line.empty() && line.back() == '\r')
                line.pop_back();
            if ((fields.size() != 4 && fields.size() != 5) || fields[0].empty()
                || fields.back().empty()
                || fields[0].find_first_not_of("0123456789") != string::npos
                || fields.back().find_first_not_of("0123456789\r") != string::npos)
                continue;

            books[count].number = stoi(fields[0]);
            books[count].title = fields[1];
            books[count].author = fields[2];
            books[count].genre = (fields.size() == 5) ? fields[3] : "";
            books[count].sales = stoi(fields.back());
            count++;
        }
    }

    // Arrays
    void list()
    {
        for (int i = 0; i < count; i++)
            books[i].display();
    }

    // File I/O
    bool add(string fileName, string title, string author, int sales, string genre)
    {
        if (count == MAX)
            return false;

        books[count].number = (count == 0) ? 1 : books[count - 1].number + 1;
        books[count].title = title;
        books[count].author = author;
        books[count].sales = sales;
        books[count].genre = genre;

        ofstream file(fileName, ios::app);
        file << '\n' << books[count].number << '|' << title << '|' << author << '|';
        if (!genre.empty())
            file << genre << '|';
        file << sales;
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
    // The only authors and genres Gemini is allowed to choose
    vector<string> authors()
    {
        vector<string> list = {"none"};
        for (int i = 0; i < count; i++)
            if (find(list.begin(), list.end(), books[i].author) == list.end())
                list.push_back(books[i].author);
        return list;
    }

    vector<string> genres()
    {
        vector<string> list = {"none"};
        for (int i = 0; i < count; i++)
            if (!books[i].genre.empty() &&
                find(list.begin(), list.end(), books[i].genre) == list.end())
                list.push_back(books[i].genre);
        return list;
    }

    // AI integration: Display to User
    // Search the real records with the filters from Gemini
    void aiSearch(SearchCriteria criteria)
    {
        cout << "Gemini interpreted your request as:\n";
        if (criteria.author != "none")
            cout << "  author: " << criteria.author << "\n";
        if (criteria.genre != "none")
            cout << "  genre: " << criteria.genre << "\n";
        for (string word : criteria.titleWords)
            cout << "  title contains: " << word << "\n";
        cout << "\n";

        int matches = 0;
        for (int i = 0; i < count; i++)
        {
            bool match = true;

            if (criteria.author != "none" && books[i].author != criteria.author)
                match = false;
            if (criteria.genre != "none" && books[i].genre != criteria.genre)
                match = false;
            for (string word : criteria.titleWords)
                if (lowercase(books[i].title).find(word) == string::npos)
                    match = false;

            if (match)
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

#if defined(SERVER) || defined(__EMSCRIPTEN__)
#include "json.hpp"
using json = nlohmann::json;

// Input validation
// A search request: 1 to 200 characters, no control characters
bool validRequest(string request)
{
    if (request.empty() || request.size() > 200)
        return false;
    for (unsigned char c : request)
        if (c < 32 || c == 127)
            return false;
    return true;
}

// Input validation
// A title word: 1 to 30 letters, digits, spaces, ' or -
bool validWord(string word)
{
    if (word.empty() || word.size() > 30)
        return false;
    for (unsigned char c : word)
        if (!isalnum(c) && c != ' ' && c != '\'' && c != '-')
            return false;
    return true;
}

// AI integration: Validate Result
// Accept only {"author": ..., "genre": ..., "title_words": [...]} where the
// author and genre are in books.txt and there are at most 3 title words
bool readCriteria(json data, Library& library, SearchCriteria& criteria)
{
    if (!data.is_object() || !data.contains("author") || !data.contains("genre")
        || !data.contains("title_words") || !data["author"].is_string()
        || !data["genre"].is_string() || !data["title_words"].is_array()
        || data["title_words"].size() > 3)
        return false;

    vector<string> authors = library.authors();
    vector<string> genres = library.genres();
    criteria.author = data["author"];
    criteria.genre = data["genre"];
    if (find(authors.begin(), authors.end(), criteria.author) == authors.end() ||
        find(genres.begin(), genres.end(), criteria.genre) == genres.end())
        return false;

    criteria.titleWords.clear();
    for (json word : data["title_words"])
    {
        if (!word.is_string() || !validWord(word))
            return false;
        criteria.titleWords.push_back(lowercase(word));
    }
    return true;
}
#endif

#if defined(SERVER)
// ---------------------------------------------------------------------------
// Server (runs on the VPS). Serves the web page and POST /api/search.
// The Gemini API key comes from the GEMINI_API_KEY environment variable and
// never leaves this program.
// ---------------------------------------------------------------------------
#define CPPHTTPLIB_OPENSSL_SUPPORT
#include "httplib.h"
#include <chrono>
#include <map>
#include <mutex>

const string MODEL = "gemini-3.1-flash-lite";
const int LIMIT_PER_USER = 3;    // searches per minute for each visitor
const int LIMIT_PER_MINUTE = 5;  // searches per minute in total
const int LIMIT_PER_DAY = 200;   // searches per day in total

// AI integration: Prepare Data
// Structured output: Gemini must answer with JSON in this exact shape, and
// the author and genre must be one of the values from books.txt
json buildGeminiRequest(string request, Library& library)
{
    json schema = {
        {"type", "object"},
        {"properties", {
            {"author", {{"type", "string"}, {"format", "enum"}, {"enum", library.authors()}}},
            {"genre", {{"type", "string"}, {"format", "enum"}, {"enum", library.genres()}}},
            {"title_words", {{"type", "array"}, {"items", {{"type", "string"}}}, {"maxItems", 3}}}}},
        {"required", {"author", "genre", "title_words"}}};

    string instructions =
        "You turn a library search request into search filters. "
        "author: the author the user asks for, from the list, or none. "
        "genre: the genre or subject the user asks for, from the list, or none. "
        "title_words: only words the user says must be in the title, otherwise empty. "
        "Do not put author names, genres or the word book in title_words.";

    json body;
    body["systemInstruction"]["parts"] = json::array({{{"text", instructions}}});
    body["contents"] = json::array({{{"role", "user"}, {"parts", json::array({{{"text", request}}})}}});
    body["generationConfig"] = {{"temperature", 0},
                                {"responseMimeType", "application/json"},
                                {"responseSchema", schema}};
    return body;
}

// Rate limiting
mutex limitLock;
map<string, vector<long>> userSearches;
vector<long> allSearches;
long dayStart = 0;
int dayCount = 0;

string checkLimits(string user)
{
    lock_guard<mutex> lock(limitLock);
    long now = chrono::duration_cast<chrono::seconds>(
        chrono::steady_clock::now().time_since_epoch()).count();

    if (now - dayStart >= 86400)
    {
        dayStart = now;
        dayCount = 0;
    }
    if (userSearches.size() > 10000)
        userSearches.clear();

    vector<long>& mine = userSearches[user];
    mine.erase(remove_if(mine.begin(), mine.end(),
        [now](long t) { return now - t >= 60; }), mine.end());
    allSearches.erase(remove_if(allSearches.begin(), allSearches.end(),
        [now](long t) { return now - t >= 60; }), allSearches.end());

    if (dayCount >= LIMIT_PER_DAY)
        return "The daily search limit has been reached. Please try again tomorrow.";
    if (allSearches.size() >= LIMIT_PER_MINUTE)
        return "The search service is busy. Please wait a minute and try again.";
    if (mine.size() >= LIMIT_PER_USER)
        return "Too many searches. Please wait a minute and try again.";

    mine.push_back(now);
    allSearches.push_back(now);
    dayCount++;
    return "";
}

void sendError(httplib::Response& res, int status, string message)
{
    res.status = status;
    res.set_content(json({{"error", message}}).dump(), "application/json");
}

int main()
{
    cout << unitbuf;  // print log lines right away (they go to journalctl)

    const char* key = getenv("GEMINI_API_KEY");
    if (key == nullptr || string(key).empty())
    {
        cout << "GEMINI_API_KEY is not set\n";
        return 1;
    }
    string apiKey = key;
    string geminiUrl = getenv("GEMINI_URL") ? getenv("GEMINI_URL")
                                            : "https://generativelanguage.googleapis.com";

    Library library;
    library.load("books.txt");
    cout << "Loaded " << library.count << " books from books.txt\n";

    httplib::Server server;
    server.set_payload_max_length(1024);  // request size limit
    server.set_mount_point("/", "./web");  // the web page (index.html)

    server.Post("/api/search", [&](const httplib::Request& req, httplib::Response& res)
    {
        // AI integration: User Request
        json body = json::parse(req.body, nullptr, false);
        if (body.is_discarded() || !body.is_object() || body.size() != 1
            || !body.contains("query") || !body["query"].is_string()
            || !validRequest(body["query"]))
            return sendError(res, 400, "Please enter a search request of 1 to 200 characters.");

        // Caddy puts the visitor's address in X-Forwarded-For
        string user = req.get_header_value("X-Forwarded-For");
        string limit = checkLimits(user.empty() ? req.remote_addr : user);
        if (!limit.empty())
            return sendError(res, 429, limit);

        // AI integration: AI Service / Model
        httplib::Client gemini(geminiUrl);
        gemini.set_address_family(AF_INET);  // IPv4: Google blocks this VPS's IPv6 location
        gemini.set_connection_timeout(5);
        gemini.set_read_timeout(25);
        httplib::Headers headers = {{"x-goog-api-key", apiKey}};
        auto result = gemini.Post("/v1beta/models/" + MODEL + ":generateContent", headers,
                                  buildGeminiRequest(body["query"], library).dump(),
                                  "application/json");

        if (!result)
        {
            cout << "Gemini unreachable: " << httplib::to_string(result.error()) << "\n";
            return sendError(res, 502, "The AI service could not be reached. Please try again later.");
        }
        if (result->status == 429)
            return sendError(res, 503, "The AI service is at its free-tier limit. Please wait a minute and try again.");
        if (result->status != 200)
        {
            cout << "Gemini error " << result->status << ": " << result->body.substr(0, 300) << "\n";
            return sendError(res, 502, "The AI service returned an error. Please try again later.");
        }

        // AI integration: Receive Result and Validate Result
        json answer = json::parse(result->body.substr(0, 20000), nullptr, false);
        SearchCriteria criteria;
        string text;
        try
        {
            text = answer.at("candidates").at(0).at("content").at("parts").at(0).at("text");
        }
        catch (...)
        {
        }
        if (!readCriteria(json::parse(text, nullptr, false), library, criteria))
            return sendError(res, 502, "The AI answer could not be used. Please rephrase your search.");

        res.set_content(json({{"author", criteria.author}, {"genre", criteria.genre},
                              {"title_words", criteria.titleWords}}).dump(),
                        "application/json");
    });

    cout << "Server running on http://127.0.0.1:8090\n";
    server.listen("127.0.0.1", 8090);
    return 0;
}

#elif defined(__EMSCRIPTEN__)
// ---------------------------------------------------------------------------
// Web app (WebAssembly). The page is built from C++ and calls the server.
// ---------------------------------------------------------------------------
#include <cstring>
#include <emscripten/emscripten.h>
#include <emscripten/fetch.h>

Library library;
string requestBody;  // must stay alive until the request finishes

// Shows a message under the search box (the loading indicator and errors)
void showStatus(string message)
{
    EM_ASM({ document.getElementById("message").textContent = UTF8ToString($0); },
           message.c_str());
}

void searchFinished()
{
    EM_ASM({ document.getElementById("search").disabled = false; });
}

// AI integration: Receive Result, Validate Result, Display to User
void onSuccess(emscripten_fetch_t* fetch)
{
    string text(fetch->data, fetch->numBytes);
    emscripten_fetch_close(fetch);
    showStatus("");

    json data = json::parse(text, nullptr, false);
    SearchCriteria criteria;
    if (data.is_discarded() || !readCriteria(data, library, criteria))
        cout << "Error: the server sent a result that could not be used.\n";
    else if (criteria.author == "none" && criteria.genre == "none" && criteria.titleWords.empty())
        cout << "Gemini did not find an author, genre or title word. Try \"books by Tolkien\".\n";
    else
        library.aiSearch(criteria);
    searchFinished();
}

void onError(emscripten_fetch_t* fetch)
{
    string message = "The search server is unavailable. Please try again later.";
    json data = json::parse(string(fetch->data ? fetch->data : "", fetch->numBytes), nullptr, false);
    if (fetch->status != 0 && data.is_object() && data.contains("error") && data["error"].is_string())
        message = data["error"];
    emscripten_fetch_close(fetch);
    showStatus("Error: " + message);
    searchFinished();
}

// AI integration: User Request
extern "C" EMSCRIPTEN_KEEPALIVE void startSearch(const char* text)
{
    string request = text;
    if (!validRequest(request))
    {
        showStatus("Please enter a search request of 1 to 200 characters.");
        searchFinished();
        return;
    }

    cout << "\nSearch: " << request << "\n";
    showStatus("Searching...");
    requestBody = json({{"query", request}}).dump();

    emscripten_fetch_attr_t attr;
    emscripten_fetch_attr_init(&attr);
    strcpy(attr.requestMethod, "POST");
    attr.attributes = EMSCRIPTEN_FETCH_LOAD_TO_MEMORY;
    static const char* headers[] = {"Content-Type", "application/json", 0};
    attr.requestHeaders = headers;
    attr.requestData = requestBody.c_str();
    attr.requestDataSize = requestBody.size();
    attr.timeoutMSecs = 30000;
    attr.onsuccess = onSuccess;
    attr.onerror = onError;
    emscripten_fetch(&attr, "/api/search");
}

int main()
{
    library.load("books.txt");

    // Build the search box on the page
    EM_ASM({
        document.title = "Library Management System - AI Search";
        var box = document.createElement("div");
        box.innerHTML = '<h2>Library AI Search</h2>'
            + '<p>Try: "Find books written by Tolkien", "Show me books about programming", '
            + '"Find science fiction books", "Search for books with the word history in the title"</p>'
            + '<input id="request" maxlength="200" size="60"> '
            + '<button id="search">Search</button> <p id="message"></p>';
        document.body.insertBefore(box, document.body.firstChild);
        var style = document.createElement("style");
        style.textContent = "#emscripten_logo, .emscripten_border, #controls, .spinner, #status,"
            + " #progress { display: none !important; } body { font-family: sans-serif; }";
        document.head.appendChild(style);
        document.getElementById("search").onclick = function() {
            this.disabled = true;
            Module.ccall("startSearch", null, ["string"], [document.getElementById("request").value]);
        };
    });

    cout << "Loaded " << library.count << " books from books.txt\n";
    library.list();
    return 0;
}

#else
// ---------------------------------------------------------------------------
// Console app. AI search needs the server that holds the Gemini key, so
// option 4 points to the web version.
// ---------------------------------------------------------------------------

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
            string genre = readText("Genre: ");

            if (library.add("books.txt", title, author, sales, genre))
                cout << "Added as book " << library.books[library.count - 1].number
                     << " and saved to books.txt\n";
            else
                cout << "The library is full\n";
        }
        else if (choice == 4)
        {
            // AI integration
            cout << "AI-powered search uses Google Gemini through the server.\n"
                 << "Open https://cis25.pepc84.com to use it.\n";
        }
        else if (choice == 5)
            cout << "Goodbye!\n";
        else
            cout << "Pick 1 to 5\n";
    }

    return 0;
}
#endif
