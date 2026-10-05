#include "Menu.hpp"

class Menu
{
    private:
        int choice;
    public:
        void set_choice(int choice_number)
        {
            choice = choice_number;
        };
        void prompt_choice()
        {
        
        };
        void choice_error()
        {
            
        };
        int get_choice()
        {
           return choice; 
        }
};

