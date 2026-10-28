#include "Craft.hpp"



// craft manager
bool Craft_Manager::player_has_enough(const vector<Item> player_inventory, const Item item_requirement)
{
    for(int i = 0; i < player_inventory.size(); i++)
    {
        if(player_inventory[i].get_id() != item_requirement.get_id())
        {
            continue;
        }
        
        if(player_inventory[i].get_amount() >= item_requirement.get_amount())
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    
    return false;
}
bool Craft_Manager::can_craft(vector<Item> player_inventory, Craft_item craft_item)
{
    const vector<Item> craft_items = craft_item.get_requiremed_items();
    for(int i = 0; i < craft_items.size(); i++)
    {
        if(!player_has_enough(player_inventory, craft_items[i]))
        {
            return false;
        }
    }
    return true;
}
void Craft_Manager::craft(Player& player, Craft_item craft_item)
{
    vector<Item> player_items = player.get_inventory();
    
    if(can_craft(player_items, craft_item))
    {
        for(int j = 0; j < craft_item.get_requiremed_items().size(); j++)
        {
            player.lower_inventory_item_amount(craft_item.get_requiremed_items()[j].get_id(), craft_item.get_requiremed_items()[j].get_amount());
            player.set_item(craft_item.get_result());
        }
    }

}

// craft item
Craft_item::Craft_item(vector<Item> _craft_requirements, Item _result, string _type): craft_requirements(_craft_requirements), result(_result), type(_type) {}
Item Craft_item::get_result()
{
    return result;
}
vector<Item> Craft_item::get_requiremed_items()
{
    return craft_requirements;
}