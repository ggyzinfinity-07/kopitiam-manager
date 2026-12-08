#ifndef GAME_HPP
#define GAME_HPP

#include "restaurant.hpp"
#include "splashkit.h"


const int WINDOW_WIDTH = 1000;
const int WINDOW_HEIGHT = 600;

enum game_mode
{
    MAIN_MENU,
    SHOP,
    RESTAURANT,
    SALES_SUMAMRY,
    TRACKER,
    QUIT_GAME
};


//Overall program data & setup
struct game_data
{
    game_mode mode;
    int money;
    fixed_array<ingredient_data, INGREDIENT_COUNT> ingredients;
    fixed_array<recipe_data, RECIPE_COUNT> recipes;
    restaurant_data restaurant;
};

bool do_button(const string &label, double x, double y, double width, double height, bool enabled, color base);

void draw_return_menu(game_data &kopitiam);
void draw_main_menu(game_data &kopitiam);







#endif



