# Module 14: C++ and AI Agents

## Bookstore Restock Agent

Industry: retail bookselling (business)

This agent works with the book app I have been building in C++. It watches the shelves and gets reorders ready, but it never spends money until a person says yes.

## Goal

The goal is to keep popular books in stock. A small bookstore loses sales every time a customer asks for a book and the shelf is empty. The agent finds books that are running low and prepares a reorder, so the manager only has to review it and approve it. It is a helper for the store staff, not a chatbot for customers.

## Information it can access

The agent can read:

- Book records from books.txt: title, author, genre and copies sold
- How many copies of each book are on the shelf
- The minimum number of copies to keep for each book
- The supplier's price per copy
- The reorder budget

The agent cannot read:

- Customer names, emails or payment cards
- Staff passwords or the admin role from Module 7
- Anything outside the store's own records

Giving the agent only the data it needs follows the same idea as roles and input validation from Modules 7 and 8. If the AI makes a mistake, it cannot leak data it never had.

## Tools it can use

A tool is a function the agent is allowed to call.

- Understand request: turns a goal written in plain English into one allowed action. In the full app this would use Gemini, like my Module 9 AI search. In the demo a keyword check does this.
- Book search: finds a book by its number, like the search from Module 7.
- Stock check: lists every book that is below its minimum.
- Draft reorder: works out how many copies to buy and what it will cost.
- Ask a human: stops and waits for a yes or no.

## Actions it can take on its own

- Flag low stock: shows which books are under their minimum.
- Size the reorder: orders up to 2 times the minimum, or 3 times for best sellers (75 million or more copies sold).
- Draft a purchase order: lists the copies and cost for each book with a total, and checks the total against the $150 budget.

These actions only read data or make a draft. None of them change the records or spend money.

## What a human must approve

- Showing the stock report: no approval needed, because nothing changes.
- Drafting a reorder: no approval needed, because it is only a suggestion on the screen.
- Sending an order to the supplier: always needs approval, because it spends the store's money and cannot be undone.
- Any order over the $150 budget: the manager must approve it.
- Updating the stock numbers: only after the order is approved, so the records stay correct.
- Adding, deleting or changing the price of a book: the agent is not allowed to do this. It is kept for staff with the admin role.
- Emailing a supplier or customer: needs approval, because a message outside the store speaks for the business.

The rule is simple. The agent can look and suggest on its own, but it has to stop and ask before it does anything that costs money, changes data, or talks to someone outside the store.

## The agent loop

The code follows the 7 steps from the Module 14 starter code:

1. Receive goal: "restock our low books"
2. Understand request: decide if the goal is a stock report or a reorder
3. Check available data: read the book records and stock levels
4. Choose a tool/action: stock report or draft reorder, using a switch case
5. Execute action: build a draft purchase order, nothing is bought yet
6. Check result: is the total under the $150 budget?
7. Continue or ask a human: the manager approves before the order is sent

The code is in agent.cpp. It starts from the Module 14 starter code and uses classes, a struct, arrays, pointers, a loop, a switch case, functions and strings, in the same style as my book app.

To compile and run it:

```
g++ agent.cpp -o agent
./agent
```

## Sample run

```
Goal (q to quit): restock our low books
[3] Checking 5 book records...
   LOW: 1. The Hobbit - J.R.R. Tolkien - 2 on shelf, minimum 5
   LOW: 3. The Da Vinci Code - Dan Brown - 1 on shelf, minimum 4
   LOW: 5. Charlotte's Web - E.B. White - 0 on shelf, minimum 3
[4] Tool chosen: draft reorder
[5] Draft purchase order:
   13 x The Hobbit  $110.50
   11 x The Da Vinci Code  $93.50
   6 x Charlotte's Web  $51.00
   Total: $255.00
[6] Over the $150.00 budget, so a manager must review it

[HUMAN APPROVAL NEEDED] Send this order to the supplier? (y/n): y
Order approved and recorded. Stock updated.
```

## How it fits my book app

In Module 9 my app started sending searches to Gemini and getting back search filters, which the C++ code checks against the real book list. The agent would use the same idea for step 2, with Gemini only allowed to answer "report" or "reorder".

The AI only picks the action. The C++ code checks the data, does the math and enforces the budget, so nobody can talk the agent out of the rules.

Next steps: add a stock column to books.txt, add the agent as a new option in the menu, and save approved orders to an orders.txt file.

The book titles and stock numbers in the demo are sample data.
