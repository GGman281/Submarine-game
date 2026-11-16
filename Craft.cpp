#include "Craft.hpp"
#include "Global.hpp"



// craft manager
void Craft_Manager::load_crafts()
{
    vector<Item> temp_requirements;
    Item temp_item_required = get_item_for_craft("rock");
    temp_item_required.set_amount(5);
    temp_requirements.push_back(temp_item_required);
    Item result = Item("Damage upgrade", "damage_upg", 1);
    craft_items.push_back(Craft_item(temp_requirements, result, craft_items_buff_type[0], 1, 3, 10));
    // Todo: more crafts
}
void Craft_Manager::start_craft(Player& player, Craft_item craft_item)
{
    vector<Item> player_items = player.get_inventory();
    
    if(!can_craft(player_items, craft_item))
    { 
        return;
    }
    
    if(craft_item.get_amount() != -1)
    {
        craft_item.lower_amount();
    }
    
    if(craft_item.get_amount() == 0)
    {
        for(int i = 0; i < craft_items.size(); i++)
        {
            if(craft_items[i].get_result().get_id() == craft_item.get_result().get_id())
            {
                craft_items[i].~Craft_item();
                craft_items.erase(craft_items.begin() + i);
            }
        }
    }
    
    
    for(int j = 0; j < craft_item.get_requiremed_items().size(); j++)
    {
        player.lower_inventory_item_amount(craft_item.get_requiremed_items()[j].get_id(), craft_item.get_requiremed_items()[j].get_amount());
    }
    
    
    
    craft_timers.push_back(Active_craft_timer(craft_item));
}
void Craft_Manager::craft(Player& player, Craft_item& craft_item)
{
    if(craft_item.get_craft_type() == craft_items_buff_type[0]) // Damage
    {
        player.set_damage(player.get_damage() + craft_item.get_buff_amount());
    }
    player.set_item(craft_item.get_result());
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
Item Craft_Manager::get_item_for_craft(string item_id)
{
    for(int i = 0; i < item_patterns.size(); i++)
    {
        if(item_patterns[i].get_id() == item_id)
        {
            return item_patterns[i];
        }
    }
    cout << "Warning: not fount craft pattern item! Check for correct id!\n";
    return item_patterns[0];
}

// craft item
Craft_item::Craft_item(vector<Item> _craft_requirements, Item _result, string _type, int _value, int _amount, unsigned int _craft_time): craft_requirements(_craft_requirements), result(_result), type(_type), value(_value), amount(_amount), craft_time(_craft_time) {}
Craft_item::~Craft_item(){};

Item Craft_item::get_result()
{
    return result;
}
vector<Item> Craft_item::get_requiremed_items()
{
    return craft_requirements;
}
int Craft_item::get_amount()
{
    return amount;
}
void Craft_item::lower_amount()
{
    amount--;
}
string Craft_item::get_craft_type()
{
    return type;
}
int Craft_item::get_buff_amount()
{
    return amount;
}
int Craft_item::get_craft_time()
{
    return craft_time;
}