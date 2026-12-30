#include <iostream>
#include <string>
using namespace std;

class LibraryBook
{
private:
    int bookId;
    string bookTitle;
    string authorName;
    int numberOfCopies;
    float price;

    static int totalRecords;

public:

    // Default constructor
    LibraryBook()
    {
        bookId = 0;
        bookTitle = "";
        authorName = "";
        numberOfCopies = 0;
        price = 0;
        totalRecords++;
    }

    // Parameterized constructor
    LibraryBook(int id, string title, string author, int copies, float p)
    {
        bookId = id;
        bookTitle = title;
        authorName = author;
        numberOfCopies = copies;
        price = p;
        totalRecords++;
    }

    // Copy constructor
    LibraryBook(const LibraryBook &b)
    {
        bookId = b.bookId;
        bookTitle = b.bookTitle;
        authorName = b.authorName;
        numberOfCopies = b.numberOfCopies;
        price = b.price;
        totalRecords++;
    }

    void acceptDetails();
    void displayDetails();
    float calculateValue();
    void showPriceUsingPointer();
    void updateCopies(int &copies);
    void showTitleLength();

    static int getTotalRecords()
    {
        return totalRecords;
    }
};

// Definition of static data member
int LibraryBook::totalRecords = 0;

// Accept book details
void LibraryBook::acceptDetails()
{
    cout << "Enter Book ID: ";
    cin >> bookId;
    cin.ignore();

    cout << "Enter Book Title: ";
    getline(cin, bookTitle);

    cout << "Enter Author Name: ";
    getline(cin, authorName);

    cout << "Enter Number of Copies: ";
    cin >> numberOfCopies;

    cout << "Enter Price: ";
    cin >> price;
}

// Display book details
void LibraryBook::displayDetails()
{
    cout << "\nBook ID: " << bookId;
    cout << "\nBook Title: " << bookTitle;
    cout << "\nAuthor Name: " << authorName;
    cout << "\nNumber of Copies: " << numberOfCopies;
    cout << "\nPrice: Rs. " << price << endl;
}

// Calculate total value of a book
float LibraryBook::calculateValue()
{
    return numberOfCopies * price;
}

// Access price using pointer
void LibraryBook::showPriceUsingPointer()
{
    float *ptr;
    ptr = &price;

    cout << "Price using pointer: Rs. " << *ptr << endl;
}

// Update copies using reference
void LibraryBook::updateCopies(int &copies)
{
    numberOfCopies = copies;
}

// Display title length
void LibraryBook::showTitleLength()
{
    cout << "Title Length: " << bookTitle.length() << endl;
}

int main()
{
    // Array of three book objects
    LibraryBook books[3] = {
        LibraryBook(1, "Book One", "Author One", 1, 100),
        LibraryBook(2, "Book Two", "Author Two", 1, 150),
        LibraryBook(3, "Book Three", "Author Three", 1, 200)
    };

    int i;
    float totalValue = 0;

    cout << "===== LIBRARY BOOK MANAGEMENT SYSTEM =====\n";

    // Accept details of three books
    for (i = 0; i < 3; i++)
    {
        cout << "\nEnter details of Book " << i + 1 << endl;
        books[i].acceptDetails();
    }

    // Display all book details
    cout << "\n===== BOOK DETAILS =====\n";

    for (i = 0; i < 3; i++)
    {
        books[i].displayDetails();

        totalValue = totalValue + books[i].calculateValue();
    }

    cout << "\nTotal value of all books: Rs. "
         << totalValue << endl;

    // Display price using pointer
    int selected;

    cout << "\nEnter book number to view price (1-3): ";
    cin >> selected;

    if (selected >= 1 && selected <= 3)
    {
        books[selected - 1].showPriceUsingPointer();
    }
    else
    {
        cout << "Invalid book number.\n";
    }

    // Update number of copies using reference
    int newCopies;

    cout << "\nEnter book number to update copies (1-3): ";
    cin >> selected;

    if (selected >= 1 && selected <= 3)
    {
        cout << "Enter new number of copies: ";
        cin >> newCopies;

        books[selected - 1].updateCopies(newCopies);

        cout << "\nUpdated book details:";
        books[selected - 1].displayDetails();
    }
    else
    {
        cout << "Invalid book number.\n";
    }

    // Display title length
    cout << "\n===== TITLE LENGTH =====\n";

    for (i = 0; i < 3; i++)
    {
        cout << "Book " << i + 1 << ": ";
        books[i].showTitleLength();
    }

    // Demonstrate copy constructor
    LibraryBook copiedBook(books[0]);

    cout << "\n===== COPIED BOOK =====";
    copiedBook.displayDetails();

    // Display total records
    cout << "\nTotal number of records: "
         << LibraryBook::getTotalRecords() << endl;

    return 0;
}
