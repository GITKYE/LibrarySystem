#include "LibItems.h"
#pragma once

class Book : public LibraryItem {

    private:
    std::string Is = "Book";
    std::string Author;

    public :
    Book(ItemID itemID, Title title, std::string author, Quantity quantityLeft);

    std::string getAuthor() const { return Author; }
    std::string extraDetails() override { return Author; }

    void DisplayItem() override;
    std::string WhatAmI() override;

};
