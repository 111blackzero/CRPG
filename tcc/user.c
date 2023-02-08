#include "api.h"

void action()
{
    //ユーザーが編集
    if(pon.action == ATTACK)
    {
        hero.action = IDLE;
    }
    else if(pon.action == DEFEND)
    {
        hero.action = IDLE;
    }
    else if (pon.action == IDLE)
    {
        hero.action = IDLE;
    }
}