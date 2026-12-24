#include <iostream>
#include <vector>
#include <string>
#include <utility>
#include <memory>
#include <unordered_map>
#include <algorithm>
#include "Types.h"
#include "LibItems.h"
#include "Book.h"
#include "Movie.h"
#include "Library.h"

ItemID GlobalID = 0;

void createBook(ItemID& id, Library& library) {

    std::string title;
    std::string author;

    std::cout << "What is the title :";
    std::getline(std::cin >> std::ws, title); // use getline() so that cin can read multiple words instead of one
    std::cout << "\n" << "Who is the author :";
    std::getline(std::cin >> std::ws, author);

    if (library.findItem(title, author)) {
        std::cout << "Stock has been updated, thank you! \n";
        return;
    }

    id++;
    library.addItem(std::make_unique<Book>(id, title, author, 1));

    std::cout << "Book has been added, Thank you!" << "\n";
    
}

void createMovie(ItemID& id, Library& library) {

    std::string title;
    std::string director;
    std::string duration_s;

    std::cout << "Name Of Movie: ";
    std::getline(std::cin >> std::ws, title);
    std::cout << "Name Of Director: ";
    std::getline(std::cin >> std::ws, director);
    std::cout << "\n" << "Duration Of Movie (in minutes): ";
    std::getline(std::cin >> std::ws, duration_s);
    float duration = std::stoi(duration_s);

    if (library.findItem(title, director)) {
        std::cout << "stock has been updated" << "\n";
        return;
    }
    id++;

    Movie movie(id, title, duration, director, 1);
    library.addItem(std::make_unique<Movie>(id, title, duration, director, 1));

    std::cout << "Movie has been added, Thank you!" << "\n";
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
        if (std::cin.fail()) {
                std::cout << "Invalid input, try again. \n";
                std::cin.clear();
                std::cin.ignore(10000, '\n');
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