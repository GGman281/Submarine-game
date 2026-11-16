#include "Global.hpp"

Timer error_timer_not_found = Timer(0, "notfound");

vector<Craft_item> craft_items;
vector<Timer> timers;
vector<Active_craft_timer> craft_timers;

void display_options_horizontal(vector<string> options, vector<string> non_standard_characters)
{
    if(options.size() == 0 || options.size() < non_standard_characters.size())
    {
        cout << "Display error \nOptions size: " << options.size() << "\nNon_standard_character size:" << non_standard_characters.size();
        return;
    }
    
    if(non_standard_characters.size() == 0)
    {
        for(int i = 0; i < options.size(); i++)
        {
            cout << i+1 << ") " << options[i];
            if(i == options.size() - 1)
            {
                return; //change to break if new code gets added after this for loop
            }
            cout << "  |  ";
            
        }
    }
}

void display_options_vertical(vector<string> options, vector<string> non_standard_characters)
{
    if(options.size() < non_standard_characters.size())
    {
        cout << "Display error \nOptions size: " << options.size() << "\nNon_standard_character size:" << non_standard_characters.size();
        return;
    }
    
    if(non_standard_characters.size() == 0)
    {
        for(int i = 0; i < options.size(); i++)
        {
            cout << i+1 << ") " << options[i] << "\n";
        }
    }
}

void clear()
{
    #if defined _WIN32
        system("cls");
    #elif defined (__LINUX__) || defined(__gnu_linux__) || defined(__linux__)
        cout<< u8"\033[2J\033[1;1H"; //Using ANSI Escape Sequences 
    #elif defined (__APPLE__)
        system("clear");
    #endif
}