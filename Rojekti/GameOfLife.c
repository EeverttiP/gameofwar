/**
 * @file    GameOfLife.c
 * @author  Eevertti Pylkkä
 * @date    2025-12-03
 * @version 1.5
 *
 * @brief   Game of War -simulaation pääohjelma ja valikkorakenteet.
 *
 * @details Tämä tiedosto sisältää ohjelman pääsilmukan, valikon käsittelyn ja
 *          pelin käynnistykseen liittyvät toiminnot. Varsinainen logiikka ja
 *          grafiikka on hajautettu omiin moduuleihinsa.
 */

#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>
#include "game.h"

#define MENU_ITEMS (2 + SPECIES) /**< Valikon kohtien kokonaismäärä */

/**
 * @brief Ohjelman pääfunktio.
 *
 * @details Hoitaa valikkorakenteet, käyttäjän syötteet, alustukset,
 *          simulaation pääsilmukan ja lopuksi ikkunoiden purkamisen.
 *
 * @return 0 kun ohjelma päättyy normaalisti.
 */
int main() 
{
    int generations = 100;   /**< Sukupolvien määrä */
    int speed_ms = 100;      /**< Viive millisekunteina */
    int spawnCounts[SPECIES]; /**< Jokaisen lajin aloituspopulaatio */

    for (int i = 0; i < SPECIES; i++)
        spawnCounts[i] = 100;

    /* Ncurses-asetukset */
    initscr();
    noecho();
    cbreak();
    curs_set(0);
    keypad(stdscr, TRUE);

    MenuItem menu[MENU_ITEMS];

    int gen_opts[] = {50, 100, 500};
    int speed_opts[] = {50, 100, 200, 500};
    int pop_opts[]   = {100, 200, 300, 500};

    /* Valikkoasetusten täyttö */
    menu[0].name = "Generations";
    menu[0].value = &generations;
    menu[0].opt_count = 3;
    for (int i = 0; i < 3; i++)
        menu[0].options[i] = gen_opts[i];

    menu[1].name = "Speed (ms)";
    menu[1].value = &speed_ms;
    menu[1].opt_count = 4;
    for (int i = 0; i < 4; i++)
        menu[1].options[i] = speed_opts[i];

    for (int i = 0; i < SPECIES; i++) 
    {
        static char namebuf[20];
        sprintf(namebuf, "Species %d cells", i + 1);
        menu[2 + i].name = strdup(namebuf);
        menu[2 + i].value = &spawnCounts[i];
        menu[2 + i].opt_count = 4;
        for (int j = 0; j < 4; j++)
            menu[2 + i].options[j] = pop_opts[j];
    }

    /* Valikon piirto */
    gfx_menu_init(MENU_ITEMS);

    int selected = 0;
    int idx[MENU_ITEMS] = {0};

    while (1)
    {
        gfx_menu_draw(selected, menu, MENU_ITEMS, idx);

        int ch = wgetch(menu_win);

        if (ch == KEY_UP)
            selected = (selected - 1 + MENU_ITEMS) % MENU_ITEMS;

        else if (ch == KEY_DOWN)
            selected = (selected + 1) % MENU_ITEMS;

        else if (ch == KEY_LEFT)
        {
            idx[selected] = (idx[selected] - 1 + menu[selected].opt_count) %
                            menu[selected].opt_count;
            *menu[selected].value = menu[selected].options[idx[selected]];
        }
        else if (ch == KEY_RIGHT)
        {
            idx[selected] = (idx[selected] + 1) % menu[selected].opt_count;
            *menu[selected].value = menu[selected].options[idx[selected]];
        }
        else if (ch == 10 || ch == KEY_ENTER)
            break;
    }

    gfx_menu_end();

    clear();
    refresh();

    randomspawn(spawnCounts);

    gfx_init();
    curs_set(0);

    /* Varsinainen simulaatio */
    for (int g = 0; g < generations; g++)
    {
        gfx_draw_board();
        showpopulation(g + 1);
        changeboard();
        mergeboard();
        usleep(speed_ms * 1000);
    }

    mvprintw(ROW + 5, 2, "Simulation complete! Press any key to exit...");
    getch();

    gfx_end();
    endwin();

    return 0;
}
