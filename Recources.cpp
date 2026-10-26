#include "Recources.hpp"


Recource::Recource(string _id, string _name, float _hp, float _toughness, Item _item, int min, int max) : item(_item)
{
    id = _id;
    name = _name;
    hp = _hp;
    toughness = _toughness;
    item = _item;
    max_hp = hp;
    if(min != -1)
    {
        drop_min = min;
    }
    else
    {
        drop_min = 1;
    }
    
    if(max != -1)
    {
        drop_max = max;
    }
    else
    {
        drop_max = drop_min + 3;
    }
}
void Recource::damage_recource(float damage)
{
    if(hp < abs(damage))
    {
        hp = 0;
        return;
    }
    
    hp -= abs(damage)/toughness;
}
void Recource::recource_destroyed()
{
    item.set_amount(drop_min + rand() % (drop_max - drop_min + 1));
    player->set_item(item);
    this->~Recource();
}
void Recource::set_player(Player* _player)
{
    player = _player;
}
void Recource::set_drop(Item drop)
{
    item = drop;
}
void Recource::set_custom_hp(float custom_hp)
{
    hp = custom_hp;
}
float Recource::get_hp()
{
    return hp;
}
int Recource::get_max_hp()
{
    return max_hp;
}
float Recource::get_toughness()
{
    return toughness;
}
string Recource::get_name()
{
    return name;
}
string Recource::get_id() const
{
    return id;
}
Recource::~Recource()
{};