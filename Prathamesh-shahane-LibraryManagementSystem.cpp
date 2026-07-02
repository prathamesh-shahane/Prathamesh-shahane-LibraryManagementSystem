#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>
#include <algorithm>

using namespace std;

const string BOOKS_FILE = "books.txt";
const string MEMBERS_FILE = "members.txt";
const string LOANS_FILE = "loans.txt";

struct Book {
    int id;
    string title;
    string author;
    int quantity;
};

struct Member {
    int id;
    string name;
};

struct Loan {
    int bookId;
    int memberId;
};

string toLower(const string& text) {
    string lower = text;
    transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    return lower;
}

vector<Book> loadBooks() {
    vector<Book> books;
    ifstream file(BOOKS_FILE);
    if (!file.is_open()) return books;

    Book book;
    while (file >> book.id) {
        file.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(file, book.title);
        getline(file, book.author);
        file >> book.quantity;
        file.ignore(numeric_limits<streamsize>::max(), '\n');
        books.push_back(book);
    }
    return books;
}

vector<Member> loadMembers() {
    vector<Member> members;
    ifstream file(MEMBERS_FILE);
    if (!file.is_open()) return members;

    Member member;
    while (file >> member.id) {
        file.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(file, member.name);
        members.push_back(member);
    }
    return members;
}

vector<Loan> loadLoans() {
    vector<Loan> loans;
    ifstream file(LOANS_FILE);
    if (!file.is_open()) return loans;

    Loan loan;
    while (file >> loan.bookId >> loan.memberId) {
        loans.push_back(loan);
    }
    return loans;
}

void saveBooks(const vector<Book>& books) {
    ofstream file(BOOKS_FILE, ios::trunc);
    for (const auto& book : books) {
        file << book.id << "\n";
        file << book.title << "\n";
        file << book.author << "\n";
        file << book.quantity << "\n";
    }
}

void saveMembers(const vector<Member>& members) {
    ofstream file(MEMBERS_FILE, ios::trunc);
    for (const auto& member : members) {
        file << member.id << "\n";
        file << member.name << "\n";
    }
}

void saveLoans(const vector<Loan>& loans) {
    ofstream file(LOANS_FILE, ios::trunc);
    for (const auto& loan : loans) {
        file << loan.bookId << " " << loan.memberId << "\n";
    }
}

int findBookIndex(const vector<Book>& books, int id) {
    for (size_t i = 0; i < books.size(); ++i) {
        if (books[i].id == id) return static_cast<int>(i);
    }
    return -1;
}

int findMemberIndex(const vector<Member>& members, int id) {
    for (size_t i = 0; i < members.size(); ++i) {
        if (members[i].id == id) return static_cast<int>(i);
    }
    return -1;
}

bool isBookLoanedToMember(const vector<Loan>& loans, int bookId, int memberId) {
    for (const auto& loan : loans) {
        if (loan.bookId == bookId && loan.memberId == memberId) return true;
    }
    return false;
}

void addBook(vector<Book>& books) {
    Book book;
    cout << "Enter book ID: ";
    cin >> book.id;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (findBookIndex(books, book.id) != -1) {
        cout << "A book with this ID already exists.\n";
        return;
    }

    cout << "Enter book title: ";
    getline(cin, book.title);
    cout << "Enter book author: ";
    getline(cin, book.author);
    cout << "Enter quantity: ";
    cin >> book.quantity;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    books.push_back(book);
    saveBooks(books);
    cout << "Book added successfully.\n";
}

void addMember(vector<Member>& members) {
    Member member;
    cout << "Enter member ID: ";
    cin >> member.id;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (findMemberIndex(members, member.id) != -1) {
        cout << "A member with this ID already exists.\n";
        return;
    }

    cout << "Enter member name: ";
    getline(cin, member.name);

    members.push_back(member);
    saveMembers(members);
    cout << "Member added successfully.\n";
}

void issueBook(vector<Book>& books, vector<Member>& members, vector<Loan>& loans) {
    int bookId, memberId;
    cout << "Enter book ID to issue: ";
    cin >> bookId;
    cout << "Enter member ID: ";
    cin >> memberId;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    int bookIndex = findBookIndex(books, bookId);
    int memberIndex = findMemberIndex(members, memberId);

    if (bookIndex == -1) {
        cout << "Book not found.\n";
        return;
    }
    if (memberIndex == -1) {
        cout << "Member not found.\n";
        return;
    }
    if (books[bookIndex].quantity <= 0) {
        cout << "No copies available to issue.\n";
        return;
    }
    if (isBookLoanedToMember(loans, bookId, memberId)) {
        cout << "This member already has this book issued.\n";
        return;
    }

    books[bookIndex].quantity -= 1;
    loans.push_back({bookId, memberId});
    saveBooks(books);
    saveLoans(loans);
    cout << "Book issued successfully.\n";
}

void returnBook(vector<Book>& books, vector<Loan>& loans) {
    int bookId, memberId;
    cout << "Enter book ID to return: ";
    cin >> bookId;
    cout << "Enter member ID: ";
    cin >> memberId;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    int loanIndex = -1;
    for (size_t i = 0; i < loans.size(); ++i) {
        if (loans[i].bookId == bookId && loans[i].memberId == memberId) {
            loanIndex = static_cast<int>(i);
            break;
        }
    }
    if (loanIndex == -1) {
        cout << "No matching loan record found.\n";
        return;
    }

    int bookIndex = findBookIndex(books, bookId);
    if (bookIndex != -1) {
        books[bookIndex].quantity += 1;
    }
    loans.erase(loans.begin() + loanIndex);
    saveBooks(books);
    saveLoans(loans);
    cout << "Book returned successfully.\n";
}

void searchBooks(const vector<Book>& books) {
    string query;
    cout << "Enter title or author to search: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, query);

    string lowerQuery = toLower(query);
    bool found = false;

    cout << left << setw(10) << "ID" << setw(30) << "Title" << setw(25) << "Author" << setw(10) << "Available" << "\n";
    cout << string(75, '-') << "\n";
    for (const auto& book : books) {
        if (toLower(book.title).find(lowerQuery) != string::npos ||
            toLower(book.author).find(lowerQuery) != string::npos) {
            cout << left << setw(10) << book.id
                 << setw(30) << book.title
                 << setw(25) << book.author
                 << setw(10) << book.quantity << "\n";
            found = true;
        }
    }
    if (!found) {
        cout << "No books matched the search query.\n";
    }
}

void displayLibrary(const vector<Book>& books, const vector<Member>& members, const vector<Loan>& loans) {
    cout << "\nBooks in Library:\n";
    if (books.empty()) {
        cout << "No books available.\n";
    } else {
        cout << left << setw(10) << "ID" << setw(30) << "Title" << setw(25) << "Author" << setw(10) << "Quantity" << "\n";
        cout << string(75, '-') << "\n";
        for (const auto& book : books) {
            cout << left << setw(10) << book.id
                 << setw(30) << book.title
                 << setw(25) << book.author
                 << setw(10) << book.quantity << "\n";
        }
    }

    cout << "\nRegistered Members:\n";
    if (members.empty()) {
        cout << "No members registered.\n";
    } else {
        cout << left << setw(10) << "ID" << setw(40) << "Name" << "\n";
        cout << string(50, '-') << "\n";
        for (const auto& member : members) {
            cout << left << setw(10) << member.id << setw(40) << member.name << "\n";
        }
    }

    cout << "\nActive Loans:\n";
    if (loans.empty()) {
        cout << "No active loans.\n";
    } else {
        cout << left << setw(10) << "Book ID" << setw(12) << "Member ID" << "\n";
        cout << string(25, '-') << "\n";
        for (const auto& loan : loans) {
            cout << left << setw(10) << loan.bookId << setw(12) << loan.memberId << "\n";
        }
    }
}

void showMenu() {
    cout << "\n--- Library Management System ---\n";
    cout << "1. Add Book\n";
    cout << "2. Add Member\n";
    cout << "3. Issue Book\n";
    cout << "4. Return Book\n";
    cout << "5. Search Books\n";
    cout << "6. Display Library Status\n";
    cout << "7. Exit\n";
    cout << "Choose an option: ";
}

int main() {
    vector<Book> books = loadBooks();
    vector<Member> members = loadMembers();
    vector<Loan> loans = loadLoans();

    int option;
    bool running = true;
    while (running) {
        showMenu();
        cin >> option;
        switch (option) {
            case 1:
                addBook(books);
                break;
            case 2:
                addMember(members);
                break;
            case 3:
                issueBook(books, members, loans);
                break;
            case 4:
                returnBook(books, loans);
                break;
            case 5:
                searchBooks(books);
                break;
            case 6:
                displayLibrary(books, members, loans);
                break;
            case 7:
                running = false;
                cout << "Exiting Library Management System.\n";
                break;
            default:
                cout << "Invalid option. Please choose a number from 1 to 7.\n";
                break;
        }
    }

    return 0;
}
