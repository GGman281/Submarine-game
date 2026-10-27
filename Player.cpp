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
void Player::lower_inventory_item_amount(string item_id, int amount)
{
    for(int i = 0; i < items.size(); i++)
    {
        if(items[i].get_id() == item_id)
        {
            items[i].set_amount(items[i].get_amount() - amount);
            if(items[i].get_amount() == 0)
            {
                items.erase(items.begin() + i);
            }
            return;
        }
    }
}

void Player::display_inventory()
{
    if(items.size() == 0)
    {
        cout << "Inventory is empty \n";
    }
    else
    {
        for(int i = 0; i < items.size(); i++)
        {
            cout << i+1 << ") " << items[i].get_name() << ": " << items[i].get_amount() << "\n";
        }
    }
}

void Player::set_damage(int new_damage)
{
    damage = new_damage;
}

int Player::get_damage()
{
    return damage;
}

vector<Item> Player::get_inventory()
{
    return items;
}