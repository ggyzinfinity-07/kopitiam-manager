#include "tracker.hpp"
#include "game.hpp"
#include <format>

//Draw structure of gricery tracker
void draw_header()
{
    double y = 120;
    draw_text("Name", COLOR_BLACK, 30, y);
    draw_text("Quantity", COLOR_BLACK, 200, y);
    draw_text("Price ($)", COLOR_BLACK, 400, y);
    draw_text("Expiry date", COLOR_BLACK, 600, y );
}

void draw_groceries_data(tracker_data &tracker)
{
    double x_name = 30;
    double x_quantity = 200;
    double x_price = 400;
    double x_expiry = 600;
    double y = 150;
    for(int i =0; i < length(tracker.groceries); i++)
    {
        grocery_data grocery = tracker.groceries[i];
        draw_text(grocery.name, COLOR_BLACK, x_name, y);
        draw_text(to_string(grocery.quantity), COLOR_BLACK, x_quantity, y);
        string text = std::format("{:.2f}", grocery.price);
        draw_text(text, COLOR_BLACK, x_price, y);
        text = (to_string(grocery.expiry_date.day) + "/" +
                        to_string(grocery.expiry_date.month) + "/" +
                        to_string(grocery.expiry_date.year));
        draw_text(text, COLOR_BLACK, x_expiry, y);
        y += 30;
    }
}

void draw_expiry_reminder(tracker_data &tracker)
{
    day_to_expired(tracker);
    fill_rectangle(COLOR_LIGHT_PINK, 500, 400, 400, 180);
    draw_text("Groceries expired in 10 days: ", COLOR_RED, 510, 405);
    date_data today = current_date();
    double x = 510;
    double y = 430;
    for(int i =0; i <length(tracker.listed_groceries); i++)
    {
        grocery_data &grocery = tracker.listed_groceries[i];
        int day_to_expire = grocery.expiry_date.day - today.day;
        string text = grocery.name + " : " + to_string(day_to_expire) + " more days to expire";
        draw_text(text, COLOR_DARK_RED, x, y);
        y += 20;
    }
}

//draw overall gorcery tracker
void draw_tracker(tracker_data &tracker)
{
    clear_screen(COLOR_BURLY_WOOD);
    draw_text("GROCERY TRACKER", COLOR_BLACK, 400, 50);
    draw_header();
    draw_groceries_data(tracker);
    reduce_grocery_quantity(tracker);
    draw_expiry_reminder(tracker);
    remove_grocery(tracker);
    
    is_expired(tracker);
    
    double x = 800;
    double y = 140;
    for(int i =0; i <length(tracker.groceries); i++)
    {
        grocery_data grocery = tracker.groceries[i];
        fill_rectangle(grocery.expired?COLOR_RED:COLOR_LIGHT_GREEN, x, y, 100, 20);
        draw_text(grocery.expired?"Expired!":"Not expired", COLOR_BLACK, x+2, y+5);
        y+= 30;
    }
    

    if(do_button("Add grocery" , 150, 500, 100, 30, true, COLOR_LIME_GREEN))
    {
        new_grocery(tracker);
    }
    
    if(tracker.error_message != "")
    {
        draw_text(tracker.error_message, COLOR_RED, 20, 420);
    }
    
}