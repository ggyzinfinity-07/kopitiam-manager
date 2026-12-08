#include "game.hpp"
#include "restaurant.hpp"

//Instruction drawn in restock page
void draw_instruction()
{
    double x = 600;
    draw_text("Press E to interact with customer", COLOR_BLACK, x, 160);
    draw_text("Move character using WASD key", COLOR_BLACK, x, 180);
    draw_text("Recipe:", COLOR_BLACK, x,230 );
    draw_text("Nasi lemak: rice chicken egg sambal", COLOR_BLACK, x, 250);
    draw_text("Kaya Toast: bread egg", COLOR_BLACK, x, 270);
    draw_text("Prawn noodle: noodle prawn sambal", COLOR_BLACK, x, 290);
    draw_text("Wantan mee: noodle chicken", COLOR_BLACK, x, 310);

}

void restock_status(double x, double y, double width, double height, bool enabled)
{
    fill_rectangle(enabled?COLOR_LIGHT_GREEN:COLOR_ORANGE_RED, x, y ,width, height);
    draw_rectangle(COLOR_BLACK, x, y , width, height);
    draw_text(enabled?"Ready" : "Not ready", COLOR_BLACK, x, y + 5);
}

//Ingredient Restock page
void draw_ingredient_restock(game_data &kopitiam)
{
    
    clear_screen(COLOR_BURLY_WOOD);
    draw_text("- GROCERY -", COLOR_BLACK, 480, 100);
    string label = "$ " + to_string(kopitiam.money);
    draw_text(label, COLOR_BLACK, 20, 20);

    double x_bmp = 100;
    double y_bmp = 150;
    for (int i =0; i < INGREDIENT_COUNT; i++)
    {
        bool ready = false;
        draw_bitmap(kopitiam.ingredients[i].bmp, x_bmp, y_bmp);
        string text = kopitiam.ingredients[i].name + " (" + to_string(kopitiam.ingredients[i].stock) + ")";
        draw_text(text, COLOR_BLACK, 200, y_bmp + 20);
        text = "$ " + to_string(kopitiam.ingredients[i].price*4);
        if(do_button(text ,300, y_bmp + 10, 80, 20, true, COLOR_LIME_GREEN))
        {
            kopitiam.ingredients[i].stock += 4;
            kopitiam.money -= (kopitiam.ingredients[i].price)*4;
        }
        if (kopitiam.ingredients[i].stock >= 8)
        {
            ready = true;
        }
        restock_status(420, y_bmp + 10, 80, 20, ready);
        y_bmp += 60;
    }

    bool enabled = prepare_restaurant(kopitiam);
    if(do_button("Play", 800, 520, 80, 20, enabled, COLOR_SKY_BLUE))
    {
        kopitiam.mode = RESTAURANT;
        kopitiam.restaurant.player = initiate_player();
        start_restaurant(kopitiam.restaurant);
    }

    draw_instruction();

    draw_text("Buy Power", COLOR_BLACK, 600, 370);
    bool power_enabled1 = kopitiam.money >= 50 && prepare_restaurant(kopitiam);
    if(do_button("Single key power  $50", 600, 400, 200, 20, power_enabled1, COLOR_AQUAMARINE))
    {
        kopitiam.restaurant.single_key_power = true;
        kopitiam.money -= 50;
    }
    restock_status(820, 400, 80, 20, kopitiam.restaurant.single_key_power);

    bool power_enabled2 = kopitiam.money >= 30 && prepare_restaurant(kopitiam);
    if(do_button("Double earning  $30", 600, 440, 200, 20, power_enabled2, COLOR_LIGHT_GOLDENROD_YELLOW))
    {
        kopitiam.restaurant.double_earning = true;
        kopitiam.money -= 30;
    }
    restock_status(820, 440, 80, 20, kopitiam.restaurant.double_earning);

    bool power_enabled3 = kopitiam.money >= 10 && prepare_restaurant(kopitiam);
    if(do_button("Speed up  $10", 600, 480, 200, 20, power_enabled3, COLOR_ORANGE))
    {
        kopitiam.restaurant.speedup = true;
        kopitiam.money -= 10;
    }
    restock_status(820, 480, 80, 20, kopitiam.restaurant.speedup);

    

}
