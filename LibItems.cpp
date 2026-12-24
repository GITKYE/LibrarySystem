#include <string>
#include "LibItems.h"
#include <iostream>


//constructor
LibraryItem::LibraryItem(ItemID itemID, Title title, Quantity quantityLeft, DaysTillReturn daysTillReturn) 
: ID(itemID), title(title), quantityLeft(quantityLeft), daysTillReturn(daysTillReturn) {}

//getters
std::string LibraryItem::extraDetails() { return ""; }

void LibraryItem::addStock(int quantity){
    quantityLeft += quantity;
}
void LibraryItem::DisplayItem() {
    std::cout << "title: " << title << "\n" << "quantity: " << quantityLeft << "\n";
}
std::string LibraryItem::WhatAmI() {
    std::string iAm = "LibraryItem";
    return iAm;
}
