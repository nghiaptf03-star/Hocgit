#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <stdexcept>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <iomanip>

using namespace std;

// ============================================================
// Custom Exception
// ============================================================
class LibraryException : public exception {
private:
    string message;

public:
    LibraryException(string msg) {
        message = msg;
    }

    const char* what() const noexcept override {
        return message.c_str();
    }
};

// ============================================================
// Helper Functions
// ============================================================
string trim(string s) {
    int start = 0;
    int end = s.length() - 1;

    while (start <= end && isspace((unsigned char)s[start])) {
        start++;
    }

    while (end >= start && isspace((unsigned char)s[end])) {
        end--;
    }

    if (start > end) return "";

    return s.substr(start, end - start + 1);
}

string toLowerString(string s) {
    transform(s.begin(), s.end(), s.begin(),
              [](unsigned char c) {
                  return tolower(c);
              });
    return s;
}

bool hasDigit(string s) {
    for (char c : s) {
        if (isdigit((unsigned char)c)) {
            return true;
        }
    }

    return false;
}

bool hasSpace(string s) {
    for (char c : s) {
        if (isspace((unsigned char)c)) {
            return true;
        }
    }

    return false;
}

bool parseDouble(string text, double& value) {
    text = trim(text);
    stringstream ss(text);

    ss >> value;

    return !ss.fail() && ss.eof();
}

bool parseInt(string text, int& value) {
    text = trim(text);
    stringstream ss(text);

    ss >> value;

    return !ss.fail() && ss.eof();
}

string formatNumber(double x) {
    stringstream ss;
    ss << fixed << setprecision(2) << x;

    string result = ss.str();

    while (!result.empty() && result.back() == '0') {
        result.pop_back();
    }

    if (!result.empty() && result.back() == '.') {
        result.pop_back();
    }

    return result;
}

// ============================================================
// Base Class: Book
// ============================================================
class Book {
protected:
    string bookID;
    string title;
    string author;
    bool isBorrowed;

public:
    Book(string bookID, string title, string author) {
        bookID = trim(bookID);
        title = trim(title);
        author = trim(author);

        if (bookID.empty()) {
            throw LibraryException("Book ID cannot be empty.");
        }

        if (title.empty()) {
            throw LibraryException("Title cannot be empty.");
        }

        if (author.empty()) {
            throw LibraryException("Author cannot be empty.");
        }

        if (hasDigit(author)) {
            throw LibraryException("Author name cannot contain numbers.");
        }

        this->bookID = bookID;
        this->title = title;
        this->author = author;
        this->isBorrowed = false;
    }

    virtual void borrowBook() {
        if (isBorrowed) {
            throw LibraryException("This book is already borrowed.");
        }

        isBorrowed = true;
        cout << "Book borrowed successfully." << endl;
    }

    virtual void returnBook() {
        isBorrowed = false;
        cout << "Book returned successfully." << endl;
    }

    virtual void showInfo() const {
        cout << "ID: " << bookID
             << ", Title: " << title
             << ", Author: " << author
             << ", Status: " << (isBorrowed ? "Borrowed" : "Available");
    }

    string getBookID() const {
        return bookID;
    }

    string getTitle() const {
        return title;
    }

    virtual ~Book() {
        // Destructor để đảm bảo class cha có thể xóa object con đúng cách
    }
};

// ============================================================
// Derived Class: DigitalBook
// ============================================================
class DigitalBook : public Book {
private:
    double fileSizeMB;

public:
    DigitalBook(string bookID, string title, string author, double fileSizeMB)
        : Book(bookID, title, author) {
        if (fileSizeMB <= 0) {
            throw LibraryException("File size must be greater than 0.");
        }

        this->fileSizeMB = fileSizeMB;
    }

    void borrowBook() override {
        Book::borrowBook();
        cout << "Download instruction: Please download this book from the library system." << endl;
    }

    void showInfo() const override {
        Book::showInfo();
        cout << endl;
        cout << "(Digital, " << formatNumber(fileSizeMB) << " MB)";
    }
};

// ============================================================
// Class: User
// ============================================================
class User {
private:
    string userID;
    string name;
    double balance;

public:
    User(string userID, string name, double balance) {
        userID = trim(userID);
        name = trim(name);

        if (userID.empty()) {
            throw LibraryException("User ID cannot be empty.");
        }

        if (name.empty()) {
            throw LibraryException("User name cannot be empty.");
        }

        if (hasDigit(name)) {
            throw LibraryException("User name cannot contain numbers.");
        }

        if (balance < 0) {
            throw LibraryException("Balance cannot be negative.");
        }

        this->userID = userID;
        this->name = name;
        this->balance = balance;
    }

    void payFine(double fine) {
        if (fine < 0) {
            throw LibraryException("Fine cannot be negative.");
        }

        if (balance < fine) {
            throw LibraryException("Insufficient balance.");
        }

        balance -= fine;
    }

    void getInfo() const {
        cout << "--- User Info ---" << endl;
        cout << "ID: " << userID << endl;
        cout << "Name: " << name << endl;
        cout << "Balance: $" << formatNumber(balance) << endl;
    }
};

// ============================================================
// Input Functions
// ============================================================
string inputID(string message) {
    string id;

    while (true) {
        cout << message;
        getline(cin, id);

        id = trim(id);

        if (id.empty()) {
            cout << "Invalid input. ID cannot be empty." << endl;
            continue;
        }

        if (hasSpace(id)) {
            cout << "Invalid input. ID cannot contain spaces." << endl;
            continue;
        }

        return id;
    }
}

string inputName(string message) {
    string name;

    while (true) {
        cout << message;
        getline(cin, name);

        name = trim(name);

        if (name.empty()) {
            cout << "Invalid input. Name cannot be empty." << endl;
            continue;
        }

        if (hasDigit(name)) {
            cout << "Invalid input. Name cannot contain numbers." << endl;
            continue;
        }

        return name;
    }
}

string inputTitle(string message) {
    string title;

    while (true) {
        cout << message;
        getline(cin, title);

        title = trim(title);

        if (title.empty()) {
            cout << "Invalid input. Title cannot be empty." << endl;
            continue;
        }

        return title;
    }
}

double inputNonNegativeDouble(string message) {
    string text;
    double value;

    while (true) {
        cout << message;
        getline(cin, text);

        if (!parseDouble(text, value)) {
            cout << "Invalid input. Please enter a number." << endl;
            continue;
        }

        if (value < 0) {
            cout << "Invalid input. Value cannot be negative." << endl;
            continue;
        }

        return value;
    }
}

double inputPositiveDouble(string message) {
    string text;
    double value;

    while (true) {
        cout << message;
        getline(cin, text);

        if (!parseDouble(text, value)) {
            cout << "Invalid input. Please enter a number." << endl;
            continue;
        }

        if (value <= 0) {
            cout << "Invalid input. Value must be greater than 0." << endl;
            continue;
        }

        return value;
    }
}

int inputIntInRange(string message, int minValue, int maxValue) {
    string text;
    int value;

    while (true) {
        cout << message;
        getline(cin, text);

        if (!parseInt(text, value)) {
            cout << "Invalid input. Please enter an integer." << endl;
            continue;
        }

        if (value < minValue || value > maxValue) {
            cout << "Invalid input. Please enter from "
                 << minValue << " to " << maxValue << "." << endl;
            continue;
        }

        return value;
    }
}

// ============================================================
// Book Checking Functions
// ============================================================
bool isDuplicateBookID(const vector<unique_ptr<Book>>& books, string id) {
    id = toLowerString(trim(id));

    for (const auto& book : books) {
        if (toLowerString(book->getBookID()) == id) {
            return true;
        }
    }

    return false;
}

bool isDuplicateTitle(const vector<unique_ptr<Book>>& books, string title) {
    title = toLowerString(trim(title));

    for (const auto& book : books) {
        if (toLowerString(book->getTitle()) == title) {
            return true;
        }
    }

    return false;
}

Book* findBookByID(const vector<unique_ptr<Book>>& books, string id) {
    id = toLowerString(trim(id));

    for (const auto& book : books) {
        if (toLowerString(book->getBookID()) == id) {
            return book.get();
        }
    }

    return nullptr;
}

string inputUniqueBookID(const vector<unique_ptr<Book>>& books) {
    string id;

    while (true) {
        id = inputID("ID: ");

        if (isDuplicateBookID(books, id)) {
            cout << "Invalid input. This book ID already exists." << endl;
            continue;
        }

        return id;
    }
}

string inputUniqueTitle(const vector<unique_ptr<Book>>& books) {
    string title;

    while (true) {
        title = inputTitle("Title: ");

        if (isDuplicateTitle(books, title)) {
            cout << "Invalid input. This book title already exists." << endl;
            continue;
        }

        return title;
    }
}

// ============================================================
// Main Program
// ============================================================
int main() {
    try {
        cout << "=== Welcome to the Library System ===" << endl;
        cout << endl;

        string userName = inputName("Enter user name: ");
        string userID = inputID("Enter user ID: ");
        double balance = inputNonNegativeDouble("Enter balance: ");

        User user(userID, userName, balance);

        cout << endl;

        int n = inputIntInRange("Enter number of books: ", 1, 1000);

        vector<unique_ptr<Book>> books;

        for (int i = 0; i < n; i++) {
            cout << endl;
            cout << "Enter details for book " << i + 1 << ":" << endl;

            string bookID = inputUniqueBookID(books);
            string title = inputUniqueTitle(books);
            string author = inputName("Author: ");

            int isDigital = inputIntInRange(
                "Is it a digital book? (1 = Yes, 0 = No): ",
                0,
                1
            );

            if (isDigital == 1) {
                double fileSize = inputPositiveDouble("File size (MB): ");

                books.push_back(
                    make_unique<DigitalBook>(bookID, title, author, fileSize)
                );
            } else {
                books.push_back(
                    make_unique<Book>(bookID, title, author)
                );
            }
        }

        cout << endl;
        cout << "--- Book Borrowing ---" << endl;

        while (true) {
            string borrowID = inputID("Borrow book ID: ");
            Book* book = findBookByID(books, borrowID);

            if (book == nullptr) {
                cout << "Error: Book ID not found. Please try again." << endl;
                continue;
            }

            try {
                book->borrowBook();
                break;
            } catch (LibraryException& e) {
                cout << "Error: " << e.what() << endl;
            }
        }

        cout << endl;

        while (true) {
            string returnID = inputID("Return book ID: ");
            Book* book = findBookByID(books, returnID);

            if (book == nullptr) {
                cout << "Error: Book ID not found. Please try again." << endl;
                continue;
            }

            book->returnBook();
            break;
        }

        cout << endl;
        cout << "--- Book List ---" << endl;

        for (const auto& book : books) {
            book->showInfo();
            cout << endl;
        }

        cout << endl;

        user.getInfo();
    } catch (LibraryException& e) {
        cout << "Library Error: " << e.what() << endl;
    } catch (...) {
        cout << "Unknown error occurred." << endl;
    }

    return 0;
}