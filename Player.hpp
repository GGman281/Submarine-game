#pragma once
#include<iostream>
#include<vector>
#include<string>

using std::cout;
using std::cin;
using std::string;
using std::vector;

class Player
{
    private:
        vector<Item> items;
    public:
        void set_item(Item item);
        void get_item_at(int id);
};