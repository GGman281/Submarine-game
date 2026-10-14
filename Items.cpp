#include "Items.hpp"


Item::Item(string _id, string _name, int am)
{
    amount = am;
    id = _id;
    name = _name;
}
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
string Item::get_name()
{
    return name;
}
Item::~Item() {};