#include "Game.hpp"
#include "Save.hpp"
#include "Craft.hpp"


void Game::load_game(int time_ticks, int time_cycles, Recource load_recource, bool can_mine, int ticks_till_mine, int cycles_till_mine, Player load_player)
{
    tick = time_ticks;
    cycle = time_cycles;
    current_recource = load_recource;
    mining = can_mine;
    mining_available_in_ticks = ticks_till_mine;
    mining_available_in_cycles = cycles_till_mine;
    player = load_player;
}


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
void Game::start()
{
    srand(time(0));
    clear();
    cout << "Loading... \n";
    regenerate_recource();
    play();
}
void Game::play()
{
    if(craft_items.size() == 0)
    {
        Craft_Manager cm;
        cm.load_crafts();
    }
    cout << "Done!\n";
    
    while(true)
    {
        srand(time(0));
        cout << "Select your action: \n";
        const string options[] = {"Mine", "Wait", "Check", "Inventory", "Craft", "Save"};
        display_options_horizontal(options);
        cout << "\n";
        prompt_choice();
        clear();
        if(mining_available_in_ticks != 0 || mining_available_in_cycles != 0)
        {
            cout << "Ticks until mining complete: " << mining_available_in_ticks << "\n";
            cout << "Cycles until mining complete: " << mining_available_in_cycles << "\n";
        }
        else
        {
            cout << "Use \"Mine\" option to finish up mining process" << "\n";
        }
        if(get_choice() == "1")
        {
            cout << "Mine\n";
            mine();
            wait(1);
        }
        else if(get_choice() == "2")
        {
            cout << "Wait (1 tick)\n";
            wait(1);
        }
        else if(get_choice() == "3")
        {
            check_vein();
        }
        else if(get_choice() == "4")
        {
            player.display_inventory(); 
        }
        else if(get_choice() == "5")
        {
            for(int i = 0; i < craft_items.size(); i++)
            {
                cout << i+1 << ") " << craft_items[i].get_result().get_name() << "\n";
            }
            int option = 0;
            while(true)
            {
                try
                {
                    prompt_choice();
                    option = std::stoi(get_choice());
                    option--;
                    if(option < 0 || option >= craft_items.size())
                    {
                        cout << "Please choose the number from the list\n";
                        continue;
                    }
                    else
                    {
                        break;
                    }
                }
                catch(const std::exception& e)
                {
                    std::cerr << e.what() << '\n';
                }
            }
            craft_items[option].craft(player, craft_items[option]);
        }
        else if(get_choice() == "6")
        {
            Save_manager save;
            save.save(*this);
        }
        else
        {
            cout << "wrong input\n";
        }
    }
    
    
}
void Game::mine()
{
    if(mining)
    {
        if(mining_available_in_cycles == 0 && mining_available_in_ticks == 0)
        {
            cout << "Mined. Durability decreased! \n";
            current_recource.damage_recource(player.get_damage());
            mining = false;
            if(current_recource.get_hp() == 0)
            {
                current_recource.recource_destroyed();
                regenerate_recource();
            }
        }
    }
    else
    {
        int all_ticks = current_recource.get_max_hp();
        mining_available_in_cycles = floor(all_ticks/TICKS_PER_CYCLE);
        mining_available_in_ticks = all_ticks - (mining_available_in_cycles*TICKS_PER_CYCLE);
        mining = true;
    }
}
void Game::regenerate_recource()
{
    current_recource = recource_patterns[rand() % recource_patterns.size()];
    current_recource.set_player(&player);
}
void Game::check_vein()
{
    cout << "Vein: ";
    cout << "\nName: " << current_recource.get_name();
    cout << "\nDurability: " << current_recource.get_hp();
    cout << "\nToughness: " << current_recource.get_toughness();
    cout << "\n";
}
void Game::wait(int time_tick)
{
    add_tick(time_tick);
    if(mining_available_in_ticks != 0)
    {
        mining_available_in_ticks -= time_tick;
        
    }
    
    if(mining_available_in_ticks <= 0 && mining_available_in_cycles != 0)
    {
        mining_available_in_cycles -= 1;
        mining_available_in_ticks += TICKS_PER_CYCLE;
        return;
    }
    else if(mining_available_in_ticks < 0 && mining_available_in_cycles == 0)
    {
        mining_available_in_ticks = 0;
    }
}
void Game::add_tick(int amount)
{
    tick += amount;
    while(tick >= TICKS_PER_CYCLE)
    {
        tick -= TICKS_PER_CYCLE;
        cycle++;
    }
    show_time();
}
void Game::show_time()
{
    cout << "Current tick: " << tick << "/" << TICKS_PER_CYCLE << "\n";
    cout << "Current cycle: " << cycle << "\n";
}
Game::Game() : current_recource(recource_patterns[0])
{
    
}
bool Game::timer_exists(const string name)
{
    if(timers.size() == 0)
    {
        return false;
    }
    
    for(int i = 0; i < timers.size(); i++)
    {
        if(timers[i].get_name() == name)
        {
            return true;
        }
    }
    return false;
}
bool Game::can_mine()
{
    return mining;
}
string Game::get_choice()
{
    return current_choice;
}
int Game::get_tick()
{
    return tick;
}
int Game::get_cycle()
{
    return cycle;
}
int Game::get_mining_tick()
{
    return mining_available_in_ticks;
}
int Game::get_mining_cycle()
{
    return mining_available_in_cycles;
}
Recource Game::get_current_recource()
{
    return current_recource;
}
Player Game::get_player()
{
    return player;
}