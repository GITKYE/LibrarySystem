#include <iostream>
#include <vector>
#include <string>
#include <cstdint>
#include <utility>
#include <memory>
#include <unordered_map>
#include <algorithm>


using ItemID = uint64_t;
using MemberID = std::string;
using Quantity = uint32_t;
using DaysTillReturn = uint16_t;
using Title = std::string;
using namespace std;

ItemID GlobalID = 0;


class LibraryItem {

    protected:
    ItemID ID;
    Title title;
    DaysTillReturn daysTillReturn;

    public:

    Quantity quantityLeft;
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
    virtual string WhatAmI() {
        string iAm = "LibraryItem";
        return iAm;
    }

    // could create a virtual function whatAmI() that returns either "book" or "movie" depending on the class to be able to check the type of a pointer this way instead of a dynamic cast
};

using Stock = std::vector<std::unique_ptr<LibraryItem>>;

class Book : public LibraryItem {

    private:
    std::string Is = "Book";
    std::string Author;

    public:
    Book(ItemID itemID, Title title, std::string author, Quantity quantityLeft) :
    LibraryItem(itemID, std::move(title), quantityLeft, 14), 
    Author(std::move(author)) {}

    std::string getAuthor() const { return Author; }

    string WhatAmI() override {
        string iAm = "Book";
        return iAm;
    }
    std::string extraDetails() override { return Author; }
    void DisplayItem() override {
        std::cout << "\n=========================\n" <<
        Is << "title: " << title << "\n" << "quantity: " << quantityLeft << "\n" << "Author: " << Author
                  << "\n=========================\n";
    }
};

class Movie : public LibraryItem {

    private:
    std::string Is = "Movie";
    float Duration;
    std::string Director;

    public:
    Movie(ItemID ID, Title title, float duration, std::string director, Quantity quantityLeft) :
    LibraryItem(ID, std::move(title), quantityLeft, 14), 
    Duration(duration), Director(director) {}

    float getDuration() { return Duration; }

    std::string extraDetails() override { return Director; }

    string WhatAmI() override {
        string iAm = "Movie";
        return iAm;
    }
    void DisplayItem() override {
        std::cout << "\n=========================\n" <<
        Is << "title: " << title << "\n" << "quantity: " << quantityLeft << "\n" << "Director: " << Director << "Duration: " << Duration
                  << "\n=========================\n";
    }
};

class Library {

    private:
    Stock stock;
    std::unordered_map<string, std::vector<ItemID>> borrowedItems;
    public:

    void addBook(Book book) {
        stock.push_back(std::make_unique<Book>(book));
    };
    void addMovie(Movie movie) {
        stock.push_back(std::make_unique<Movie>(movie));
    };
    void addItem(std::unique_ptr<LibraryItem> item){
        stock.push_back(std::move(item));
    }
    void viewLibrary() {
        for (const auto& item : stock){
            item->DisplayItem();
        }
    }
    bool findItem(string title, string extra) {
        for (const auto& itm : stock) {
            if (itm->getTitle() == title && itm->extraDetails() == extra) {
                itm->addStock(1);
                return true;
            }
        }
        return false;
    }
    void borrowItem() {

        string type;
        string name;
        string item;
        string title;

        cout << "What is your name: \n";
        getline(cin >> ws, name);
        cout << "Are you looking for a Book or Movie: \n";
        getline(cin >> ws, item);
        
        if ( item == "Book") {
            cout << "What is the title of the Book: \n";
            getline(cin >> ws, title);
        }
        else if (item == "Movie") {
            cout << "What is the title of the Movie: \n";
            getline(cin >> ws, title);
        }
        else { cout << "invalid item \n"; return;}

        for (auto& itm : stock) {
            if (itm->getTitle() == title && item == "Book" && itm->isAvailable() && itm->WhatAmI() == "Book") {
                    borrowedItems[name].push_back(itm->getItem());
                    cout << "Your all set! \n";
                    itm->quantityLeft --;
                    return;
                    }
            else if (itm->getTitle() == title && item == "Movie" && itm->isAvailable() && itm->WhatAmI() == "Movie") {
                    borrowedItems[name].push_back(itm->getItem());
                    cout << "Your all set! \n";
                    itm->quantityLeft --;
                    return;
                    }
                }
            cout << "Hmm it looks like we are out of stock for that item \n";
        }

        void returnItem() {

            string name;
            string itm;
            string title;

            cout << "What is your name: \n";
            getline(cin >> ws, name);
            cout << "Are you returning a Book or Movie: \n";
            getline(cin >> ws, itm);
            cout << "What is the title: \n";
            getline(cin >> ws, title);

            // find the person in borrowedItems, find the book/movie, remove it from their list, increase stock by 1
            for (auto& item : stock) {
                if (item->getTitle() == title && item->WhatAmI() == itm) {
                    auto& items = borrowedItems[name];
                    auto it = std::find(items.begin(), items.end(), item->getItem());
                    
                    if (it != items.end()) {
                        items.erase(it);
                        item->addStock(1);
                        cout << "The return has been processed, thank you! \n";
                        return;
                    }
                    
                }
            }
            cout << "it looks like you have not borrowed this item \n";
        }
        void search() {

            std::cout << "What are you searching for" << "\n";
            std::string title;
            getline(std::cin >>ws, title);
            bool flag = true;

            for (auto &x : stock) {
                if (x->getTitle() == title) {
                    x->DisplayItem();
                    flag = false;
                }
            }
            if (flag) {
                std::cout << "It looks like we dont have that in stock!" << "\n";
            }
        }
        
    };

void createBook(ItemID& id, Library& library) {

    string title;
    string author;

    cout << "What is the title :";
    getline(cin >> ws, title); // use getline() so that cin can read multiple words instead of one
    cout << "\n" << "Who is the author :";
    getline(cin >> ws, author);

    if (library.findItem(title, author)) {
        cout << "Stock has been updated, thank you! \n";
        return;
    }

    id++;
    library.addItem(std::make_unique<Book>(id, title, author, 1));

    cout << "Book has been added, Thank you!" << "\n";
    
}

void createMovie(ItemID& id, Library& library) {

    string title;
    string director;
    string duration_s;

    cout << "Name Of Movie: ";
    getline(cin >> ws, title);
    cout << "Name Of Director: ";
    getline(cin >> ws, director);
    cout << "\n" << "Duration Of Movie (in minutes): ";
    getline(cin >> ws, duration_s);
    float duration = std::stoi(duration_s);

    if (library.findItem(title, director)) {
        cout << "stock has been updated" << "\n";
        return;
    }
    id++;

    Movie movie(id, title, duration, director, 1);
    library.addItem(std::make_unique<Movie>(id, title, duration, director, 1));

    cout << "Movie has been added, Thank you!" << "\n";
}   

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
        if (cin.fail()) {
                std::cout << "Invalid input, try again. \n";
                cin.clear();
                cin.ignore(10000, '\n');
                continue;
            }
        switch (choice)
        {
        case 1:
            library.viewLibrary();
            break;
        case 2:
            createBook(GlobalID, library);
            break;
        case 3:
            createMovie(GlobalID, library);
            break;
        case 4:
            library.borrowItem();
            break;
        case 5:
            library.returnItem();
            break;
        case 6:
            library.search();
            break;
        case 7:
            return 0;
            break;
        
        default:
            
            break;
        }
    }
    return 0;
}