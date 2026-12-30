#include <iostream>
#include <string>
using namespace std;

class LibraryBook {
private:
    int bookId;
    string bookTitle;
    string authorName;
    int numberOfCopies;
    float price;

    static int totalRecords;

public:
    // Default constructor
    LibraryBook() {
        bookId = 0;
        bookTitle = "";
        authorName = "";
        numberOfCopies = 0;
        price = 0.0;
        totalRecords++;
    }

    // Parameterized constructor
    LibraryBook(int id, string title, string author, int copies, float bookPrice) {
        bookId = id;
        bookTitle = title;
        authorName = author;
        numberOfCopies = copies;
        price = bookPrice;
        totalRecords++;
    }

    // Copy constructor
    LibraryBook(const LibraryBook &book) {
        bookId = book.bookId;
        bookTitle = book.bookTitle;
        authorName = book.authorName;
        numberOfCopies = book.numberOfCopies;
        price = book.price;
        totalRecords++;
    }

    void acceptDetails();
    void displayDetails();
    float calculateValue();
    void showTitleLength();
    void updateCopies(int &copies);
    float* getPricePointer();

    static int getTotalRecords() {
        return totalRecords;
    }
};

// Static data member definition
int LibraryBook::totalRecords = 0;

// Member function defined outside the class
void LibraryBook::acceptDetails() {
    cout << "Enter Book ID: ";
    cin >> bookId;
    cin.ignore();

    cout << "Enter Book Title: ";
    getline(cin, bookTitle);

    cout << "Enter Author Name: ";
    getline(cin, authorName);

    cout << "Enter Number of Copies: ";
    cin >> numberOfCopies;

    cout << "Enter Price of One Book: ";
    cin >> price;
}

void LibraryBook::displayDetails() {
    cout << "\nBook ID: " << bookId;
    cout << "\nBook Title: " << bookTitle;
    cout << "\nAuthor Name: " << authorName;
    cout << "\nNumber of Copies: " << numberOfCopies;
    cout << "\nPrice: Rs. " << price << endl;
}

float LibraryBook::calculateValue() {
    return numberOfCopies * price;
}

void LibraryBook::showTitleLength() {
    cout << "Title Length: " << bookTitle.length() << endl;
}

void LibraryBook::updateCopies(int &copies) {
    numberOfCopies = copies;
}

float* LibraryBook::getPricePointer() {
    return &price;
}

int main() {
    // Array of objects for three books (parameterized constructor)
    LibraryBook books[3] = {
        LibraryBook(1, "Book One", "Author One", 1, 100.0),
        LibraryBook(2, "Book Two", "Author Two", 1, 150.0),
        LibraryBook(3, "Book Three", "Author Three", 1, 200.0)
    };

    cout << "===== LIBRARY BOOK MANAGEMENT SYSTEM =====\n";
    cout << "\nEnter details for three books:\n";

    for (int i = 0; i < 3; i++) {
        cout << "\nDetails of Book " << i + 1 << endl;
        books[i].acceptDetails();
    }

    cout << "\n===== BOOK DETAILS =====\n";
    float totalValue = 0;

    for (int i = 0; i < 3; i++) {
        cout << "\nBook " << i + 1 << ":";
        books[i].displayDetails();
        totalValue += books[i].calculateValue();
    }

    cout << "\nTotal value of all books: Rs. " << totalValue << endl;

    // Pointer to access the price of a selected book
    int selected;
    cout << "\nEnter book number to view its price using pointer (1-3): ";
    cin >> selected;

    if (selected >= 1 && selected <= 3) {
        float *pricePointer = books[selected - 1].getPricePointer();
        cout << "Price using pointer: Rs. " << *pricePointer << endl;
    } else {
        cout << "Invalid book number.\n";
    }

    // Reference parameter to update the number of copies
    int newCopies;
    cout << "\nEnter book number to update copies (1-3): ";
    cin >> selected;

    if (selected >= 1 && selected <= 3) {
        cout << "Enter new number of copies: ";
        cin >> newCopies;
        books[selected - 1].updateCopies(newCopies);
        cout << "Updated book details:";
        books[selected - 1].displayDetails();
    } else {
        cout << "Invalid book number.\n";
    }

    // String function to display the length of a title
    cout << "\n===== TITLE LENGTH =====\n";
    for (int i = 0; i < 3; i++) {
        cout << books[i].bookTitle; // title length is displayed by member function below
        books[i].showTitleLength();
    }

    // Demonstrating the copy constructor
    LibraryBook copiedBook(books[0]);
    cout << "\n===== COPIED BOOK (COPY CONSTRUCTOR) =====";
    copiedBook.displayDetails();

    cout << "\nTotal number of book records/objects created: "
         << LibraryBook::getTotalRecords() << endl;

    return 0;
}
