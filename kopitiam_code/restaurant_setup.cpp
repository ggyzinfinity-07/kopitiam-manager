#include "game.hpp"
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