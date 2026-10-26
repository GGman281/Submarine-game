#pragma once
#include<iostream>
#include<cmath>
#include<string>
#include<cstdlib>
#include "Items.hpp"
#include "Player.hpp"

using std::cout;
using std::cin;
using std::string;
using std::vector;

class Recource
{
    private:
        Player* player;
        Item item;
        int max_hp = 0;
        float hp = 0;
        float toughness = 1;
        string id = "";
        string name = "";
        int drop_max = 0;
        int drop_min = 0;
    public:
        Recource(string _id, string _name, float _hp, float _toughness, Item _item, int min = -1, int max = -1);
        void damage_recource(float damage);
        void recource_destroyed();
        void set_drop(Item drop);
        void set_player(Player* _player);
        void set_custom_hp(float custom_hp);
        float get_hp();
        int get_max_hp();
        float get_toughness();
        string get_name();
        string get_id() const;
        
        ~Recource();
};