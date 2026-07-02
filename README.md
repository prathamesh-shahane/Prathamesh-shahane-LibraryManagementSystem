## Library Management System
A console-based Library Management System in C++.

### Features
- Add books and members
- Issue books to members
- Return books
- Search books by title or author
- Display books, members, and active loans
- Persistent storage using `books.txt`, `members.txt`, and `loans.txt`

### Build & Run
1. Compile with a C++ compiler, for example:
   ```bash
   g++ LibraryManagementSystem.cpp -o LibraryManagementSystem
   ```
2. Run the executable:
   ```bash
   ./LibraryManagementSystem
   ```

### Notes
- Book, member, and loan data are stored in separate text files.
- The application loads existing library records at startup and saves changes after each operation.
