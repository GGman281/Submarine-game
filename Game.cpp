#include "Game.hpp"
#include "Global.hpp"

void Game::Welcome()
{
    cout << "Welcome to the submarine game. Would you like a tutorial?\n";
    const string choices_text[2] = {"Yes", "No"};
    display_options_horizontal(choices_text);
}   
void Game::set_choice(string choice)
{
    if(current_choice.length() == 0)
    {
        choice_error();
        return;
    }
    current_choice = choice;
}
void choice_error()
{
    
}
string Game::get_choice()
{
    return current_choice;
}
