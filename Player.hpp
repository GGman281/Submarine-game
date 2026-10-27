#pragma once
#include<iostream>
#include<vector>
#include<string>
#include "Items.hpp"


using std::cout;
using std::cin;
using std::string;
using std::vector;

class Player
{
    private:
        vector<Item> items;
        int damage = 5;
    public:
        void set_item(Item item);
        void lower_inventory_item_amount(string item_id, int amount);
        void set_damage(int new_damage);
        void display_inventory();
        int get_damage();
        vector<Item> get_inventory();
};