#include<iostream>

#include "Menu.hpp"
#include "Game.hpp"
#include "Global.hpp"
#include "Save.hpp"

using std::cout;
using std::cin;
using std::getline;
namespace filesystem = std::filesystem;



int main()
{
    Menu main_menu_instance;
    while(main_menu_instance.get_choice() != "4")
    {
        main_menu_instance.welcome();
        main_menu_instance.get_answer();
        clear();
        if(main_menu_instance.get_choice() == "1")
        {
            main_menu_instance.~Menu();
            Game game_instance;
            game_instance.Welcome();
            game_instance.prompt_choice();
            game_instance.tutorial_options(game_instance.get_choice());
            game_instance.start();
        }
        else if(main_menu_instance.get_choice() == "2")
        {
            main_menu_instance.~Menu();
            if(filesystem::is_empty("Saves/"))
            {
                cout << "Error: no save files found. Exiting...";
                return 1;
            }
            main_menu_instance.~Menu();
            Save_manager loader;
            Game loaded_game = loader.load();
            cout << "Successfully loaded the game!";
            loaded_game.play();
        }
        else if(main_menu_instance.get_choice() == "3")
        {
            cout << "WIP\n";
        }
        else
        {
            cout << "Wrong answer.";
        }
    }
    
    //Todo: more menu code
    
    
    return 0;
}


