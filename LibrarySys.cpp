#include <iostream>
#include <vector>
#include <string>
#include <cstdint>
#include <utility>
#include <memory>


using ItemID = uint64_t;
using MemberID = uint64_t;
using Quantity = uint32_t;
using DaysTillReturn = uint16_t;
using BorrowedItems = std::vector<ItemID>;
using Title = std::string;

ItemID GlobalID = 0;


class LibraryItem {

    protected:
    ItemID ID;
    Title title;
    Quantity quantityLeft;
    DaysTillReturn daysTillReturn;

    public:
    //constructor
    LibraryItem (ItemID itemID, Title title, Quantity quantityLeft, DaysTillReturn daysTillReturn) 
    : ID(itemID), title(title), quantityLeft(quantityLeft), daysTillReturn(daysTillReturn) {}

    //destructor
    virtual ~LibraryItem() = default;

    //getters
    ItemID getItem() const { return ID; };
    Title getTitle() const { return title; };
    Quantity isAvailable() const { return quantityLeft > 0; };
    virtual std::string extraDetails() { return ""; }

    void addStock(int quantity){
        quantityLeft += quantity;
    }
    virtual void DisplayItem() {
        std::cout << "title: " << title << "\n" << "quantity: " << quantityLeft << "\n";
    }
};

using Stock = std::vector<std::unique_ptr<LibraryItem>>;

class Book : public LibraryItem {

    private:
    std::string Author;

    public:
    Book(ItemID itemID, Title title, std::string author, Quantity quantityLeft) :
    LibraryItem(itemID, std::move(title), quantityLeft, 14), 
    Author(std::move(author)) {}

    std::string getAuthor() const { return Author; }

    std::string extraDetails() override { return Author; }
    void DisplayItem() override {
        std::cout << "\n=========================\n"
        "title: " << title << "\n" << "quantity: " << quantityLeft << "\n" << "Author: " << Author
                  << "\n=========================\n";
    }
};

class Movie : public LibraryItem {

    private:
    float Duration;
    std::string Director;

    public:
    Movie(ItemID ID, Title title, float duration, std::string director, Quantity quantityLeft) :
    LibraryItem(ID, std::move(title), quantityLeft, 14), 
    Duration(duration), Director(director) {}

    float getDuration() { return Duration; }

    std::string extraDetails() override { return Director; }

    void DisplayItem() override {
        std::cout << "\n=========================\n"
        "title: " << title << "\n" << "quantity: " << quantityLeft << "\n" << "Director: " << Director << "Duration: " << Duration
                  << "\n=========================\n";
    }
};

class Library {

    public:
    Stock stock;

    void addBook(Book book) {
        stock.push_back(std::make_unique<Book>(book));
    };
    void addMovie(Movie movie) {
        stock.push_back(std::make_unique<Movie>(movie));
    };
};

using namespace std;

void createBook(ItemID& id, Library& library) {

    string title;
    string author;
    bool check = false;
    int quantityLeft = 1;

    cout << "What is the title :";
    getline(cin >> ws, title); // use getline() so that cin can read multiple words instead of one
    cout << "\n" << "Who is the author :";
    getline(cin >> ws, author);

    for (auto& item : library.stock) { // needs to take reference because 'stock' contains a vector on unique pointers which cant be copied
        if (item->getTitle() == title) { // book already exists in library
            item->addStock(1);
            check = true;
            cout << "Updated Stock";
            break;
        }
    }
    if (check) {
        return;
    }

    id++;
    Book book(id, title, author, quantityLeft);
    library.addBook(book);

    cout << "Book has been added, Thank you!" << "\n";
    
}

void createMovie(ItemID& id, Library library) {

    string title;
    string director;
    string duration_s;
    bool check = false;

    cout << "Name Of Movie: ";
    getline(cin >> ws, title);
    cout << "\n" << "Duration Of Movie (in minutes): ";
    getline(cin >> ws, duration_s);
    float duration = std::stoi(duration_s);

    for (auto &item : library.stock) {
        if (item->getTitle() == title) {
            check = true;
            item->addStock(1);
            cout << "stock has been updated" << "\n";
            break;
        }

    }
    if (check) {
        return;
    }
    id++;

    Movie movie(id, title, duration, director, 1);
    library.addMovie(movie);

    cout << "Book has been added, Thank you!" << "\n";
}   

void ViewLibrary(Library &library) {

    for (const auto& item : library.stock) {
        item->DisplayItem();
    }
};

void displayMenu() {

    std::cout << "\n=========================\n";
    std::cout << "      LIBRARY SYSTEM\n";
    std::cout << "=========================\n";
    std::cout << "1. View library stock\n";
    std::cout << "2. Add a book\n";
    std::cout << "3. Add a movie\n";
    std::cout << "4. Borrow an item\n";
    std::cout << "5. Return an item\n";
    std::cout << "6. Search library\n";
    std::cout << "7. Exit\n";
    std::cout << "\nSelect an option: ";

}

int main() {

    Library library;

    while (true) {

        displayMenu();

        int choice;
        std::cin >> choice;

        switch (choice)
        {
        case 1:
            ViewLibrary(library);
            break;
        case 2:
            createBook(GlobalID, library);
            break;
        case 3:
            createMovie(GlobalID, library);
            break;
        case 4:
            /* code */
            break;
        case 5:
            /* code */
            break;
        
        default:
            return 0;
            break;
        }
    }
    return 0;
}