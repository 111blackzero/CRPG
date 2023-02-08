#ifndef CRPG_API
#define CRPG_API

#include "stdio.h"
#include "string.h"


FILE *fptr;

enum GameStates{
    RUN,CLEAR,GAMEOVER,TIMEUP
};

enum actions{
    ATTACK,DEFEND,IDLE,CHARGE,MAGIC
};

struct entity{
    int action ;
    int hp ;
    int charge;
}pon,hero;



int state =RUN;

void SATTACK()
{
    pon.hp --;
    if(pon.hp ==0)
    {
        state = CLEAR;
        //file
        char output[] = "DEAD,CLEAR,0";
        printf("%s\n",output);
        fprintf(fptr,"%s\n",output);
    }
    else
    {
        //file output
        char output[] = "IDLE,ATTACKED,";
    printf("%s",output);
    printf("%d\n",pon.hp);
    fprintf(fptr,"%s",output);
    fprintf(fptr,"%d\n",pon.hp);
    }

    return;
}

void SDEFEND()
{
    //file
    char output[] = "ATTACK,DEFENDED,";
    /* char buffer[10];
    snprintf(buffer, 10, "%d", pon.hp);
    strcat(output,buffer);
    */
    printf("%s",output);
    printf("%d\n",pon.hp);
    
    fprintf(fptr,"%s",output);
    fprintf(fptr,"%d\n",pon.hp);

}


void SGAMEOVER()
{
    state = GAMEOVER;
    //file
    char output[] = "ATTACK,DEAD,";
    printf("%s",output);
    printf("%d\n",pon.hp);
    fprintf(fptr,"%s",output);
    fprintf(fptr,"%d\n",pon.hp);
    return;
}

void SIDLE()
{
    //file
    char output[] = "IDLE,IDLE,";
    printf("%s",output);
    printf("%d\n",pon.hp);
    fprintf(fptr,"%s",output);
    fprintf(fptr,"%d\n",pon.hp);

    return;
}

void SCOUNTER_GAMEOVER()
{
    state = GAMEOVER;
    //file
    char output[] = "DEFEND,COUNTER_DEAD,";
    printf("%s", output);
    printf("%d\n", pon.hp);
    fprintf(fptr, "%s", output);
    fprintf(fptr, "%d\n", pon.hp);
    return;
}

void SCOUNTER_DEFEND()
{
    //file
    char output[] = "DEFEND,DEFENDED,";
    printf("%s", output);
    printf("%d\n", pon.hp);
    fprintf(fptr, "%s", output);
    fprintf(fptr, "%d\n", pon.hp);

    return;
}

void SCOUNTER_IDLE()
{
    //file
    char output[] = "DEFEND,IDLE,";
    printf("%s", output);
    printf("%d\n", pon.hp);
    fprintf(fptr, "%s", output);
    fprintf(fptr, "%d\n", pon.hp);

    return;
}

void STIMEUP()
{
    state = TIMEUP;
    //file
    char output[] = "ATTACK,DEAD,";
    printf("%s",output);
    printf("%d\n",pon.hp);
    fprintf(fptr,"%s",output);
    fprintf(fptr,"%d\n",pon.hp);
    return;
}

#endif