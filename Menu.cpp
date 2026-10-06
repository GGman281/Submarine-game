#include "Menu.hpp"
#include "Global.hpp"


void Menu::set_choice(int choice_number)
{
    choice = choice_number;
};
void Menu::welcome()
{
    cout << "Welcome to submarine game\n";
    prompt_menu_choice();
}
void Menu::prompt_menu_choice()
{
    const vector<string> choices = {"New game", "Load", "Settings", "Quit"};
    display_options_horizontal(choices);    
};
void Menu::choice_error()
{
    
};
int Menu::get_choice()
{
    return choice; 
}


