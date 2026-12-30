# SZABIST University Navigator — C++17 DSA Lab Project

## Run on Windows (Dev-C++ / TDM-GCC)
1. Extract the ZIP.
2. Double-click `run_windows.bat`. The script adds the common Embarcadero Dev-C++ TDM-GCC folders to PATH, compiles `main.cpp`, and starts the local server.
3. Open `http://localhost:8080` in Chrome.
4. Keep the black terminal window open. Press Ctrl+C to stop the server.

If your compiler is installed elsewhere, edit the PATH line in `run_windows.bat` to match your TDM-GCC `bin` folders.

## DSA concepts implemented in C++
- Linked List: chatbot question history.
- Queue: incoming chatbot questions (FIFO).
- Stack: Action Manager with push and undo (LIFO).
- Hash Table: chatbot category lookup.
- Linear Search: student name / roll substring search.
- Binary Search: exact roll-number lookup (records are ordered first).
- Bubble Sort, Selection Sort, Insertion Sort: alphabetical student directory ordering.
- Graph: undirected campus-location connections.
- BFS: breadth-first campus traversal.
- DFS: depth-first campus traversal using a stack.

## Student directory note
The directory contains the five student names and roll numbers supplied for the project plus fifteen fictional sample records. All records are assigned BS AI, Section 3B. The additional names and roll numbers are placeholders, not verified student records; replace them with authorized class data before public use.

## Technology
- C++17 backend and DSA implementations
- HTML/CSS interface
- JavaScript for browser interactions and HTTP requests

The website runs locally; it is not publicly hosted. University policy, fee, and admissions content is sample guidance and should be verified with SZABIST.
