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


template<size_t options_length, size_t non_standard_characters_length>
void display_options_horizontal(const string (&options)[options_length], const string (&non_standard_characters)[non_standard_characters_length])
{
    if(options_length < non_standard_characters_length)
    {
        cout << "Display error \nOptions size: " << options_length << "\nNon_standard_character size:" << non_standard_characters_length;
        return;
    }
    
    if(non_standard_characters_length == 0)
    {
        for(int i = 0; i < options_length; i++)
        {
            cout << i+1 << ") " << options[i];
            if(i == options_length - 1)
            {
                return; //change to break if new code gets added after this for loop
            }
            cout << "  |  ";
        }
    }
}

template<size_t options_length, size_t non_standard_characters_length>
void display_options_vertical(const string (&options)[options_length], const string (&non_standard_characters)[non_standard_characters_length])
{
    if(options_length == 0 || options_length < non_standard_characters_length)
    {
        cout << "Display error \nOptions size: " << options_length << "\nNon_standard_character size:" << non_standard_characters_length;
        return;
    }
    
    if(non_standard_characters_length == 0)
    {
        for(int i = 0; i < options_length; i++)
        {
            cout << i+1 << ") " << options[i] << "\n";
        }
    }
    else
    {
        for(int i = 0; i < options_length; i++)
        {
            cout << non_standard_characters[i] << ") " << options[i] << "\n";
        }
    }
}