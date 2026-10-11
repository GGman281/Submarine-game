#include "Game.hpp"


void Game::Welcome()
{
    cout << "Welcome to the submarine game. Would you like a tutorial?\n";
    const string choices_text[2] = {"Yes", "No"};
    display_options_horizontal(choices_text);
    cout << "\n";
}   
void Game::set_choice(string choice)
{
    if(choice.length() == 0)
    {
        cout << choice;
        choice_error();
        return;
    }
    current_choice = choice;
}
void Game::choice_error()
{
    cout << "Choice error!";
}
void Game::prompt_choice()
{
    cout << "Your answer: ";
    string temp_answer = "";
    cin >> temp_answer;
    set_choice(temp_answer);
}
void Game::tutorial_options(string answer)
{
    if(answer == "2")
    {
        cout << "Proceeding...\n";
        play();
        return;
    }
    else if (answer == "1")
    {
        cout << "Tutorial placeholder";
        play();
        //TODO
    }
    else
    {
        cout << answer;
        choice_error();
    }
}
void Game::play()
{
    cout << "Loading...";
    current_recource = recource_patterns[rand() * recource_patterns.size()];
    current_recource.set_player(&player);
    
    
    //cout << "Game placeholder\n";
}
Game::Game() : current_recource(recource_patterns[0])
{
    
}

string Game::get_choice()
{
    return current_choice;
}
