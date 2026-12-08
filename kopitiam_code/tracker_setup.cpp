#include "tracker.hpp"
#include <ctime>
#include <fstream>

//============================================================================
// AI-ASSISTED SECTION
// This section was generated with AI assistance.
// To extract current date
date_data current_date()
{
    time_t now = time(nullptr);  //retrieve current time
    tm* today_pointer = localtime(&now); //convert time into local date
    tm today = *today_pointer; //deference
    date_data date_now;
    date_now.day = today.tm_mday;
    date_now.month = today.tm_mon + 1; //tm month (0-11)
    date_now.year = today.tm_year + 1900; //year since 1900

    return date_now;
}
//=============================================================================

void save_stock(tracker_data &tracker)
{
    std::ofstream file("stock.txt");

    for(int i = 0; i < length(tracker.groceries); i++)
    {
        file << tracker.groceries[i].name << "\n";
        file << tracker.groceries[i].quantity << "\n";
        file << tracker.groceries[i].price << "\n";
        file << tracker.groceries[i].expiry_date.day << "\n";
        file << tracker.groceries[i].expiry_date.month << "\n";
        file << tracker.groceries[i].expiry_date.year << "\n";
        file << tracker.groceries[i].expired << "\n";
        file << tracker.groceries[i].valid << "\n"; 

    }
    file.close();
}

void load_stock(tracker_data &tracker)
{
    std:: ifstream file("stock.txt");
    string name;
    int quantity;
    double price;
    date_data expiry_date;
    bool expired;
    bool valid;

    while(std::getline(file, name))
    {
        file >> quantity;
        file >> price;
        file >> expiry_date.day;
        file >> expiry_date.month;
        file >> expiry_date.year;
        file >> expired;
        file >> valid;
        file.ignore();

        grocery_data prev_grocery;
        prev_grocery.name = name;
        prev_grocery.quantity = quantity;
        prev_grocery.price = price;
        prev_grocery.expiry_date.day = expiry_date.day;
        prev_grocery.expiry_date.month = expiry_date.month;
        prev_grocery.expiry_date.year = expiry_date.year;
        prev_grocery.expired = expired;
        prev_grocery.valid = valid;
        add(tracker.groceries, prev_grocery);

    }
    file.close();
}
