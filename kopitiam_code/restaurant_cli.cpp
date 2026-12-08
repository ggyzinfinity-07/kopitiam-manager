#include "restaurant.hpp"
#include "game.hpp"

//Create button for each ingredient in kitchen
void ingredient_button(game_data &kopitiam)
{
    pot_data &pot = kopitiam.restaurant.pot;
    double y = 260;
    for (int i =0; i < INGREDIENT_COUNT; i++)
    {
        string label = kopitiam.ingredients[i].name + " (" + to_string(kopitiam.ingredients[i].stock) + ") ";
        bool enabled = kopitiam.ingredients[i].stock > 0 && pot.count < MAX_POT;
        if(do_button(label, 700, y, 100, 20, enabled, COLOR_LIGHT_BLUE))
        {
            add(pot.pot_items, kopitiam.ingredients[i]);
            pot.count ++;
            kopitiam.ingredients[i].stock --;
            
        }
        
        label = "Restock: $ " + to_string(kopitiam.ingredients[i].price);
        if (do_button(label, 860, y,120, 20, true, COLOR_LIGHT_GREEN))
        {
            kopitiam.ingredients[i].stock ++;
            kopitiam.money -= kopitiam.ingredients[i].price;
        }
        y += 25;
    }


}

//Player can verify ingredient when at least one ingredient in added into the pot
void try_cook(game_data &kopitiam)
{
    restaurant_data &operation = kopitiam.restaurant;
    string order_detail;
    if(length(operation.orders) == 0)
    {
        do_button("Try cook",730, 210, 100, 20, false, COLOR_RED);
        return;
    }

    pot_data &pot = operation.pot;
    
    bool enabled = pot.count > 0 && pot.count <= MAX_POT;
    if(do_button("Try cook",730, 210, 100, 20, enabled, COLOR_RED))
    {
        if(length(operation.orders) != 0)
        {

            for(int i =0; i <MAX_TABLE; i++)
            {
                table_data &table = operation.tables[i];
                if (operation.orders[0].num == table.num && table.state == WAITING_FOR_FOOD && !table.food_ready)
                {
                    if(check_recipe(operation.pot, kopitiam.recipes[table.recipe], kopitiam))
                    {
                        table.food_ready = true;
                        remove(operation.orders, 0);
                        clear(pot.pot_items);    //Reset pots for future order
                        pot.count = 0;
                        break;

                    }
                }
            }

        }
    }
}

//Cooking pots on kitchen
void draw_cooking_panel()
{
    double x = 730;
    for (int i = 0; i < MAX_POT; i ++)
    {
        fill_rectangle(COLOR_WHITE, x, 150, 50, 50);
        x += 60;
    }

}

void draw_food_on_panel(restaurant_data &operation)
{
    double x = 730;
    dynamic_array<ingredient_data> &pot_items = operation.pot.pot_items;

    if(length(pot_items) == 0)
    {
        return;
    }

    for(int i=0 ; i < length(pot_items); i++)
    {
        fill_rectangle(COLOR_LIGHT_YELLOW, x, 150, 50, 50);
        draw_rectangle(COLOR_BLACK, x, 150, 50, 50 );
        draw_bitmap(pot_items[i].bmp, x, 150);        
        
        x+= 60;
    }
    
}

//If cooking pot is cleared, the number of stock of respective ingredient increases back
void clear_cooking_panel(game_data &kopitiam)
{
    pot_data &pot = kopitiam.restaurant.pot;

    
    bool enabled = pot.count > 0;
    if(do_button("Clear Pot",860, 210, 100, 20, enabled, COLOR_ORANGE))
    {
        for(int i =0; i < pot.count; i++)
        {
            for(int j = 0 ; j < INGREDIENT_COUNT; j++)
            {
                if(kopitiam.ingredients[j].name == pot.pot_items[i].name)
                {
                    kopitiam.ingredients[j].stock ++;
                }
            }
        }
        clear(pot.pot_items);
        pot.count = 0;
    }
}

//Draw current order on the kitchen 
void draw_order_on_kitchen(game_data &kopitiam)
{
    restaurant_data &operation = kopitiam.restaurant;
    if(length(operation.orders) == 0)
    {
        return;
    }
    
    int meal = operation.orders[0].recipe;
    if(meal >= 0 && meal < RECIPE_COUNT)
    {
        string text = "Order: " + kopitiam.recipes[meal].name;
        draw_text(text,COLOR_WHITE, 700, 110);
    }
     
}

//Draw recipe on kitchen for guidance
void draw_guidance(game_data &kopitiam)
{
    if(kopitiam.restaurant.single_key_power)
    {
        draw_text("Power: Press 'E' for all interactions ", COLOR_WHITE, 700, 80);
    }
    else
    {
        draw_text("Move to table & press 'E' to interact", COLOR_WHITE, 700, 80);
    }

    string text;
    draw_text("Recipe:", COLOR_WHITE, 700, 450);
    draw_text("Nasi lemak  : rice egg chicken sambal", COLOR_WHITE, 700, 470);
    draw_text("Kaya toast  : bread egg", COLOR_WHITE, 700, 490);
    draw_text("Prawn noodle: noodle prawn sambal", COLOR_WHITE, 700, 510);
    draw_text("WanTan mee  : noodle chicken", COLOR_WHITE, 700, 530);

}

void draw_player(player_data &player)
{
    draw_bitmap(player.bmp, player.x, player.y);
}

//Notification showing the patience and status of customers (tables)
void draw_notification_box(string text,color base,double x, double y)
{
    fill_rectangle(base,x-30, y, 100, 15);
    draw_rectangle(COLOR_BLACK,x-30, y, 100, 15);
    draw_text(text, COLOR_BLACK, x-27, y+5);
}

void draw_table_notification(game_data &kopitiam)
{
    for(int i =0; i < MAX_TABLE; i++)
    {
        table_data &table = kopitiam.restaurant.tables[i];

        if(table.show_notificaton && table.state == WAITING_TO_ORDER)
        {
            draw_notification_box("Order",COLOR_YELLOW,table.x, table.y);
        }

        else if(table.show_notificaton && table.state == WAITING_FOR_FOOD )
        {
            string label = kopitiam.recipes[table.recipe].name;
            draw_notification_box(label, COLOR_LIGHT_PINK, table.x, table.y);
        }
        else if(table.show_notificaton && table.state == EATING)
        {
            draw_notification_box("Eating", COLOR_LIGHT_GREEN, table.x, table.y);
        }
        else if(table.show_notificaton && table.state == BILL)
        {
            draw_notification_box("Pay bill", COLOR_LIGHT_CYAN, table.x, table.y);
        }


    }
}

void draw_patience_level(restaurant_data &operation)
{
    for(int i =0; i < MAX_TABLE; i++)
    {
        table_data &table = operation.tables[i];

        if(table.state == EMPTY || table.state == EATING)
        {
            continue;
        }

        fill_rectangle(COLOR_BLACK, table.x-30, table.y+15, 100, 5);
        double elapsed =1.0 -  (double)table.elapsed / PATIENCE_MS;

        if(elapsed < 0)
        {
            elapsed = 0;
        }

        double length = elapsed*100.0;
        fill_rectangle(COLOR_LIME_GREEN, table.x-30, table.y+15, length, 5);
    }
    
}

//Draw structure of restaurant
void draw_restaurant_data(restaurant_data &operation)
{
    fill_rectangle(COLOR_BURLY_WOOD, 0, 10, 150, 80);
    draw_rectangle(COLOR_BLACK, 0, 10, 150, 80);
    string text = "Earnings : $ " + to_string(operation.earnings);
    draw_text(text, COLOR_BLACK, 10, 30);
    text = "Served   : $ " + to_string(operation.served);
    draw_text(text, COLOR_BLACK, 10, 50);
    text = "Lost     : $ " + to_string(operation.lost);    
    draw_text(text, COLOR_BLACK, 10, 70);
}


//Plan to show sales summary when restaurant rush ended
void draw_sales_summary(game_data &kopitiam)
{
    restaurant_data &operation = kopitiam.restaurant;
    fill_rectangle(COLOR_LIGHT_YELLOW, 350, 200, 300, 300);
    draw_rectangle(COLOR_BLACK, 350, 200, 300, 300);
    draw_text("- SALES SUMMARY -", COLOR_BLACK, 400, 230);

    string text = "Earnings : $ " + to_string(operation.earnings);
    draw_text(text, COLOR_BLACK, 400, 300);
    text = "Served   : $ " + to_string(operation.served);
    draw_text(text, COLOR_BLACK, 400, 330);
    text = "Lost     : $ " + to_string(operation.lost);  
    draw_text(text, COLOR_BLACK, 400, 360);
    text = "Awards   : $ 50";
    draw_text(text,COLOR_BLACK, 400, 390 );
    text = "Total money : $" + to_string(kopitiam.money);
    draw_text(text, COLOR_BLACK, 400, 420);
    

}

//Draw remaining time under notification box
void draw_remaining_time(restaurant_data &operation)
{
    int elapsed = current_ticks() - operation.open_time;
    int remaining_time = (RESTAURANT_DURATION_MS - elapsed) / 1000;

    string time_display = "Time left: " + to_string(remaining_time) + "s";
    draw_text(time_display, COLOR_WHITE, "arial.ttf", 40, 700, 50);
}

//Draw structure of restaurant
void draw_kopitiam(game_data &kopitiam)
{
    load_bitmap("restaurant", "restaurant_background.jpeg");
    load_bitmap("kitchen", "kitchen.jpg");

    drawing_options scale_opts = option_scale_bmp(0.7,0.6);
    drawing_options scale_opts_kitchen = option_scale_bmp(0.7,0.70);

    draw_bitmap("restaurant",-190 ,-240, scale_opts);
    draw_bitmap("kitchen",560, -300, scale_opts_kitchen );
    draw_player(kopitiam.restaurant.player);
    draw_cooking_panel();
    ingredient_button(kopitiam);
    try_cook(kopitiam);
    draw_restaurant_data(kopitiam.restaurant);
    draw_guidance(kopitiam);
    draw_remaining_time(kopitiam.restaurant);
    draw_table_notification(kopitiam);
    draw_order_on_kitchen(kopitiam);
    draw_food_on_panel(kopitiam.restaurant);
    clear_cooking_panel(kopitiam);
    draw_patience_level(kopitiam.restaurant);
        

    //fill_circle(COLOR_RED, 135, 400, 60);
    //fill_circle(COLOR_RED, 135, 500, 60);
    //fill_circle(COLOR_RED, 485, 400, 40);
    //fill_circle(COLOR_RED, 565, 400, 40);
    //fill_circle(COLOR_RED, 530, 500, 60);
    //fill_circle(COLOR_RED, 570, 320, 60);
        
    //fill_circle(COLOR_RED, 690, 320, 5); //size of resturant

    //fill_circle(COLOR_RED, 340, 340, 5); //player initial location
 
}
