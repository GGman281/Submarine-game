#include "Recources.hpp"
#include "Player.hpp"
#include "Items.hpp"

void Recource::damage_recource(float damage)
{
    if(hp < abs(damage))
    {
        recource_destroyed();
        return;
    }
    
    hp -= abs(damage)/toughness;
}
void Recource::recource_destroyed()
{
    this->~Recource();
}
float Recource::get_hp()
{
    return hp;
}
float Recource::get_toughness()
{
    return toughness;
}
Recource::~Recource()
{};