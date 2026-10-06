#include "Global.hpp"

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
    if(options.size() == 0 || options.size() < non_standard_characters.size())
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