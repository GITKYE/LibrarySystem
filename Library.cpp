#include "Library.h"
#include <iostream>
#include <algorithm>
#include <utility>
#include <string>

void Library::addBook(Book book) {
    stock.push_back(std::make_unique<Book>(book));
}
void Library::addMovie(Movie movie) {
    stock.push_back(std::make_unique<Movie>(movie));
}
void Library::addItem(std::unique_ptr<LibraryItem> item){
    stock.push_back(std::move(item));
}
void Library::viewLibrary() {
    for (const auto& item : stock){
        item->DisplayItem();
    }
}
bool Library::findItem(std::string title, std::string extra) {
    for (const auto& itm : stock) {
        if (itm->getTitle() == title && itm->extraDetails() == extra) {
            itm->addStock(1);
            return true;
        }
    }
    return false;
}
    
void Library::borrowItem() {

    std::string type;
    std::string name;
    std::string item;
    std::string title;

    std::cout << "What is your name: \n";
    std::getline(std::cin >> std::ws, name);
    std::cout << "Are you looking for a Book or Movie: \n";
    std::getline(std::cin >> std::ws, item);
    
    if ( item == "Book") {
        std::cout << "What is the title of the Book: \n";
        std::getline(std::cin >> std::ws, title);
    }
    else if (item == "Movie") {
        std::cout << "What is the title of the Movie: \n";
        std::getline(std::cin >> std::ws, title);
    }
    else { std::cout << "invalid item \n"; return;}

    for (auto& itm : stock) {
        if (itm->getTitle() == title && item == "Book" && itm->isAvailable() && itm->WhatAmI() == "Book") {
                borrowedItems[name].push_back(itm->getItem());
                std::cout << "Your all set! \n";
                itm->quantityLeft --;
                return;
                }
        else if (itm->getTitle() == title && item == "Movie" && itm->isAvailable() && itm->WhatAmI() == "Movie") {
                borrowedItems[name].push_back(itm->getItem());
                std::cout << "Your all set! \n";
                itm->quantityLeft --;
                return;
                }
            }
        std::cout << "Hmm it looks like we are out of stock for that item \n";
    }

void Library::returnItem() {

    std::string name;
    std::string itm;
    std::string title;

    std::cout << "What is your name: \n";
    std::getline(std::cin >> std::ws, name);
    std::cout << "Are you returning a Book or Movie: \n";
    std::getline(std::cin >> std::ws, itm);
    std::cout << "What is the title: \n";
    std::getline(std::cin >> std::ws, title);

    // find the person in borrowedItems, find the book/movie, remove it from their list, increase stock by 1
    for (auto& item : stock) {
        if (item->getTitle() == title && item->WhatAmI() == itm) {
            auto& items = borrowedItems[name];
            auto it = std::find(items.begin(), items.end(), item->getItem());
            
            if (it != items.end()) {
                items.erase(it);
                item->addStock(1);
                std::cout << "The return has been processed, thank you! \n";
                return;
            }
            
        }
    }
    std::cout << "it looks like you have not borrowed this item \n";
}

void Library::search() {

    std::cout << "What are you searching for" << "\n";
    std::string title;
    std::getline(std::cin >>std::ws, title);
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