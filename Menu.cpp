#include "Menu.hpp"
#include "Global.hpp"


void Menu::set_choice(string user_choice)
{
    if(user_choice.length() == 0)
    {
        choice_error();
        return;
    }
    choice = user_choice;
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
void Menu::get_answer()
{
    cout << "\nYour choice: ";
    string temp_str;
    cin >> temp_str;
    set_choice(temp_str);
};
void Menu::choice_error()
{
    cout << "Choice error!";
}
string Menu::get_choice()
{
    return choice; 
};

Menu::~Menu(){};

