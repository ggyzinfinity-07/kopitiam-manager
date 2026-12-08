#ifndef TRACKER_HPP
#define TRACKER_HPP

#include "splashkit.h"
#include "splashkit-arrays.h"
#include "game.hpp"

//Objects for grocery tracker
struct date_data
{
    int day;
    int month;
    int year;
};

struct grocery_data
{
    string name;
    int quantity;
    double price;
    date_data expiry_date;
    bool expired;
    bool valid;
    
    
};

struct tracker_data
{
    dynamic_array<grocery_data> groceries;
    string error_message;
    dynamic_array<grocery_data> listed_groceries;
};

date_data current_date();
void save_stock(tracker_data &tracker);
void load_stock(tracker_data &tracker);
void new_grocery(tracker_data &tracker);

void is_expired(tracker_data &tracker);
void remove_grocery(tracker_data &tracker);
void reduce_grocery_quantity(tracker_data &tracker);
void day_to_expired(tracker_data &tracker);
void draw_tracker(tracker_data &tracker);





















#endif