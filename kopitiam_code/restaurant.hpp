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

const int RESTAURANT_DURATION_MS = 60000;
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