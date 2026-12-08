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


//Handle all restaurant operations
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
