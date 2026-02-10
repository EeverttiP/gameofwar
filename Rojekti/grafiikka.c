/**
 * @file    grafiikka.c
 * @author  Eevertti Pylkkä
 * @date    2025-12-03
 * @version 1.5
 *
 * @brief   Game of War -pelin graafiset toiminnot ncurses-kirjastolla.
 *
 * @details Tämä moduuli sisältää kaikki grafiikkaan liittyvät aliohjelmat:
 *          valikon piirron, pelilaudan ruudukon piirtämisen ja ikkunoiden
 *          alustuksen ja tuhoamisen.
 */

#include <ncurses.h>
#include "game.h"

WINDOW *board_win; /**< Pelilaudan grafiikkaikkuna */
WINDOW *info_win;  /**< Tietopaneeli */
WINDOW *menu_win;  /**< Valikon ikkuna */

/**
 * @brief Alustaa valikkoikkunan.
 * @param items Valikkokohtien määrä.
 */
void gfx_menu_init(int items) 
{
    start_color();

    init_pair(10, COLOR_WHITE, COLOR_MAGENTA);
    init_pair(11, COLOR_BLACK, COLOR_MAGENTA);
    init_pair(12, COLOR_WHITE, COLOR_BLACK); 

    int win_h = items + 6;
    int win_w = 40;

    int y = (LINES - win_h) / 2;
    int x = (COLS - win_w) / 2;

    menu_win = newwin(win_h, win_w, y, x);
    wbkgd(menu_win, COLOR_PAIR(10));
    keypad(menu_win, TRUE);
}

/**
 * @brief Piirtää valikon ruudulle.
 *
 * @param selected Korostettuna oleva valikkokohta.
 * @param menu Valikkoelementtien taulukko.
 * @param menu_items Valikkokohtien määrä.
 * @param idx Jokaisen valikkokohdan nykyinen valintaindeksi.
 */
void gfx_menu_draw(int selected, MenuItem *menu, int menu_items, int *idx) 
{
    werase(menu_win);
    wbkgd(menu_win, COLOR_PAIR(10));

    wattron(menu_win, COLOR_PAIR(11));
    box(menu_win, 0, 0);
    wattroff(menu_win, COLOR_PAIR(11));

    mvwprintw(menu_win, 1, 2, "Simulation Settings");

    for (int i = 0; i < menu_items; i++) 
    {
        if (i == selected)
            wattron(menu_win, COLOR_PAIR(12));

        mvwprintw(menu_win, 3 + i, 2, "%s: %d",
                  menu[i].name,
                  menu[i].options[idx[i]]);

        if (i == selected)
            wattroff(menu_win, COLOR_PAIR(12));
    }

    wrefresh(menu_win);
}

/**
 * @brief Vapauttaa valikkoikkunan.
 */
void gfx_menu_end() 
{
    delwin(menu_win);
}

/**
 * @brief Alustaa pelin grafiikkaikkunat.
 */
void gfx_init() 
{
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);

    start_color();

    init_pair(1, COLOR_BLACK, COLOR_WHITE); 
    init_pair(2, COLOR_BLACK, COLOR_RED);   
    init_pair(3, COLOR_BLACK, COLOR_GREEN); 
    init_pair(4, COLOR_BLACK, COLOR_BLUE);  
    init_pair(5, COLOR_WHITE, COLOR_MAGENTA);

    int info_height = SPECIES + 4;
    int info_width = 28;

    info_win = newwin(info_height, info_width, 2, 0);
    wbkgd(info_win, COLOR_PAIR(5));
    box(info_win, 0, 0);
    wrefresh(info_win);

    int board_startx = info_width + 2;

    board_win = newwin(ROW + 2, COLUMN * 2 + 2, 2, board_startx);
    box(board_win, 0, 0);
    wrefresh(board_win);
}

/**
 * @brief Piirtää pelilaudan ruudukon ja solujen värit.
 */
void gfx_draw_board() 
{
    for (int r = 0; r < ROW; r++) 
    {
        for (int c = 0; c < COLUMN; c++) 
        {
            int id = board[r][c].current;
            int pair = 1;

            if (id == 1) pair = 2;
            else if (id == 2) pair = 3;
            else if (id == 3) pair = 4;

            wattron(board_win, COLOR_PAIR(pair));
            mvwprintw(board_win, r + 1, c * 2 + 1, "  ");
            wattroff(board_win, COLOR_PAIR(pair));
        }
    }
    wrefresh(board_win);
}

/**
 * @brief Vapauttaa kaikki grafiikan käyttämät ikkunat.
 */
void gfx_end() 
{
    delwin(board_win);
    delwin(info_win);
    endwin();
}
