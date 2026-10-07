#include "Game.hpp"

class Game
{
    private:
        string current_choice;
    public:
        void Welcome()
        {
            cout << "Welcome to the submarine game. Would you like a tutorial?\n";
            const string choices_text[2] = {"Yes", "No"};
            
        }   
};