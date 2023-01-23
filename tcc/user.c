#include "api.h"

void action()
{
    //ユーザーが編集
    if(pon.action == ATTACK)
    {
        hero.action = DEFEND;
    }
    else if(pon.action == IDLE)
    {
        hero.action = ATTACK;
    }
}