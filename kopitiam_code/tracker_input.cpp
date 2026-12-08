#include "tracker.hpp"
#include <ctime>

//=============================================================
// AI-ASSISTED SECTION
// This section was generated with AI assistance.
// Allow player to type on the window 
string get_user_input(string prompt)
{
    load_font("input", "arial.ttf");
    string user_input = "";
    rectangle input_box = rectangle_from(230, 400, 200, 30);
    start_reading_text(input_box);

    while(reading_text() && !quit_requested())
    {
        process_events();
        draw_text(prompt, COLOR_BLACK, 20, 410);
        fill_rectangle(COLOR_LIGHT_YELLOW, input_box);

        draw_collected_text(COLOR_BLACK, font_named("input"),18, option_defaults());

        refresh_screen();
    }

    if(!text_entry_cancelled())
    {
        user_input = text_input();
    }
    return user_input;
}
//===========================================================================================



//validate user input
int check_integer_input(string quantity)
{
    while(!is_integer(quantity))
    {
        fill_rectangle(COLOR_BURLY_WOOD, 20, 400, 200, 30);
        draw_text("Please enter number",COLOR_RED, 20, 420);
        quantity = get_user_input("Enter again:");
    }
    int num = to_integer(quantity);
    if(num < 0)
    {
        num = 0;
    }
    return num;
}

int check_day(string day)
{
    int num = check_integer_input(day);
    if(num < 1 || num > 31)
    {
        num = 0;
    }
    return num;
}

int check_month(string month)
{
    int num = check_integer_input(month);
    if(num < 1 || num > 12)
    {
        num = 0;
    }
    return num;
}

int check_year(string year)
{
    int num = check_integer_input(year);
    date_data now = current_date();
    if(num < now.year)
    {
        num = 0;
    }
    return num;
}


double check_double_input(string price)
{
    while(!is_double(price))
    {
        fill_rectangle(COLOR_BURLY_WOOD, 20, 400, 200, 30);
        draw_text("Please enter number",COLOR_RED, 20, 420);
        price = get_user_input("Enter again: ");
    }
    double num = to_double(price);
    if(num < 0)
    {
        num = 0;
    }
    return num;
}


//Add new grocery into tracker
void new_grocery(tracker_data &tracker)
{
    grocery_data grocery;
    grocery.valid = true;
    grocery.name = get_user_input("Enter name: ");
    if(grocery.name == "")
    {
        tracker.error_message = "Grocery name is required";
        return;
    }
    fill_rectangle(COLOR_BURLY_WOOD, 20, 400, 200, 30);

    string quantity = get_user_input("Enter quantity: ");
    if(quantity == "")
    {
        tracker.error_message = "Grocery quantity is required";
        return;
    } 
    grocery.quantity = check_integer_input(quantity);
    fill_rectangle(COLOR_BURLY_WOOD, 20, 400, 200, 30);

    string price = get_user_input("Enter price: ");
    if(price == "")
    {
        tracker.error_message = "Grocery price is required";
        return;
    } 
    grocery.price = check_double_input(price);
    fill_rectangle(COLOR_BURLY_WOOD, 20, 400, 200, 30);

    string date = get_user_input("Enter expiry day (DD): ");
    if(date == "")
    {
        tracker.error_message = "Grocery expiry day is required";
        return;
    } 
    grocery.expiry_date.day = check_day(date);
    fill_rectangle(COLOR_BURLY_WOOD, 20, 400, 200, 30);

    date = get_user_input("Enter expiry month (MM): ");
    if(date == "")
    {
        tracker.error_message = "Grocery expiry month is required";
        return;
    } 
    grocery.expiry_date.month = check_month(date);
    fill_rectangle(COLOR_BURLY_WOOD, 20, 400, 200, 30);

    date = get_user_input("Enter expiry year (YYYY):");
    if(date == "")
    {
        tracker.error_message = "Grocery expiry year is required";
        return;
    } 
    grocery.expiry_date.year = check_year(date);
    fill_rectangle(COLOR_BURLY_WOOD, 20, 400, 200, 30);


    if(grocery.quantity == 0 || grocery.expiry_date.day == 0 || grocery.expiry_date.month == 0 || grocery.expiry_date.year == 0)
    {
        grocery.valid = false;
    }

    if(grocery.valid)
    {
        add(tracker.groceries, grocery);
        tracker.error_message = "";
    }
    else
    {
        tracker.error_message = "Invalid data";
        
    }
   
    
    
}

