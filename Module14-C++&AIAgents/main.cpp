#include <iostream>
#include <iomanip>
#include <string>
#include <algorithm>
#include <cctype>
using namespace std;

// Module 14: C++ & AI Agents
// Bookstore Restock Agent for the book app.
//
// Example agent loop (Module 14 starter code):
//
// 1. Receive goal
// 2. Understand request
// 3. Check available data
// 4. Choose a tool/action
// 5. Execute action
// 6. Check result
// 7. Continue or ask a human
//
// C++ could provide fast application logic,
// device control, simulation, or data processing.
//
// In the full app, step 2 would use Gemini like the Module 9 AI search.
// Here a keyword check stands in for the AI so it runs with:
//   g++ agent.cpp -o agent

// Classes
class Book
{
public:
    int number;
    string title;
    string author;
    int sales;     // millions of copies sold
    int stock;     // copies on the shelf
    int minStock;  // reorder when stock falls below this

    bool isLow()
    {
        return stock < minStock;
    }

    void display()
    {
        cout << number << ". " << title << " - " << author << " - "
             << stock << " on shelf, minimum " << minStock << "\n";
    }
};

// Records
// A draft purchase order the agent prepares
struct Order
{
    int bookNumber;
    string title;
    int copies;
    double cost;
};

// Strings
string lowercase(string text)
{
    transform(text.begin(), text.end(), text.begin(),
        [](unsigned char c) { return tolower(c); });
    return text;
}

// The actions the agent is allowed to choose
enum Action { REPORT, REORDER, UNKNOWN };

// Classes
class RestockAgent
{
public:
    static const int MAX = 20;
    Book books[MAX];  // Arrays
    int count = 0;
    double pricePerCopy = 8.50;
    double budget = 150.00;  // most the agent may plan without a manager

    void addBook(string title, string author, int sales, int stock, int minStock)
    {
        if (count == MAX)
            return;
        books[count].number = count + 1;
        books[count].title = title;
        books[count].author = author;
        books[count].sales = sales;
        books[count].stock = stock;
        books[count].minStock = minStock;
        count++;
    }

    // 2. Understand request
    Action understand(string goal)
    {
        goal = lowercase(goal);
        if (goal.find("restock") != string::npos || goal.find("order") != string::npos)
            return REORDER;
        if (goal.find("stock") != string::npos || goal.find("report") != string::npos
            || goal.find("low") != string::npos)
            return REPORT;
        return UNKNOWN;
    }

    // 3. Check available data
    int checkStock()
    {
        int low = 0;
        for (int i = 0; i < count; i++)
        {
            if (books[i].isLow())
            {
                cout << "   LOW: ";
                books[i].display();
                low++;
            }
        }
        return low;
    }

    // Tool: draft (not place) an order for every low book
    int draftReorder(Order orders[], double& total)
    {
        int n = 0;
        total = 0;
        for (int i = 0; i < count; i++)
        {
            if (books[i].isLow())
            {
                // Best sellers get a bigger buffer
                int target = books[i].minStock * (books[i].sales >= 75 ? 3 : 2);
                orders[n].bookNumber = books[i].number;
                orders[n].title = books[i].title;
                orders[n].copies = target - books[i].stock;
                orders[n].cost = orders[n].copies * pricePerCopy;
                total += orders[n].cost;
                n++;
            }
        }
        return n;
    }

    // Pointers
    Book* search(int number)
    {
        for (int i = 0; i < count; i++)
            if (books[i].number == number)
                return &books[i];
        return nullptr;
    }

    // Only called after a human says yes
    void receiveOrder(Order orders[], int n)
    {
        for (int i = 0; i < n; i++)
        {
            Book* book = search(orders[i].bookNumber);
            if (book != nullptr)
                book->stock += orders[i].copies;
        }
    }
};

// 7. Ask a human
bool askHuman(string question)
{
    string answer;
    cout << "\n[HUMAN APPROVAL NEEDED] " << question << " (y/n): ";
    getline(cin, answer);
    return !answer.empty() && tolower(answer[0]) == 'y';
}

int main()
{
    cout << fixed << setprecision(2);  // show money as $0.00

    // Sample data (in the real app this comes from books.txt)
    RestockAgent agent;
    agent.addBook("The Hobbit", "J.R.R. Tolkien", 100, 2, 5);
    agent.addBook("Harry Potter and the Sorcerer's Stone", "J.K. Rowling", 120, 9, 5);
    agent.addBook("The Da Vinci Code", "Dan Brown", 80, 1, 4);
    agent.addBook("The Alchemist", "Paulo Coelho", 65, 6, 3);
    agent.addBook("Charlotte's Web", "E.B. White", 45, 0, 3);

    cout << "Bookstore Restock Agent\n";
    cout << "Try \"show me the stock report\" or \"restock our low books\"\n";

    string goal;
    while (true)
    {
        // 1. Receive goal
        cout << "\nGoal (q to quit): ";
        if (!getline(cin, goal) || goal == "q")
            break;

        // 2. Understand request
        Action action = agent.understand(goal);
        if (action == UNKNOWN)
        {
            cout << "I can only report stock or draft a reorder. Try again.\n";
            continue;
        }

        // 3. Check available data
        cout << "[3] Checking " << agent.count << " book records...\n";
        int low = agent.checkStock();
        if (low == 0)
        {
            cout << "Every book is above its minimum. Nothing to do.\n";
            continue;
        }

        // 4. Choose a tool/action
        switch (action)
        {
        case REPORT:
            cout << "[4] Tool chosen: stock report\n";
            // 5 and 6. The report above is the result, so check it
            cout << "[6] " << low << " book(s) need attention\n";
            break;

        case REORDER:
        {
            cout << "[4] Tool chosen: draft reorder\n";

            // 5. Execute action (only a draft, nothing is bought yet)
            Order orders[RestockAgent::MAX];
            double total = 0;
            int n = agent.draftReorder(orders, total);
            cout << "[5] Draft purchase order:\n";
            for (int i = 0; i < n; i++)
                cout << "   " << orders[i].copies << " x " << orders[i].title
                     << "  $" << orders[i].cost << "\n";
            cout << "   Total: $" << total << "\n";

            // 6. Check result
            if (total > agent.budget)
                cout << "[6] Over the $" << agent.budget << " budget, so a manager must review it\n";
            else
                cout << "[6] Within budget\n";

            // 7. Continue or ask a human. Spending money always needs a yes.
            if (askHuman("Send this order to the supplier?"))
            {
                agent.receiveOrder(orders, n);
                cout << "Order approved and recorded. Stock updated.\n";
            }
            else
                cout << "Order cancelled. Nothing was sent.\n";
            break;
        }

        default:
            break;
        }
    }

    cout << "Goodbye!\n";
    return 0;
}
