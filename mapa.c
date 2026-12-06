#include <stdio.h>
#include <stdlib.h>
#include "mapa.h"

const char MAPA_1[FILAS][COLUMNAS] = {
    "####################",
    "#C...#..........#..#",
    "#.##.#.######.##.#.#",
    "#.#..............#.#",
    "#.#.##.###.###.##..#",
    "#......#F...#......#",
    "#####.##.###.##.####",
    "#........F.........#",
    "#####.##.###.##.####",
    "#......#...F#......#",
    "#.#.##.###.###.##..#",
    "#.#..............#.#",
    "#.##.#.######.##.#.#",
    "#....#..........#..#",
    "####################"
};

const char MAPA_2[FILAS][COLUMNAS] = {
    "####################",
    "#C........##.......#",
    "#.######.####.####.#",
    "#.#......#F......#.#",
    "#.#.####.#.####.##.#",
    "#...#....#....#....#",
    "###.#.#######.#.####",
    "#...#....F....#....#",
    "####.#.#######.#.###",
    "#....#....#....#...#",
    "#.##.####.#.####.#.#",
    "#.#......F#......#.#",
    "#.####.####.######.#",
    "#.......##.........#",
    "####################"
};

const char MAPA_3[FILAS][COLUMNAS] = {
    "####################",
    "#C....#......#....F#",
    "#.###.#.####.#.###.#",
    "#.#......##......#.#",
    "#.#.####.##.####.#.#",
    "#...#...F.......#..#",
    "##.##.########.##.##",
    "#........##........#",
    "##.##.########.##.##",
    "#..#.......F...#...#",
    "#.#.####.##.####.#.#",
    "#.#......##......#.#",
    "#.###.#.####.#.###.#",
    "#....F#......#.....#",
    "####################"
};

char mapaActual[FILAS][COLUMNAS];
int puntuacion = 0;
int vidas = 3;
int nivel = 1;
int puntosRestantes = 0;

void cargarMapaAleatorio() {
    int seleccion = rand() % 3;

    for (int i = 0; i < FILAS; i++) {
        for (int j = 0; j < COLUMNAS; j++) {
            if (seleccion == 0) {
                mapaActual[i][j] = MAPA_1[i][j];
            } else if (seleccion == 1) {
                mapaActual[i][j] = MAPA_2[i][j];
            } else {
                mapaActual[i][j] = MAPA_3[i][j];
            }
        }
    }
}

void mostrarMapa() {
    printf("Nivel: %d | Puntuacion: %d | Vidas: %d | Puntos restantes: %d\n\n",
           nivel, puntuacion, vidas, puntosRestantes);
    for (int i = 0; i < FILAS; i++) {
        printf("%s\n", mapaActual[i]);
    }
}

int esMovimientoValido(int nuevaFila, int nuevaColumna) {
    if (nuevaFila < 0 || nuevaFila >= FILAS || nuevaColumna < 0 || nuevaColumna >= COLUMNAS - 1) {
        return 0;
    }
    if (mapaActual[nuevaFila][nuevaColumna] == '#') {
        return 0;
    }
    return 1;
}