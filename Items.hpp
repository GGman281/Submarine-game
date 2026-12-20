#pragma once
#include<iostream>
#include<cmath>
#include<string>
#include<vector>

using std::cout;
using std::cin;
using std::string;
using std::vector;

class Item
{
    private:
        int amount = 0;
        string id = "";
        string name = "";
    public:
        Item(string _id, string _name, int am);
        void set_amount(int _amount);
        string get_name();
        string get_id() const;
        int get_amount() const;
        
        
        ~Item();
};
