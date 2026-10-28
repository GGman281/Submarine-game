#include "Craft.hpp"
#include "Global.hpp"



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
    const vector<Item> _craft_items = craft_item.get_requiremed_items();
    for(int i = 0; i < _craft_items.size(); i++)
    {
        if(!player_has_enough(player_inventory, _craft_items[i]))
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
    
    // TODO: more crafts
}
void Craft_Manager::load_crafts()
{
    vector<Item> temp_requirements;
    Item temp_item_required = get_item_for_craft("rock");
    temp_item_required.set_amount(5);
    temp_requirements.push_back(temp_item_required);
    
    Item result = Item("test_item", "Test item", 1);
    
    craft_items.push_back(Craft_item(temp_requirements, result, "Damage"));
    
}
Item Craft_Manager::get_item_for_craft(string item_id)
{
    for(int i = 0; i < item_patterns.size(); i++)
    {
        if(item_patterns[i].get_id() == item_id)
        {
            return item_patterns[i];
        }
    }
    cout << "warning: not fount craft pattern item! Check for correct id!\n";
    return item_patterns[0];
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