#pragma once
#include<iostream>
#include<cmath>
#include<string>
#include "Items.hpp"
#include "Player.hpp"

using std::cout;
using std::cin;
using std::string;
using std::vector;

class Recource
{
    private:
        Player player;
        Item item;
        float hp = 0;
        float toughness = 1;
        string id = "";
        string name = "";
    public:
        void damage_recource(float damage);
        void recource_destroyed();
        float get_hp();
        float get_toughness();
        ~Recource();
};