#include "splashkit.h"
#include "game.hpp"

//conditional button (enabled when condition is meet)
bool point_in_box (double mouse_x, double mouse_y, double x, double y, double width, double height)
{
    return mouse_x >= x && mouse_x <= x+width && mouse_y >= y && mouse_y <= y+height;
}

bool do_button(const string &label, double x, double y, double width, double height, bool enabled, color base)
{
    bool hover = point_in_box(mouse_x(), mouse_y(), x, y, width, height);

    fill_rectangle(base, x, y, width, height);
    draw_rectangle(COLOR_BLACK, x, y, width, height);
    draw_text(label, COLOR_BLACK, x+5, y+5);

    return enabled && hover && mouse_clicked(LEFT_BUTTON);
}

//Allow player to return to main menu page
void draw_return_menu(game_data &kopitiam)
{
    if(kopitiam.mode != MAIN_MENU)
    {
        if(do_button("Back", 910, 10, 80, 20, true, COLOR_AZURE))
        {
            kopitiam.mode = MAIN_MENU;
        }
    }
    
}