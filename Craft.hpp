#include "Items.hpp"
#include "Player.hpp"
#include <vector>

using std::vector;

class Craft_Manager
{
    public:
        bool is_amount_enough(const int amount, const int required_amount);
        bool can_craft(vector<Item> required_item, Craft_item craft_item);
        void craft(Player& player);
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