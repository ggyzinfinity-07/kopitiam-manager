#include "game.hpp"
#include "restaurant.hpp"

//Main menu page
void draw_main_menu(game_data &kopitiam)
{
    load_bitmap("main_menu", "main_menu.png");
    draw_bitmap("main_menu", 0,0);
    fill_rectangle(COLOR_BURLY_WOOD, 450, 150, 100, 50); 
    draw_text("KOPITIAM", COLOR_BLACK,470,170);
    
    if(do_button("Restaurant Rush", 425,230, 150, 30, true, COLOR_ORANGE))
    {
        if (!prepare_restaurant(kopitiam))
        {
            kopitiam.mode = SHOP;
        }
        else
        {
            kopitiam.restaurant.player = initiate_player();
            start_restaurant(kopitiam.restaurant);
            kopitiam.mode = RESTAURANT;
        }
        
    }

    if(do_button("Grocery Tracker", 425,300, 150, 30, true, COLOR_GREEN_YELLOW))
    {
        kopitiam.mode = TRACKER;
    }

    if(do_button("      Store", 425, 370, 150, 30, true, COLOR_LIGHT_PINK))
    {
        kopitiam.mode = SHOP;
        
    }

    if(do_button("      Quit", 425, 440, 150, 30, true, COLOR_SKY_BLUE))
    {
        kopitiam.mode = QUIT_GAME;
    }
    



}