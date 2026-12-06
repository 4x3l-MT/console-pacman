#include <stdlib.h>
#include "mapa.h"
#include "pacman.h"
#include "fantasma.h"

int numFantasmas = 0;
int fanFila[MAX_FANTASMAS];
int fanCol[MAX_FANTASMAS];
int fanFilaIni[MAX_FANTASMAS];
int fanColIni[MAX_FANTASMAS];
char fanCeldaPrevia[MAX_FANTASMAS];

void moverHaciaObjetivo(int idx, int objFila, int objCol) {
    int df[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};

    int mejorFila = fanFila[idx];
    int mejorCol = fanCol[idx];
    int menorDistancia = 99999;
    int hayMovimiento = 0;

    for (int i = 0; i < 4; i++) {
        int nf = fanFila[idx] + df[i];
        int nc = fanCol[idx] + dc[i];

        if (esMovimientoValido(nf, nc) && mapaActual[nf][nc] != 'F') {
            int dist = abs(nf - objFila) + abs(nc - objCol);
            if (dist < menorDistancia) {
                menorDistancia = dist;
                mejorFila = nf;
                mejorCol = nc;
                hayMovimiento = 1;
            }
        }
    }

    if (hayMovimiento) {
        mapaActual[fanFila[idx]][fanCol[idx]] = fanCeldaPrevia[idx];

        if (mapaActual[mejorFila][mejorCol] == 'C') {
            fanCeldaPrevia[idx] = ' ';
        } else {
            fanCeldaPrevia[idx] = mapaActual[mejorFila][mejorCol];
        }

        fanFila[idx] = mejorFila;
        fanCol[idx] = mejorCol;
        mapaActual[mejorFila][mejorCol] = 'F';
    }
}

void moverAleatorio(int idx) {
    int df[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};

    int validos[4];
    int totalValidos = 0;

    for (int i = 0; i < 4; i++) {
        int nf = fanFila[idx] + df[i];
        int nc = fanCol[idx] + dc[i];
        if (esMovimientoValido(nf, nc) && mapaActual[nf][nc] != 'F') {
            validos[totalValidos] = i;
            totalValidos++;
        }
    }

    if (totalValidos > 0) {
        int dir = validos[rand() % totalValidos];
        int nf = fanFila[idx] + df[dir];
        int nc = fanCol[idx] + dc[dir];

        mapaActual[fanFila[idx]][fanCol[idx]] = fanCeldaPrevia[idx];

        if (mapaActual[nf][nc] == 'C') {
            fanCeldaPrevia[idx] = ' ';
        } else {
            fanCeldaPrevia[idx] = mapaActual[nf][nc];
        }

        fanFila[idx] = nf;
        fanCol[idx] = nc;
        mapaActual[nf][nc] = 'F';
    }
}

void moverFantasmas() {
    for (int i = 0; i < numFantasmas; i++) {
        if (i == 0) {
            moverHaciaObjetivo(i, pacmanFila, pacmanCol);
        } else if (i == 1) {
            int targetFila = pacmanFila;
            int targetCol = pacmanCol;
            if (pacmanDir == 'W') targetFila -= 3;
            else if (pacmanDir == 'S') targetFila += 3;
            else if (pacmanDir == 'A') targetCol -= 3;
            else if (pacmanDir == 'D') targetCol += 3;

            moverHaciaObjetivo(i, targetFila, targetCol);
        } else if (i == 2) {
            int targetFila = pacmanFila + (pacmanFila - fanFila[0]);
            int targetCol = pacmanCol + (pacmanCol - fanCol[0]);
            moverHaciaObjetivo(i, targetFila, targetCol);
        } else {
            int dist = abs(fanFila[i] - pacmanFila) + abs(fanCol[i] - pacmanCol);
            if (dist > 5) {
                moverHaciaObjetivo(i, pacmanFila, pacmanCol);
            } else {
                moverAleatorio(i);
            }
        }
    }
}