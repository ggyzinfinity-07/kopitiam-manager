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
