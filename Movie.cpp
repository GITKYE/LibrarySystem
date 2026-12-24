#include "Movie.h"
#include <iostream>

Movie::Movie(ItemID ID, Title title, float duration, std::string director, Quantity quantityLeft) :
    LibraryItem(ID, title, quantityLeft, 14), 
    Duration(duration), Director(director) {}

void Movie::DisplayItem() {
        std::cout << "\n=========================\n" <<
        Is << "title: " << title << "\n" << "quantity: " << quantityLeft << "\n" << "Director: " << Director << "Duration: " << Duration
                  << "\n=========================\n";
    }