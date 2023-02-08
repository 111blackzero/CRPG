#include "api.h"
#include "nagare.h"
#include "user.c"
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>


void enemy() //stage goto ni
{
    static bool seeded = false;
    if (seeded != true)
    {
        srand(11197);   // Initialization, should only be called once.

        seeded = true;
    }
    
    int k = rand();
    printf("%d\n", k);
    if ( k% 4 == 0)
    {
        pon.action = DEFEND;
    }
    else if(k % 2 == 0 || k%3 == 0)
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
        if (hero.action == ATTACK)
        {
            SCOUNTER_GAMEOVER();
            break;
        }
        else if(hero.action == DEFEND){
            SCOUNTER_DEFEND();
            break;
        }
        else {
            SCOUNTER_IDLE();
            break;
        }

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

    pon.hp = 5;
    hero.hp =20;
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