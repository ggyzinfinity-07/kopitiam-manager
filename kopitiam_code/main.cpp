#include "game.hpp"
#include "tracker.hpp"
#include "restaurant.hpp"

//clang++ main.cpp main_menu.cpp restaurant_cli.cpp restaurant_operation.cpp restaurant_player.cpp restaurant_restock.cpp restaurant_setup.cpp shared_cli.cpp tracker_cli.cpp tracker_setup.cpp tracker_system.cpp tracker_input.cpp -std=c++20 -o test -l splashkit -Wall

//ALI, AH KAU DAN MUTHU KOPITIAM
//-RESTAURANT RUSH
//-REAL LIFE GROCERY TRACKER 
//Aim to bring Malaysian food recipe into real life :3


int main()
{
    game_data kopitiam;
    tracker_data tracker;
    load_stock(tracker);
    kopitiam.mode = MAIN_MENU;
    open_window("Kopitiam", WINDOW_WIDTH, WINDOW_HEIGHT);
    clear_screen(COLOR_BLACK);
    kopitiam_restaurant(kopitiam);
    
    while(!quit_requested())
    {
        process_events();
       

        switch(kopitiam.mode)
        {
            case MAIN_MENU:
                draw_main_menu(kopitiam);
                break;
            case SHOP:
                draw_ingredient_restock(kopitiam);
                draw_return_menu(kopitiam);
                break;
            case RESTAURANT:
                draw_overall_restaurant(kopitiam);
                draw_return_menu(kopitiam);
                break;
            case SALES_SUMAMRY:
                draw_sales_summary(kopitiam);
                draw_return_menu(kopitiam);
                break;
            case TRACKER:
                draw_tracker(tracker);
                draw_return_menu(kopitiam);
                break;
            default:
                break;

        }
        if(kopitiam.mode == QUIT_GAME)
        {
            break;
        }
        
        
        refresh_screen();
    }
    save_stock(tracker);   
   
}
