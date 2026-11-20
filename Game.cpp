#include "Game.hpp"
#include "Save.hpp"
#include "Craft.hpp"



// Game interaction functions
void Game::Welcome()
{
    cout << "Welcome to the submarine game. Would you like a tutorial?\n";
    const string choices_text[2] = {"Yes", "No"};
    display_options_horizontal(choices_text);
    cout << "\n";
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
        if(!can_mine())
        {
            int cycles_of_mining_left = floor(get_mining_timer().get_ticks_left()/TICKS_PER_CYCLE);
            int ticks_of_mining_left = get_mining_timer().get_ticks_left() - TICKS_PER_CYCLE * cycles_of_mining_left;
            
            cout << "\nStill mining... \n";
            cout << "Ticks of mining left: " << ticks_of_mining_left << "\n";
            cout << "Cycles of mining left: " << cycles_of_mining_left << "\n\n";
        }
        
        cout << "Action: ";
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
            cout << "Check vein: \n";
            check_vein();
        }
        else if(get_choice() == "4")
        {
            cout << "Inventory: \n";
            player.display_inventory(); 
        }
        else if(get_choice() == "5")
        {
            cout << "Craft: \n";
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
            craft_items[option].start_craft(player, craft_items[option]);
        }
        else if(get_choice() == "6")
        {
            cout << "Save.\n";
            Save_manager save;
            save.save(*this);
            cout << "Game saved.\n";
        }
        else
        {
            cout << "None. Wrong input\n";
        }
    }
    
    
}
void Game::mine()
{
    if(!timer_exists("mining"))
    {
        cout << "Mining available! \n";
        Timer mining_timer(current_recource.get_max_hp(), "mining");
        timers.push_back(mining_timer);
        return;
    }
    
    if(can_mine())
    {
        cout << "Mined. Durability decreased! \n";
        current_recource.damage_recource(player.get_damage());
        get_mining_timer().set_time(current_recource.get_max_hp());
        get_mining_timer().reset();
    }
    if(current_recource.get_hp() == 0)
    {
        current_recource.recource_destroyed();
        regenerate_recource();
        get_mining_timer().set_time(current_recource.get_max_hp());
        get_mining_timer().reset();
    }
    
}
void Game::wait(int time_tick)
{
    add_tick(time_tick);    
    for(int i = 0; i < timers.size(); i++)
    {
        timers[i].tick();
    }
    for(int i = 0; i < craft_timers.size(); i++)
    {
        if(craft_timers[i].timer.get_ticks_left() == 0)
        {
            finish_craft(craft_timers[i].recipe);
            cout << "Item: " << craft_timers[i].recipe.get_result().get_name() << " has been crafted!\n";
            return;
        }
        cout << "Item: " << craft_timers[i].recipe.get_result().get_name() << " is being crafted... " << craft_timers[i].timer.get_ticks_left() << " Ticks left.\n";
        craft_timers[i].timer.tick();
    }
}
void Game::check_vein()
{
    cout << "Vein: ";
    cout << "\nName: " << current_recource.get_name();
    cout << "\nDurability: " << current_recource.get_hp();
    cout << "\nToughness: " << current_recource.get_toughness();
    cout << "\n";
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




// Game engine related
Game::Game() : current_recource(recource_patterns[0]) {}
void Game::load_game(int time_ticks, int time_cycles, Recource load_recource, vector<Timer> load_timers, Player load_player, vector<Active_craft_timer> active_crafts)
{
    tick = time_ticks;
    cycle = time_cycles;
    current_recource = load_recource;
    timers = load_timers;
    player = load_player;
    craft_timers = active_crafts;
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
void Game::regenerate_recource()
{
    current_recource = recource_patterns[rand() % recource_patterns.size()];
    current_recource.set_player(&player);
}
void Game::finish_craft(Craft_item _craft_item)
{
    _craft_item.craft(player, _craft_item);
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
    Timer mining_timer = get_mining_timer();
    if(mining_timer.get_name() == "notfound")
    {
        return false;
    }
    if(mining_timer.get_ticks_left() > 0)
    {
        return false;
    }
    return true;
}

int Game::get_tick()
{
    return tick;
}
int Game::get_cycle()
{
    return cycle;
}

Timer& Game::get_mining_timer()
{
    for(int i = 0; i < timers.size() ; i++)
    {
        if(timers[i].get_name() == "mining")
        {
            return timers[i];
        }
    }
    return error_timer_not_found;
}

string Game::get_choice()
{
    return current_choice;
}

Recource Game::get_current_recource()
{
    return current_recource;
}

Player Game::get_player()
{
    return player;
}