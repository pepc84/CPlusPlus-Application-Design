# CPlusPlus-Application-Design

My C++ Application Design class projects and assignments.

## Module 08: Input Validation

I added input validation to my application.

- getPositiveNumber() prevents invalid, zero, and negative numbers.
- getName() prevents empty names.
- add() prevents duplicate record IDs.

The application displays an error message when invalid input is entered and allows the user to try again.

## Module 09: AI Integration

I added a real AI-powered search feature to my Library Management System using Google Gemini. Try it at https://cis25.pepc84.com

1. What it does: Allows users to search for books using normal sentences, such as "Find books written by Tolkien" or "Show me books about programming", instead of exact book numbers.
2. Data needed: The user's sentence and the list of authors from books.txt. Gemini may only pick an author from that list, plus up to 3 words that must be in the title.
3. What the user sees: The user enters a search request on the web page, sees "Searching...", then sees how Gemini understood the request and the matching books. If the server is unavailable or busy, an error message is shown.
4. Where AI fits: The C++ application runs in the browser (WebAssembly) and sends the request to my C++ server on my VPS. The server keeps the Gemini API key and asks Gemini to turn the sentence into search filters (structured JSON). The C++ code validates the result, and the Library searches its real book records and displays them.

Gemini only interprets the request. The C++ code validates everything and does the actual search, so the AI cannot invent books. Everything is in one file, main.cpp, which builds the console app (g++), the web app (em++) and the server (g++ -DSERVER).

## Module 10: The Future of Application Development with AI

Five years from now, my Library Management System could use AI to make managing books and helping users easier.

**Three tasks AI could automate:**

1. **Book recommendations:** AI could recommend books to users based on their previous borrowing history and interests.
2. **Searching for books:** AI could understand normal sentences and help users find books without needing to enter an exact title or author.
3. **Inventory management:** AI could monitor book records, identify missing or low-stock books, and suggest which books should be ordered.

**Two tasks developers should remain responsible for:**

1. **Security and user privacy:** Developers should make sure user information and borrowing records are protected. AI-generated changes should be reviewed before being implemented.
2. **Testing and final decisions:** Developers should test the application, verify that AI features work correctly, and decide which changes should be included.

**Conclusion:**

AI could make the Library Management System more useful by automating repetitive tasks and helping users find books. However, human developers should remain responsible for security, testing, and important decisions to make sure the application is reliable.

## Module 11: Application Showcase

The presentation for my Library Management System is saved in the Module11-Showcase folder.

Open Module11-Showcase/Library-Management-System.pdf to view the presentation.

## Module 12: C++ & AI

I researched PyTorch, an open-source machine learning framework used to build and train AI models.

PyTorch uses C++ in its underlying libraries, including ATen and LibTorch. C++ contributes efficient tensor calculations, memory management, and CPU and GPU execution. This helps PyTorch perform computationally intensive operations efficiently.

**Performance-Focused Feature: Binary Search**

I added a performance-focused feature to my records application using binary search.

The application keeps records sorted by ID and uses binary search to find records. Instead of checking every record one by one, binary search repeatedly divides the search range in half. This gives a lookup time of O(log n) instead of O(n).

This feature is used when searching for records, checking for duplicate IDs, and finding records to delete. The application also uses lower_bound() to insert new records in the correct sorted position.

Reference: https://docs.pytorch.org/cppdocs/

## Module 13: Mini Project

The Library Management System source code and book data are located in Module13-MiniProject.

- main.cpp contains the application code.
- books.txt stores the book records.
