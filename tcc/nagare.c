#include "api.h"
#include "nagare.h"
#include "user.c"

void enemy() //stage goto ni
{
    static int n = 0;
    n++;
    if(n%2 == 1)
    {
        pon.action = ATTACK;
    }
    else
    {
        pon.action = IDLE;
    }
}

void turn_simulate()
{
    switch(pon.action)
    {
        case ATTACK:
        if(hero.action != DEFEND)
        {
            SGAMEOVER();
            break;
        }
        else if(hero.action == DEFEND)
        {
            SDEFEND();
            break;
        }
        break;


        case DEFEND:
        break;

        case IDLE:
        if(hero.action == ATTACK)
        {
            SATTACK();
        }
        else
        {
            SIDLE();
        }
        break;

        default:
        printf("bugg simulate turn");
        break;
    }
}



void loop()
{
    switch(state)
    {
        case RUN:
            enemy();
            action();
            turn_simulate();
            return;
            break;
        
        case CLEAR:
        return;
        break;
        
        case GAMEOVER:
        return;
        break;

        case TIMEUP:
        STIMEUP();
        state =GAMEOVER;
        break;
        
        default:
        state = GAMEOVER;
        printf("bugg\n");
        break;

    }
    return;
}


int main(int argc, char** argv)
{

   // use appropriate location if you are using MacOS or Linux
   fptr = fopen("./output.txt","w");

    pon.hp = 10;
    hero.hp =30;
    pon.action =IDLE;
    hero.action= IDLE;
    state = RUN;
    while(state != GAMEOVER && hero.hp >=0)
    {
        loop();
        hero.hp--;
        if(hero.hp== 0)
        {
            state = TIMEUP;
        }

        if(state == CLEAR)
        {
            hero.hp = -1;
            break;
        }
    }

    fclose(fptr);
}