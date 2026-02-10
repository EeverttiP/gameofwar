/**
 * @file    game.h
 * @author  Eevertti Pylkkä
 * @date    2025-12-03
 * @version 1.5
 *
 * @brief   Pelin perusrakenteet, määrittelyt ja funktioiden esittelyt.
 *
 * @details Tämä otsikkotiedosto sisältää Game of War -pelin keskeiset
 *          tietorakenteet, vakiot, ikkunaviittaukset sekä loogisten ja
 *          graafisten aliohjelmien esittelyt. Varsinainen toteutus löytyy
 *          vastaavista .c-tiedostoista.
 */

#ifndef GAME_H
#define GAME_H

/* Includet */
#include <ncurses.h>

/* Definet */
#define ROW 50              /**< Pelilaudan rivimäärä */
#define COLUMN 120          /**< Pelilaudan sarakemäärä */
#define SPECIES 3           /**< Lajien määrä pelissä */

/**
 * @brief Solurakenne, jossa talletetaan nykyinen ja tuleva tila.
 */
struct cell {
    int current;   /**< Solun tämänhetkinen tila */
    int future;    /**< Solun seuraavan sukupolven tila */
};

/**
 * @brief Valikon yksittäistä valintaa kuvaava tietorakenne.
 */
typedef struct {
    const char *name;   /**< Valikkokohteen nimi */
    int *value;         /**< Osoitin valinnan arvoon */
    int options[5];     /**< Mahdolliset arvoasetukset */
    int opt_count;      /**< Kuinka monta arvoa on tarjolla */
} MenuItem;

/* Globaalit pelilaudat */
extern struct cell board[ROW][COLUMN];

/* Ikkunaviittaukset */
extern WINDOW *info_win;
extern WINDOW *menu_win;

/* Logiikka-funktiot */
void changeboard();
void mergeboard();
void countneighbors(int row, int col, int counts[SPECIES + 1]);
void randomspawn(int counts[SPECIES]);
void showpopulation(int generation);

/* Grafiikka-funktiot */
void gfx_init();
void gfx_draw_board();
void gfx_end();
void gfx_menu_init(int items);
void gfx_menu_draw(int selected, MenuItem *menu, int menu_items, int *idx);
void gfx_menu_end();

#endif
