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
        return;
    }
    else if (answer == "1")
    {
        cout << "Tutorial placeholder";
        //TODO
        return;
    }
    else
    {
        cout << answer;
        choice_error();
    }
}
void Game::play()
{
    cout << "Loading... \n";
    current_recource = recource_patterns[rand() % recource_patterns.size()];
    current_recource.set_player(&player);
    cout << "Done!\n";
    
    
    cout << "Select your action: \n";
    while(true)
    {
        const string options[] = {"Mine", "Wait", "Check"};
        display_options_horizontal(options);
        cout << "\n";
        prompt_choice();
        clear();
        if(get_choice() == "1")
        {
            cout << "Mine";
            mine();
            wait(1);
        }
        else if(get_choice() == "2")
        {
            cout << "Wait (1 tick)";
            wait(1);
        }
        else if(get_choice() == "3")
        {
            check_vein();
        }
        else
        {
            break;
        }
    }
    //cout << "Game placeholder\n";
}
void Game::mine()
{
    current_recource.damage_recource(player.get_damage());
    show_time();
}
void Game::check_vein()
{
    cout << "\nVein: ";
    cout << "\nName: " << current_recource.get_name();
    cout << "\nDurability: " << current_recource.get_hp();
    cout << "\nToughness: " << current_recource.get_toughness();
}
void Game::wait(int time_tick)
{
    add_tick(time_tick);
    show_time();
}
void Game::add_tick(int amount)
{
    tick += amount;
    if(tick >= ticks_per_cycle)
    {
        tick -= ticks_per_cycle;
        cycle++;
    }
    show_time();
}
void Game::show_time()
{
    cout << "Current tick: " << tick << "/" << ticks_per_cycle << "\n";
    cout << "Current cycle: " << cycle << "\n";
}
Game::Game() : current_recource(recource_patterns[0])
{
    
}

string Game::get_choice()
{
    return current_choice;
}
