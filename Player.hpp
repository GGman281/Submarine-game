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
        vector<int> recources;
    public:
        void set_recource(int recource);
        void get_recource(int recource);
};