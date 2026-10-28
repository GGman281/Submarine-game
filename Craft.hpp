#pragma once
#include "Items.hpp"
#include "Player.hpp"
#include <vector>
#include <string>

using std::vector;

class Craft_item;

class Craft_Manager
{
    public:
        bool player_has_enough(const vector<Item> player_inventory, const Item item_requirement);
        bool can_craft(vector<Item> player_inventory, Craft_item craft_item);
        void craft(Player& player, Craft_item craft_item);
        void load_crafts();
        Item get_item_for_craft(string item_id);
};

class Craft_item : public Craft_Manager
{
    private:
        vector<Item> craft_requirements;
        Item result;
        string type;
    public:
        Craft_item(vector<Item> _craft_requirements, Item _result, string _type);
        Item get_result();
        vector<Item> get_requiremed_items();
};