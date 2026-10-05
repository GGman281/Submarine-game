#include<iostream>

#include "Menu.hpp"
#include "Menu.cpp"

using std::cout;
using std::cin;
using std::getline;




int main()
{
    Menu main_menu_instance;
    int test;
    cin >> test;
    main_menu_instance.set_choice(test);
    cout << std::endl << main_menu_instance.get_choice();
    
    return 0;
}


