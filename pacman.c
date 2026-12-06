#include "mapa.h"
#include "pacman.h"

int pacmanFila = 1;
int pacmanCol = 1;
int pacmanFilaIni = 1;
int pacmanColIni = 1;
char pacmanDir = 'D';

void moverPacman(char direccion) {
    int nuevaFila = pacmanFila;
    int nuevaCol = pacmanCol;

    if (direccion == 'w' || direccion == 'W') {
        nuevaFila--;
        pacmanDir = 'W';
    } else if (direccion == 's' || direccion == 'S') {
        nuevaFila++;
        pacmanDir = 'S';
    } else if (direccion == 'a' || direccion == 'A') {
        nuevaCol--;
        pacmanDir = 'A';
    } else if (direccion == 'd' || direccion == 'D') {
        nuevaCol++;
        pacmanDir = 'D';
    } else {
        return;
    }

    if (esMovimientoValido(nuevaFila, nuevaCol)) {
        if (mapaActual[nuevaFila][nuevaCol] == '.') {
            puntuacion += 10;
            puntosRestantes--;
        }

        mapaActual[pacmanFila][pacmanCol] = ' ';
        pacmanFila = nuevaFila;
        pacmanCol = nuevaCol;
        mapaActual[pacmanFila][pacmanCol] = 'C';
    }
}