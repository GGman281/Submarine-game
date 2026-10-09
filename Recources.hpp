#pragma once
#include<iostream>
#include<vector>
#include<string>

using std::cout;
using std::cin;
using std::string;
using std::vector;

class Recource
{
    private:
        unsigned int hp = 0;
        unsigned int toughness = 1;
        string id = "";
        string name = "";
    public:
        void damage_recource(int damage);
        void recource_destroyed();
        int get_hp();
        int get_toughness();
};