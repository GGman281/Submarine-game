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
        int damage = 100;
    public:
        void set_item(Item item);
        void get_item_at(int id);
        void set_damage(int new_damage);
        void display_inventory();
        int get_damage();
        vector<Item> get_inventory();
};