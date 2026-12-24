#pragma once
#include <unordered_map>
#include <vector>
#include <memory>
#include "Book.h"
#include "Movie.h"

using Stock = std::vector<std::unique_ptr<LibraryItem>>;

class Library {

    private:
    Stock stock;
    std::unordered_map<std::string, std::vector<ItemID>> borrowedItems;
    public:

    void addBook(Book book);
    void addMovie(Movie movie);
    void addItem(std::unique_ptr<LibraryItem> item);
    void viewLibrary();
    bool findItem(std::string title, std::string extra);

    void borrowItem();
    void returnItem();
    void search();
        
    };