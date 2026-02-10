/**
 * @file    logiikka.c
 * @author  Eevertti Pylkkä
 * @date    2025-12-03
 * @version 1.5
 *
 * @brief   Game of War -pelin logiikkafunktiot.
 *
 * @details Tämä moduuli sisältää naapurilaskennan, seuraavan sukupolven
 *          muodostamisen, tallennuksen pelilaudalle sekä alkupopulaatioiden
 *          satunnaisen generoinnin.
 */

#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include "game.h"

struct cell board[ROW][COLUMN] = {0}; /**< Pelilauta */

/**
 * @brief Laskee solun ympärillä olevien lajien määrät.
 *
 * @param row Solun rivi.
 * @param col Solun sarake.
 * @param counts Taulukko, johon tallennetaan lajikohtaiset naapurimäärät.
 */
void countneighbors(int row, int col, int counts[SPECIES + 1]) 
{
    for (int i = 0; i <= SPECIES; i++)
        counts[i] = 0;

    for (int dr = -1; dr <= 1; dr++)
    {
        for (int dc = -1; dc <= 1; dc++)
        {
            if (dr == 0 && dc == 0)
                continue;

            int r = row + dr;
            int c = col + dc;

            if (r >= 0 && r < ROW && c >= 0 && c < COLUMN)
            {
                int id = board[r][c].current;
                if (id >= 1 && id <= SPECIES)
                    counts[id]++;
            }
        }
    }
}

/**
 * @brief Laskee jokaiselle solulle sen tulevan tilan.
 */
void changeboard() 
{
    for (int r = 0; r < ROW; r++)
    {
        for (int c = 0; c < COLUMN; c++)
        {
            int counts[SPECIES + 1];
            countneighbors(r, c, counts);

            int total = 0, dominant = 0, max = 0;

            for (int s = 1; s <= SPECIES; s++)
            {
                total += counts[s];
                if (counts[s] > max)
                {
                    max = counts[s];
                    dominant = s;
                }
            }

            int current = board[r][c].current;

            if (current > 0)
                board[r][c].future = (total == 2 || total == 3) ? current : 0;

            else
                board[r][c].future = (total == 3) ? dominant : 0;
        }
    }
}

/**
 * @brief Päivittää tulevan sukupolven nykyiseksi.
 */
void mergeboard() 
{
    for (int r = 0; r < ROW; r++)
        for (int c = 0; c < COLUMN; c++)
            board[r][c].current = board[r][c].future;
}

/**
 * @brief Luo satunnaisia populaatiokeskittymiä jokaiselle lajille.
 *
 * @param counts Lajikohtaiset aloitusmäärät.
 */
void randomspawn(int counts[SPECIES]) 
{
    int sectionWidth = COLUMN / SPECIES;

    for (int s = 0; s < SPECIES; s++)
    {
        int remaining = counts[s];
        int startCol = s * sectionWidth;
        int endCol = (s == SPECIES - 1) ? COLUMN - 1 : (startCol + sectionWidth - 1);

        while (remaining > 0)
        {
            int centerR = rand() % ROW;
            int centerC = startCol + rand() % (endCol - startCol + 1);

            int blobSize = (rand() % 10) + 5;
            if (blobSize > remaining)
                blobSize = remaining;

            for (int n = 0; n < blobSize; n++)
            {
                int radius = 3 + rand() % 4;
                int r = centerR + (rand() % (radius * 2 + 1)) - radius;
                int c = centerC + (rand() % (radius * 2 + 1)) - radius;

                if (r >= 0 && r < ROW && c >= startCol && c <= endCol)
                    board[r][c].current = s + 1;
            }
            remaining -= blobSize;
        }
    }
}

/**
 * @brief Näyttää populaatiotiedot info-paneelissa.
 *
 * @param generation Nykyinen sukupolvi.
 */
void showpopulation(int generation) 
{
    int pop[SPECIES + 1] = {0};

    for (int r = 0; r < ROW; r++)
        for (int c = 0; c < COLUMN; c++)
            if (board[r][c].current >= 1 && board[r][c].current <= SPECIES)
                pop[board[r][c].current]++;

    werase(info_win);
    wbkgd(info_win, COLOR_PAIR(5));
    box(info_win, 0, 0);

    mvwprintw(info_win, 1, 2, "Generation: %d", generation);

    for (int s = 1; s <= SPECIES; s++)
    {
        wattron(info_win, COLOR_PAIR(s + 1));
        mvwprintw(info_win, s + 1, 2, "  ");
        wattroff(info_win, COLOR_PAIR(s + 1));

        mvwprintw(info_win, s + 1, 5, "Species %d: %d", s, pop[s]);
    }

    wrefresh(info_win);
}
