#pragma once
#include "Types.h"
#include <string>

class LibraryItem {

    protected:
    ItemID ID;
    Title title;
    DaysTillReturn daysTillReturn;

    public : 
    LibraryItem (ItemID itemID, Title title, Quantity quantityLeft, DaysTillReturn daysTillReturn);
    
    virtual ~LibraryItem() = default;

    Quantity quantityLeft;

    ItemID getItem() const { return ID; };
    Title getTitle() const { return title; };
    Quantity isAvailable() const { return quantityLeft > 0; };

    void addStock(int quantity);
    virtual std::string extraDetails();
    virtual void DisplayItem();
    virtual std::string WhatAmI();


};