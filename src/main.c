
#include <pspkernel.h>
#include <pspdebug.h>
#include <pspctrl.h>
#include <pspdisplay.h>
#include <stdio.h>
#include <string.h>

PSP_MODULE_INFO("Pocket Wrestling", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

#define W 32
#define H 15

int playerX = 8, enemyX = 22;
int playerHP = 100, enemyHP = 100;
int finisher = 0;
int chair = 1;
int chairX = 25;
int running = 1;
int frame = 0;
char message[64] = "FIGHT!";

void drawBar(const char *name, int hp)
{
    printf("%s [", name);
    for (int i = 0; i < 20; i++)
        printf(i < hp / 5 ? "#" : "-");
    printf("] %d\n", hp);
}

int main(void)
{
    pspDebugScreenInit();

    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);

    SceCtrlData pad;
    unsigned int oldButtons = 0;

    while (running)
    {
        sceCtrlReadBufferPositive(&pad, 1);
        unsigned int pressed = pad.Buttons & ~oldButtons;
        oldButtons = pad.Buttons;

        if (pressed & PSP_CTRL_START)
        {
            playerHP = enemyHP = 100;
            finisher = 0;
            playerX = 8;
            enemyX = 22;
            strcpy(message, "NEW MATCH!");
        }

        if (pad.Buttons & PSP_CTRL_LEFT)
            if (playerX > 2) playerX--;

        if (pad.Buttons & PSP_CTRL_RIGHT)
            if (playerX < W - 3) playerX++;

        if (pressed & PSP_CTRL_CROSS)
        {
            if (playerX - enemyX < 4 &&
                enemyX - playerX < 4)
            {
                enemyHP -= 5;
                finisher += 10;
                strcpy(message, "PUNCH!");
            }
        }

        if (pressed & PSP_CTRL_SQUARE)
        {
            if (playerX - enemyX < 5 &&
                enemyX - playerX < 5)
            {
                enemyHP -= 8;
                finisher += 15;
                strcpy(message, "KICK!");
            }
        }

        if (pressed & PSP_CTRL_CIRCLE)
        {
            if (playerX - enemyX < 3 &&
                enemyX - playerX < 3)
            {
                enemyHP -= 12;
                finisher += 20;
                strcpy(message, "GRAPPLE!");
            }
        }

        if (pressed & PSP_CTRL_TRIANGLE && finisher >= 100)
        {
            if (playerX - enemyX < 5 &&
                enemyX - playerX < 5)
            {
                enemyHP -= 35;
                finisher = 0;
                strcpy(message, "SIGNATURE FINISHER!");
            }
        }

        if (pressed & PSP_CTRL_RTRIGGER && chair)
        {
            if (playerX - chairX < 4 &&
                chairX - playerX < 4)
            {
                chair = 0;
                strcpy(message, "CHAIR PICKED UP!");
            }
            else if (!chair && playerX - enemyX < 5 &&
                     enemyX - playerX < 5)
            {
                enemyHP -= 20;
                chair = 1;
                strcpy(message, "CHAIR ATTACK!");
            }
        }

        if (enemyHP < 0) enemyHP = 0;
        if (playerHP < 0) playerHP = 0;
        if (finisher > 100) finisher = 100;

        frame++;

        if (frame % 35 == 0 && enemyHP > 0 && playerHP > 0)
        {
            if (enemyX > playerX + 1) enemyX--;
            else if (enemyX < playerX - 1) enemyX++;

            if (enemyX - playerX < 3 &&
                playerX - enemyX < 3)
            {
                playerHP -= 5;
                strcpy(message, "OPPONENT ATTACKS!");
            }
        }

        pspDebugScreenClear();
        pspDebugScreenSetXY(5, 0);
        printf("       POCKET WRESTLING\n");
        printf("================================\n");

        drawBar("YOU     ", playerHP);
        drawBar("RIVAL   ", enemyHP);

        printf("\nFINISHER: [");
        for (int i = 0; i < 10; i++)
            printf(i < finisher / 10 ? "#" : "-");
        printf("]\n\n");

        printf("        RING\n");
        printf("  +--------------------------+\n");

        for (int y = 0; y < 7; y++)
        {
            printf("  |                          |\n");
        }

        printf("  +--------------------------+\n\n");

        printf("  YOU: %d       RIVAL: %d\n", playerX, enemyX);

        printf("\n  %s\n", message);

        printf("\nCONTROLS:\n");
        printf("D-PAD: MOVE\n");
        printf("X: PUNCH   SQUARE: KICK\n");
        printf("O: GRAPPLE TRIANGLE: FINISHER\n");
        printf("R: CHAIR   START: RESTART\n");

        if (enemyHP == 0)
            printf("\n*** YOU WIN! ***\n");

        if (playerHP == 0)
            printf("\n*** YOU LOST! ***\n");

        sceDisplayWaitVblankStart();
    }

    sceKernelExitGame();
    return 0;
}
