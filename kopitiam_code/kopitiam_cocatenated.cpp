//KOPITIAM
//CONSOLIDATED CODE FILE

//=========================================================
//RESTAURANT.HPP
//=========================================================
#ifndef RESTAURANT_HPP
#define RESTAURANT_HPP

#include "splashkit.h"
#include "splashkit-arrays.h"


const int RESTAURANT_WIDTH = 690;
const int RESTAURANT_HEIGHT = 600;

const int MAX_TABLE = 6;
const int MAX_POT = 4;
const int INGREDIENT_COUNT = 7;
const int RECIPE_COUNT = 4;

const int RESTAURANT_DURATION_MS = 30000;
const int CUSTOMER_INTERVAL_MS = 3000;
const int EATING_MS = 3000;
const int PATIENCE_MS = 15000;



enum ingredient_id
{
    RICE,
    BREAD,
    NOODLE,
    CHICKEN,
    PRAWN,
    EGG,
    SAMBAL,
};

//Future improvement: allow player to set up favorite Malaysian dishes !
enum recipe
{
    NASI_LEMAK,
    KAYA_TOAST,
    PRAWN_NOODLE,
    WANTAN_MEE,

};

enum customer_state
{
    EMPTY,
    WAITING_TO_ORDER,
    WAITING_FOR_FOOD,
    EATING,
    BILL
};

//Objects for restaurant rush 
struct ingredient_data
{
    string name;
    int price;
    int stock;
    bitmap bmp;
};

struct recipe_data
{
    string name;
    int price;
    dynamic_array<ingredient_data> ingredient_needs;
};

struct table_data
{
    int num;
    double x;
    double y;
    double radius;
    int recipe;
    bool food_ready;
    customer_state state;
    int state_start;
    int patience_start;
    bool show_notificaton;
    int elapsed;

};

struct player_data
{
    double x;
    double y;
    double radius;
    bitmap bmp;
};

struct pot_data
{
    dynamic_array<ingredient_data> pot_items;
    int count;
};


struct restaurant_data
{
    player_data player;
    table_data tables[MAX_TABLE];
    pot_data pot;
    dynamic_array<table_data> orders;
    dynamic_array<table_data> empty_tables;
    int open_time;
    int next_spawn_customer;
    int served;
    int lost;
    int earnings;
    bool single_key_power;
    bool double_earning;
    bool speedup;
};

struct game_data;


void table_list(restaurant_data &operation);
void set_table_state(table_data &table, customer_state state);
void kopitiam_restaurant(game_data &kopitiam);
bool check_recipe(pot_data &pot, recipe_data &recipe, game_data &kopitiam );
void draw_kopitiam(game_data &kopitiam);
player_data initiate_player();
void start_restaurant(restaurant_data &operation);
bool prepare_restaurant (game_data &kopitiam);

void draw_overall_restaurant(game_data &kopitiam);
void draw_sales_summary(game_data &kopitiam);
void draw_ingredient_restock(game_data &kopitiam);

bool interaction(const player_data &player, const table_data &table);
void update_player_movement(player_data &player, restaurant_data &operation);


#endif

//======================================================================================


//=======================================================================================
//RESTAURANT_SETUP.CPP
//========================================================================================
//#include "game.hpp"
#include "restaurant.hpp"

#include "splashkit.h"

//Restaurant Rush set up 

//Setup ingredients 
ingredient_data setup_ingredients(string name, int price, bitmap bmp)
{
    ingredient_data ingredient;
    ingredient.name = name;
    ingredient.stock = 0;
    ingredient.price = price;
    ingredient.bmp = bmp;
    return ingredient;
}


void ingredient_list(fixed_array<ingredient_data, INGREDIENT_COUNT> &ingredients)
{
   ingredients[RICE] = setup_ingredients("rice", 2, load_bitmap("rice","rice.png"));
   ingredients[BREAD] = setup_ingredients("bread", 1, load_bitmap("bread", "bread.png"));
   ingredients[NOODLE] = setup_ingredients("noodle", 3, load_bitmap("noodle", "noodle.png"));
   ingredients[CHICKEN] = setup_ingredients("chicken", 4, load_bitmap("chicken", "chicken.png"));
   ingredients[PRAWN] = setup_ingredients("prawn", 5, load_bitmap("prawn", "prawn.png"));
   ingredients[EGG] = setup_ingredients("egg", 2, load_bitmap("egg", "egg.png"));
   ingredients[SAMBAL] = setup_ingredients("sambal", 1, load_bitmap("sambal", "sambal.png"));

}

//Setup recipes
recipe_data setup_recipe(string name, int price, dynamic_array<ingredient_data> &ingredient_needs )
{
    recipe_data recipe;
    recipe.name= name;
    recipe.price = price;
    recipe.ingredient_needs = ingredient_needs;
    return recipe;
}

//Use dynamic array for recipe as ingredient needs are not fixed
void recipe_list(fixed_array<ingredient_data, INGREDIENT_COUNT> &ingredients, fixed_array<recipe_data, RECIPE_COUNT> &recipes)
{
    dynamic_array<ingredient_data> nasi_lemak;
    nasi_lemak.add(ingredients[RICE]);
    nasi_lemak.add(ingredients[EGG]);
    nasi_lemak.add(ingredients[CHICKEN]);
    nasi_lemak.add(ingredients[SAMBAL]);
    recipes[NASI_LEMAK] = setup_recipe("Nasi Lemak", 12, nasi_lemak);

    dynamic_array<ingredient_data> kaya_toast;
    kaya_toast.add(ingredients[BREAD]);
    kaya_toast.add(ingredients[EGG]);
    recipes[KAYA_TOAST] = setup_recipe("Kaya Toast", 5, kaya_toast);

    dynamic_array <ingredient_data> prawn_noodle;
    prawn_noodle.add(ingredients[NOODLE]);
    prawn_noodle.add(ingredients[PRAWN]);
    prawn_noodle.add(ingredients[SAMBAL]);
    recipes[PRAWN_NOODLE] = setup_recipe("Prawn Noodle", 12, prawn_noodle);

    dynamic_array<ingredient_data> wantan_mee;
    wantan_mee.add(ingredients[NOODLE]);
    wantan_mee.add(ingredients[CHICKEN]);
    recipes[WANTAN_MEE] = setup_recipe("WanTan Mee", 9, wantan_mee);
}

//Setup tables (tables = customers)
void set_table_state(table_data &table, customer_state state)
{
    table.state = state;
    table.state_start = current_ticks();
    table.patience_start = current_ticks();

}

table_data setup_table(int num, double x, double y, double radius, int recipe, bool food_ready)
{
   table_data table;
   table.num = num;
   table.x = x;
   table.y = y;
   table.radius = radius;
   table.recipe = recipe;
   table.food_ready = food_ready;
   set_table_state(table, EMPTY);
   table.show_notificaton = false;
   table.elapsed = 0;
   return table;
}

void table_list(restaurant_data &operation)
{
    operation.tables[0]=setup_table(1,135,400,60,0,false);
    operation.tables[1]=setup_table(2,135,500,60,0,false);
    operation.tables[2]=setup_table(3,485,400,40,0,false);
    operation.tables[3]=setup_table(4,565,400,40,0,false);
    operation.tables[4]=setup_table(5,530,500,60,0,false);
    operation.tables[5]=setup_table(6,570,320,60,0,false);
}

player_data initiate_player()
{
    player_data player = {340, 340, 30, load_bitmap("player", "player2.png")};
    return player;
}

//Set up ingredients and recipes for store 
void kopitiam_restaurant(game_data &kopitiam)
{
    kopitiam.restaurant.pot.count = 0;
    load_music("kopitiam_bgm", "restaurant_bgm.mp3");
    
    ingredient_list(kopitiam.ingredients);
    recipe_list(kopitiam.ingredients,kopitiam.recipes);
    kopitiam.restaurant.single_key_power = false;
    kopitiam.restaurant.double_earning = false;
    kopitiam.restaurant.speedup = false; 
    kopitiam.money = 200;
}
//==================================================================



//==================================================================
//RESTAURAANT_OPERATION.CPP
//==================================================================

#include "restaurant.hpp"
#include "game.hpp"
#include "splashkit.h"

//Set minimum ingredients required to open restaurant
bool prepare_restaurant (game_data &kopitiam)
{
    for (int i =0; i <INGREDIENT_COUNT; i++)
    {
        if (kopitiam.ingredients[i].stock < 8)
        {
            return false;
        }
    }
    return true;
}

//Restaurant data
void start_restaurant(restaurant_data &operation)
{
    play_music("kopitiam_bgm", -1);
    int now = current_ticks();
    operation.open_time = now;
    operation.next_spawn_customer = now + CUSTOMER_INTERVAL_MS;

    operation.served = 0;
    operation.lost = 0;
    operation.earnings = 0;

    table_list(operation);
}

//Stop restaurant operation when time's up
bool close_restaurant(restaurant_data &operation)
{
    if(current_ticks() - operation.open_time >= RESTAURANT_DURATION_MS)
    {
        return true;
    }
    return false;
}

//Spawn new customers when there's empty table 
bool tables_available(restaurant_data &operation)
{
    dynamic_array<table_data> empty_tables;
    
    for(int i = 0; i < MAX_TABLE; i++)
    {
        if(operation.tables[i].state == EMPTY)
        {
            add(empty_tables, operation.tables[i]);
        }
    }
    operation.empty_tables = empty_tables;

    if(length(operation.empty_tables) == 0)
    {
        return false;
    }
    return true;

}

//RANDOMLY select empty tables available
table_data customer_spawn(restaurant_data & operation)
{
    int random_table = rnd(0, length(operation.empty_tables)-1);
    
    for(int i =0; i < MAX_TABLE; i++)
    {
        if(operation.empty_tables[random_table].num == operation.tables[i].num)
        {
            set_table_state(operation.tables[i], WAITING_TO_ORDER);
            operation.tables[i].food_ready = false;
            operation.tables[i].show_notificaton = true;
            return operation.tables[i];
        }
    }
    return operation.tables[0];  //will not reach this line, just to fulfil function
    
}

//Procedure handle random customer spawn (table = customer)
void update_customer_spawn(restaurant_data &operation)
{
    int now = current_ticks();
    
    table_data select_table;

    if(now >= operation.next_spawn_customer)
    {
        if(tables_available(operation))
        {
            select_table = customer_spawn(operation);
            
        }
        operation.next_spawn_customer = now + CUSTOMER_INTERVAL_MS;
        
    }
}

void handle_table_state_change(table_data &active_table, restaurant_data &operation, game_data &kopitiam)
{
    int random_recipe;
     switch(active_table.state)
        {
            case WAITING_TO_ORDER:
                random_recipe = rnd(0, RECIPE_COUNT-1); //Set random recipe for each order
                active_table.recipe = random_recipe;
                add(operation.orders, active_table);

                set_table_state(active_table, WAITING_FOR_FOOD);
                break;
            case BILL:
                if(operation.double_earning)
                {
                    operation.earnings += (kopitiam.recipes[active_table.recipe].price)*2;  
                }
                else
                {
                    operation.earnings += kopitiam.recipes[active_table.recipe].price;
                }
                operation.served ++ ;
                active_table.food_ready = false;       //Reset table for future order
                set_table_state(active_table, EMPTY);
                break;
            case EMPTY:
                break;
            case WAITING_FOR_FOOD:
                break;
            case EATING:
                break;
        }
}

//Interact with tables to take order & bill
void table_state_change(restaurant_data &operation, game_data &kopitiam)
{
    for (int i =0; i < MAX_TABLE; i++)
    {
        table_data &active_table = operation.tables[i];

        if (active_table.state == EMPTY)
        {
            continue;
        }

        if(!interaction(operation.player, active_table))
        {
            continue;
        }
        
        handle_table_state_change(active_table, operation, kopitiam);
        
    }
}

//Power enabled: Press "E" key to take all orders and bill 
void one_key_process(restaurant_data &operation, game_data &kopitiam)
{
    if(key_typed(E_KEY))
    {
        for(int i =0; i <MAX_TABLE; i++)
        {
            handle_table_state_change(operation.tables[i], operation, kopitiam);
        }
    }
}

//Check customer's patience in waiting order, food and bill
void overtime_check(restaurant_data &operation)
{
    
    for (int i = 0; i < MAX_TABLE; i++)
    {
        if(operation.tables[i].state != EMPTY && operation.tables[i].state != EATING)
        {
            
            int elapsed = current_ticks() - operation.tables[i].patience_start;
            operation.tables[i].elapsed = elapsed;
            if(elapsed >= PATIENCE_MS)
            {
                if(operation.tables[i].state == WAITING_FOR_FOOD)
                {
                    for(int j = 0; j < length(operation.orders); j++)
                    {
                        if(operation.orders[j].num == operation.tables[i].num)
                        {
                            remove(operation.orders, j);
                            break;
                        }
                    }
                    
                }
                //Reset overtime table for future order
                operation.tables[i].show_notificaton = false;
                set_table_state(operation.tables[i], EMPTY);
                operation.tables[i].food_ready = false;
                operation.lost ++;
                
            }
        }
    }
}

//Update table state for eating period and overtime check
void update_table(restaurant_data &operation)
{
    for (int i =0; i < MAX_TABLE; i++)
    {
        table_data &table = operation.tables[i];

        if(table.state == WAITING_FOR_FOOD && table.food_ready)
        {
            set_table_state(table, EATING);
        }
        int now = current_ticks();

        if(table.state == EATING)
        {
            if (now - table.state_start >= EATING_MS)
            {
                set_table_state(table, BILL);
            }
        }
    }
    overtime_check(operation);

}

//Check if the ingredients in the pot match with the ingredient needs of current recipe
bool check_recipe(pot_data &pot, recipe_data &recipe, game_data &kopitiam )
{
    if (length(pot.pot_items)!= length(recipe.ingredient_needs))
    {
        return false;
    }

    bool used[MAX_POT] = {false};

    for (int i=0; i < length(recipe.ingredient_needs) ; i++)
    {
        bool found = false;
        
        for(int j =0; j < length(pot.pot_items); j++)
        {
            if(!used[j] && pot.pot_items[j].name == recipe.ingredient_needs[i].name)
            {
                used[j] = true;
                found = true;
                break;
            }
        }
        if(!found)
            {
                return false;
            }
    }
    return true;
}


//Handle all restaurant GUI and functions
void draw_overall_restaurant(game_data &kopitiam)
{   
    
    if(close_restaurant(kopitiam.restaurant))
        {
            kopitiam.money = kopitiam.money + kopitiam.restaurant.earnings + 50;
            clear(kopitiam.restaurant.orders);
            clear(kopitiam.restaurant.pot.pot_items);
            kopitiam.restaurant.pot.count = 0;
            kopitiam.restaurant.single_key_power = false;
            kopitiam.restaurant.double_earning = false;
            kopitiam.restaurant.speedup = false;
            kopitiam.mode = SALES_SUMAMRY;
        }
        
        update_customer_spawn(kopitiam.restaurant);
        update_table(kopitiam.restaurant);
        if(kopitiam.restaurant.single_key_power)
        {
            one_key_process(kopitiam.restaurant, kopitiam);
        }
        else
        {
            table_state_change(kopitiam.restaurant, kopitiam);
        }
        update_player_movement(kopitiam.restaurant.player,kopitiam.restaurant);

        draw_kopitiam(kopitiam);
       
}

//==================================================================



//==================================================================
//RESTAURAANT_PLAYER.CPP
//==================================================================
#include "restaurant.hpp"

//Manager movement & interaction
void move_with_keyboard(player_data &player, restaurant_data &operation)
{
    double player_speed;

    if(operation.speedup)
    {
        player_speed = 10.0;
    }
    else
    {
        player_speed = 5.0;
    }

    if (key_down(D_KEY))
    {
        player.x += player_speed;
    }
    if (key_down(A_KEY))
    {
        player.x -= player_speed;
    }
    if (key_down(W_KEY))
    {
        player.y -= player_speed;
    }
    if (key_down(S_KEY))
    {
        player.y += player_speed;
    }
    if(player.x + player.radius > RESTAURANT_WIDTH-80)
    {
        player.x = RESTAURANT_WIDTH - player.radius -80;
    }
    if(player.x + player.radius< 10)
    {
        player.x = player.radius;
    }
    if(player.y + player.radius > RESTAURANT_HEIGHT-80)
    {
        player.y = RESTAURANT_HEIGHT - player.radius-80;
    }
    if(player.y + player.radius < 20)
    {
        player.y = player.radius;
    }
    
}

bool interaction(const player_data &player, const table_data &table)
{
    return circles_intersect(
        player.x, player.y, player.radius,
        table.x, table.y, table.radius
    ) && key_typed(E_KEY);     //Type E to interact with tables 
}


void update_player_movement(player_data &player, restaurant_data &operation)
{
    move_with_keyboard(player, operation);
}

//==================================================================



//==================================================================
//RESTAURAANT_RESTOCK.CPP
//==================================================================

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
        text = "$ " + to_string(kopitiam.ingredients[i].price*8);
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

//==================================================================



//==================================================================
//RESTAURAANT_CLI.CPP
//==================================================================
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
    operation.earnings = 0;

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

//==================================================================



//==================================================================
//GAME.HPP
//==================================================================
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

//==================================================================



//==================================================================
//SHARED_CLI.CPP
//==================================================================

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

//==================================================================



//==================================================================
//TRACKER.HPP
//==================================================================
#ifndef TRACKER_HPP
#define TRACKER_HPP

#include "splashkit.h"
#include "splashkit-arrays.h"
#include "game.hpp"

//Objects for grocery tracker
struct date_data
{
    int day;
    int month;
    int year;
};

struct grocery_data
{
    string name;
    int quantity;
    double price;
    date_data expiry_date;
    bool expired;
    bool valid;
    
    
};

struct tracker_data
{
    dynamic_array<grocery_data> groceries;
    string error_message;
    dynamic_array<grocery_data> listed_groceries;
};

date_data current_date();
void save_stock(tracker_data &tracker);
void load_stock(tracker_data &tracker);
void new_grocery(tracker_data &tracker);

void is_expired(tracker_data &tracker);
void remove_grocery(tracker_data &tracker);
void reduce_grocery_quantity(tracker_data &tracker);
void day_to_expired(tracker_data &tracker);
void draw_tracker(tracker_data &tracker);

#endif

//==================================================================



//==================================================================
//TRACKER_INPUT.CPP
//==================================================================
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

//==================================================================



//==================================================================
//TRACKER_SETUP.CPP
//==================================================================
#include "tracker.hpp"
#include <ctime>
#include <fstream>

//============================================================================
// AI-ASSISTED SECTION
// This section was generated with AI assistance.
// To extract current date
date_data current_date()
{
    time_t now = time(nullptr);  //retrieve current time
    tm* today_pointer = localtime(&now); //convert time iinto local date
    tm today = *today_pointer; //deference
    date_data date_now;
    date_now.day = today.tm_mday;
    date_now.month = today.tm_mon + 1; //tm month (0-11)
    date_now.year = today.tm_year + 1900; //year since 1900

    return date_now;
}
//=============================================================================

void save_stock(tracker_data &tracker)
{
    std::ofstream file("stock.txt");

    for(int i = 0; i < length(tracker.groceries); i++)
    {
        file << tracker.groceries[i].name << "\n";
        file << tracker.groceries[i].quantity << "\n";
        file << tracker.groceries[i].price << "\n";
        file << tracker.groceries[i].expiry_date.day << "\n";
        file << tracker.groceries[i].expiry_date.month << "\n";
        file << tracker.groceries[i].expiry_date.year << "\n";
        file << tracker.groceries[i].expired << "\n";
        file << tracker.groceries[i].valid << "\n"; 

    }
    file.close();
}

void load_stock(tracker_data &tracker)
{
    std:: ifstream file("stock.txt");
    string name;
    int quantity;
    double price;
    date_data expiry_date;
    bool expired;
    bool valid;

    while(std::getline(file, name))
    {
        file >> quantity;
        file >> price;
        file >> expiry_date.day;
        file >> expiry_date.month;
        file >> expiry_date.year;
        file >> expired;
        file >> valid;
        file.ignore();

        grocery_data prev_grocery;
        prev_grocery.name = name;
        prev_grocery.quantity = quantity;
        prev_grocery.price = price;
        prev_grocery.expiry_date.day = expiry_date.day;
        prev_grocery.expiry_date.month = expiry_date.month;
        prev_grocery.expiry_date.year = expiry_date.year;
        prev_grocery.expired = expired;
        prev_grocery.valid = valid;
        add(tracker.groceries, prev_grocery);

    }
    file.close();
}

//==================================================================



//==================================================================
//TRACKER_SYSTEM.CPP
//==================================================================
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

//==================================================================



//==================================================================
//TRACKER_CLI.CPP
//==================================================================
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

//==================================================================



//==================================================================
//MAIN_MENU.CPP
//==================================================================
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

//==================================================================



//==================================================================
//MAIN.CPP
//==================================================================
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



