#include "Items.hpp"
#include "Player.hpp"
#include <vector>

using std::vector;

class Craft_item;

class Craft_Manager
{
    public:
        bool player_has_enough(const vector<Item> player_inventory, const Item item_requirement);
        bool can_craft(vector<Item> player_inventory, Craft_item craft_item);
        void craft(Player& player, Craft_item craft_item);
};

class Craft_item : Craft_Manager
{
    private:
        vector<Item> craft_requirements;
        Item result;
    public:
        Item get_result();
        vector<Item> get_requiremed_items();
};