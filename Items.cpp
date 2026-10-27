#include "Items.hpp"


Item::Item(string _id, string _name, int am)
{
    amount = am;
    id = _id;
    name = _name;
}
int Item::get_amount() const
{
    return amount;
};
string Item::get_id() const
{
    return id;
};
void Item::set_amount(int _amount)
{
    if(_amount == 0)
    {
        this->~Item();
        return;
    }  
    amount = _amount;
};
string Item::get_name()
{
    return name;
}
Item::~Item() {};