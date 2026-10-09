#include "Items.hpp"

int Item::get_amount()
{
    return amount;
};
string Item::get_id()
{
    return id;
};
void Item::set_amount(int amount)
{
    if(amount == 0)
    {
        this->~Item();
    }  
};
Item::~Item() {};