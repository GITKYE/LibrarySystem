#include "Book.h"
#include <iostream>
#include <utility>
#include "Types.h"

Book::Book(ItemID itemID, Title title, std::string author, Quantity quantityLeft) : 
LibraryItem(itemID, title, quantityLeft, 14), Author(std::move(author)) {}

std::string Book::WhatAmI() {return "Book";}
void Book::DisplayItem() { 
    std::cout << "\n=========================\n" <<
        Is << "title: " << title << "\n" << "quantity: " << quantityLeft << "\n" << "Author: " << Author
                  << "\n=========================\n";
}