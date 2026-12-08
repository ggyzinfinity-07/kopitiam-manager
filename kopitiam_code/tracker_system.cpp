#include "tracker.hpp"
#include "game.hpp"

//check if the grocery has expired
void is_expired(tracker_data &tracker)
{
    date_data today = current_date();

    for(int i =0; i <length(tracker.groceries); i++)
    {
        grocery_data &grocery = tracker.groceries[i];
        grocery.expired = false;
        if(grocery.expiry_date.year < today.year)
        {
            grocery.expired = true;;
        }

        if(grocery.expiry_date.year == today.year && grocery.expiry_date.month < today.month)
        {
           grocery.expired = true;;
        }

        if(grocery.expiry_date.year == today.year && 
           grocery.expiry_date.month == today.month &&
           grocery.expiry_date.day < today.day)
        {
            grocery.expired = true;;
        }
    }
}

void remove_grocery(tracker_data &tracker)
{
    double x = 920;
    double y = 140;
    for(int i =0; i <length(tracker.groceries); i++)
    {
        grocery_data grocery = tracker.groceries[i];
        if (grocery.quantity == 0)
        {
            remove(tracker.groceries, i);
            continue;
        }
        if(do_button("Remove", x, y, 60, 20, true, COLOR_SKY_BLUE))
        {
            remove(tracker.groceries, i);
        }
        y += 30;
    }
}

void reduce_grocery_quantity(tracker_data &tracker)
{
    double x = 250;
    double y = 140;

    for (int i =0; i <length(tracker.groceries); i++)
    {
        grocery_data &grocery = tracker.groceries[i];
        bool enabled = grocery.quantity > 0;
        if(do_button("-", x, y, 20, 20, enabled, COLOR_LIGHT_PINK))
        {
            grocery.quantity --;
        }
        y += 30;
    }
}

void day_to_expired(tracker_data &tracker)
{
    clear(tracker.listed_groceries);
    date_data today = current_date();
    for (int i = 0; i < length(tracker.groceries); i++)
    {
        grocery_data &grocery = tracker.groceries[i];
        if(grocery.expiry_date.year == today.year && 
            grocery.expiry_date.month == today.month &&
            grocery.expiry_date.day - today.day < 10)
        {
            add(tracker.listed_groceries, grocery);
        }
    }
}