#pragma once
#include "LibItems.h"

class Movie : public LibraryItem {

    private:
    std::string Is = "Movie";
    float Duration;
    std::string Director;

    public: 
    Movie(ItemID ID, Title title, float duration, std::string director, Quantity quantityLeft);

    float getDuration() { return Duration; }
    std::string extraDetails() override {return Director;}
    std::string WhatAmI() override {return "Movie";}

    void DisplayItem() override;

};