#include "Player.hpp"


void Player::set_item(Item item)
{
    for(int i = 0; i < items.size(); i++)
    {
        if(items[i].get_id() == item.get_id())
        {
            items[i].set_amount(items[i].get_amount() + item.get_amount()); 
            return;
        }
    }
    
    items.push_back(item);
}
void Player::get_item_at(int id)
{
    
}

void Player::set_damage(int new_damage)
{
    damage = new_damage;
}

int Player::get_damage()
{
    return damage;
}