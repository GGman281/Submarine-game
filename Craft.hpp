#pragma once
#include "Items.hpp"
#include "Timer.hpp"
#include "Player.hpp"
#include <vector>
#include <string>

using std::vector;

class Craft_item;

// Todo: Separate upgrades and other crafts
// Todo: optimize code or at least improve its readability

class Craft_Manager
{
    public:
        void load_crafts();
        void start_craft(Player& player, Craft_item craft_item);
        void craft(Player& player, Craft_item& craft_item);
        bool can_craft(vector<Item> player_inventory, Craft_item craft_item);
        bool player_has_enough(const vector<Item> player_inventory, const Item item_requirement);
        Item get_item_for_craft(string item_id);
};

class Craft_item : public Craft_Manager
{
    private:
        vector<Item> craft_requirements;
        Item result;
        string type;
        int value = 0;
        int amount = -1;
        unsigned int craft_time = 0;
    public:
        Craft_item(vector<Item> _craft_requirements, Item _result, string _type, int value, int _amount = -1, unsigned int _craft_time = 0);
        ~Craft_item();
        
        Item get_result();
        vector<Item> get_requiremed_items();
        int get_amount();
        void lower_amount();
        string get_craft_type();
        int get_buff_amount();
        int get_craft_time();
};
