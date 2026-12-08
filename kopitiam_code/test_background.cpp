#include "splashkit.h"
//clang++ test_background.cpp -o background -l splashkit -Wall

int main()
{

    open_window("Background test", 1000, 600);
    clear_screen(COLOR_BLACK);

    load_bitmap("restaurant", "restaurant_background.jpeg");
    drawing_options scale_opts = option_scale_bmp(0.7,0.6);
    load_bitmap("kitchen", "kitchen.jpg");
    drawing_options scale_opts_kitchen = option_scale_bmp(0.7,0.70);
    

    while(!quit_requested())
    {
        process_events();
        draw_bitmap("restaurant",-190 ,-240, scale_opts);
        draw_bitmap("kitchen",560, -300, scale_opts_kitchen );

        fill_circle(COLOR_RED, 135, 400, 60);
        fill_circle(COLOR_RED, 135, 500, 60);
        fill_circle(COLOR_RED, 485, 400, 40);
        fill_circle(COLOR_RED, 565, 400, 40);
        fill_circle(COLOR_RED, 530, 500, 60);
        fill_circle(COLOR_RED, 570, 320, 60);
        fill_circle(COLOR_BLUE, 680, 320, 5); //size of resturant
        fill_circle(COLOR_BLUE, 340, 340, 5); //player initial location
        
        double x = 730;
        for (int i = 0; i < 4; i ++)
        {
            fill_rectangle(COLOR_WHITE, x, 150, 50, 50);
            x += 60;
        }
        refresh_screen();
    }
}