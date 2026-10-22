#include<iostream>

#include "Menu.hpp"
#include "Game.hpp"
#include "Global.hpp"
#include "Save.hpp"

using std::cout;
using std::cin;
using std::getline;




int main()
{
    Menu main_menu_instance;
    main_menu_instance.welcome();
    main_menu_instance.get_answer();
    if(main_menu_instance.get_choice() != "1")
    {
        return 1;
    };
    //Todo: more menu code
    main_menu_instance.~Menu();
    
    clear();
    
    
    Game game_instance;
    game_instance.Welcome();
    game_instance.prompt_choice();
    game_instance.tutorial_options(game_instance.get_choice());
    game_instance.play();
    
    Save_manager save_manager;
    save_manager.save(game_instance);
    
    /* 
    int test;
    cin >> test;
    main_menu_instance.set_choice(test);
    cout << std::endl << main_menu_instance.get_choice(); */
    
    return 0;
}


