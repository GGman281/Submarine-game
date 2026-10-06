#include<iostream>

#include "Menu.hpp"


using std::cout;
using std::cin;
using std::getline;




int main()
{
    Menu main_menu_instance;
    main_menu_instance.welcome();
    main_menu_instance.get_answer();
    cout << "\nAnswer: " << main_menu_instance.get_choice();
    /* int test;
    cin >> test;
    main_menu_instance.set_choice(test);
    cout << std::endl << main_menu_instance.get_choice(); */
    
    return 0;
}


