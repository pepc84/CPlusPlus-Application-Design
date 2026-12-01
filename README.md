# CPlusPlus-Application-Design
My C++ Application Design class projects and assignments.

## Module 08: Input Validation

I added input validation to my application.

- getPositiveNumber() prevents invalid, zero, and negative numbers.
- getName() prevents empty names.
- add() prevents duplicate record IDs.

The application displays an error message when invalid input is entered and allows the user to try again.

## Module 09: AI Integration

I propose adding an AI-powered search feature.

1. What it does: Allows users to search for records using normal sentences instead of exact IDs.
2. Data needed: Record IDs and names.
3. What the user sees: The user enters a search request and sees matching records.
4. Where AI fits: The application sends the request and record data to an AI model, receives the result, validates it, and displays it.

A mock version can simulate this feature without using a real AI service.

## Module 12: PyTorch Research

I researched PyTorch, an open-source machine learning framework used to build and train AI models.

PyTorch uses C++ in its underlying libraries, including ATen and LibTorch. C++ contributes efficient tensor calculations, memory management, and CPU and GPU execution. This helps PyTorch perform computationally intensive operations efficiently.

Reference: https://docs.pytorch.org/cppdocs/

## Module 11: Application Showcase

The presentation for my Library Management System is saved in the Module11-Showcase folder.

Open Module11-Showcase/Library-Management-System.pdf to view the presentation.

## Module 13: Mini Project

The Library Management System source code and book data are located in Module13-MiniProject.

- main.cpp contains the application code.
- books.txt stores the book records.
