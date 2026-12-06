#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifdef _WIN32
    #include <conio.h>
#else
    #include <termios.h>
    #include <unistd.h>
#endif

#include "mapa.h"
#include "pacman.h"
#include "fantasma.h"

void limpiarPantalla();
char leerTeclaMovimiento();
void pausarConsola();
void inicializarEntidades();
int verificarColision();
void reiniciarPosiciones();

int main() {
    srand((unsigned int)time(NULL));

    int opcion = 0;
    int salir = 0;

    while (!salir) {
        limpiarPantalla();
        printf("========================================\n");
        printf("            PACMAN EN CONSOLA           \n");
        printf("========================================\n");
        printf("1. Jugar\n");
        printf("2. Instrucciones\n");
        printf("3. Salir\n");
        printf("----------------------------------------\n");
        printf("Selecciona una opcion: ");

        if (scanf("%d", &opcion) != 1) {
            while (getchar() != '\n');
            opcion = 0;
        } else {
            while (getchar() != '\n');
        }

        switch (opcion) {
            case 1: {
                int repetirPartida = 1;

                while (repetirPartida) {
                    puntuacion = 0;
                    vidas = 3;
                    nivel = 1;
                    pacmanDir = 'D';

                    cargarMapaAleatorio();
                    inicializarEntidades();

                    int jugando = 1;
                    char tecla;

                    while (jugando) {
                        limpiarPantalla();
                        mostrarMapa();

                        if (puntosRestantes <= 0) {
                            printf("\nNIVEL %d COMPLETADO\n", nivel);
                            printf("Puntuacion actual: %d\n", puntuacion);
                            printf("Presiona cualquier tecla para avanzar al siguiente nivel...");
                            leerTeclaMovimiento();

                            nivel++;
                            pacmanDir = 'D';
                            cargarMapaAleatorio();
                            inicializarEntidades();
                            continue;
                        }

                        if (vidas <= 0) {
                            printf("\n========================================\n");
                            printf("               GAME OVER                \n");
                            printf("========================================\n");
                            printf("Nivel alcanzado:  %d\n", nivel);
                            printf("Puntuacion final: %d\n", puntuacion);
                            printf("----------------------------------------\n");
                            jugando = 0;
                            break;
                        }

                        printf("\nUsa W/A/S/D o Flechas para moverte | 'Q' para salir: ");
                        fflush(stdout);
                        tecla = leerTeclaMovimiento();

                        if (tecla == 'q' || tecla == 'Q') {
                            printf("\n\nPartida terminada.\n");
                            printf("Puntuacion final: %d\n", puntuacion);
                            jugando = 0;
                            break;
                        }

                        moverPacman(tecla);

                        if (verificarColision()) {
                            vidas--;
                            if (vidas > 0) {
                                reiniciarPosiciones();
                            }
                            continue;
                        }

                        moverFantasmas();

                        if (verificarColision()) {
                            vidas--;
                            if (vidas > 0) {
                                reiniciarPosiciones();
                            }
                        }
                    }

                    char respuesta;
                    printf("\nDeseas jugar de nuevo? (S/N): ");
                    scanf(" %c", &respuesta);
                    while (getchar() != '\n');

                    if (respuesta == 's' || respuesta == 'S') {
                        repetirPartida = 1;
                    } else {
                        repetirPartida = 0;
                    }
                }
                break;
            }

            case 2:
                limpiarPantalla();
                printf("========================================\n");
                printf("             INSTRUCCIONES              \n");
                printf("========================================\n");
                printf("- Muevete en tiempo real con W/A/S/D o las Flechas.\n");
                printf("- Come todos los puntos (.) para completar el nivel (+10 pts c/u).\n");
                printf("- Esquiva a los 4 fantasmas (F):\n");
                printf("  * Blinky: Te persigue directamente.\n");
                printf("  * Pinky:  Intenta emboscarte por delante.\n");
                printf("  * Inky:   Movimiento impredecible.\n");
                printf("  * Clyde:  Se acerca de lejos y huye cuando esta cerca.\n");
                printf("- Empiezas con 3 vidas. Si chocas, pierdes 1 vida y regresas al inicio.\n");
                printf("----------------------------------------\n");
                pausarConsola();
                break;

            case 3:
                printf("\nGracias por jugar. Saliendo...\n");
                salir = 1;
                break;

            default:
                printf("\nOpcion invalida. Intenta de nuevo.\n");
                pausarConsola();
                break;
        }
    }

    return 0;
}

void limpiarPantalla() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pausarConsola() {
    printf("\nPresiona ENTER para volver al menu...");
    getchar();
}

char leerTeclaMovimiento() {
    #ifdef _WIN32
        int c = _getch();
        if (c == 0 || c == 224) {
            int flecha = _getch();
            switch (flecha) {
                case 72: return 'W';
                case 80: return 'S';
                case 75: return 'A';
                case 77: return 'D';
            }
        }
        return (char)c;
    #else
        struct termios oldt, newt;
        char c;
        tcgetattr(STDIN_FILENO, &oldt);
        newt = oldt;
        newt.c_lflag &= ~(ICANON | ECHO);
        tcsetattr(STDIN_FILENO, TCSANOW, &newt);

        c = getchar();
        if (c == 27) {
            char seq1 = getchar();
            if (seq1 == '[') {
                char seq2 = getchar();
                tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
                switch (seq2) {
                    case 'A': return 'W';
                    case 'B': return 'S';
                    case 'D': return 'A';
                    case 'C': return 'D';
                }
            }
        }

        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        return c;
    #endif
}

void inicializarEntidades() {
    numFantasmas = 0;
    puntosRestantes = 0;

    for (int i = 0; i < FILAS; i++) {
        for (int j = 0; j < COLUMNAS; j++) {
            if (mapaActual[i][j] == '.') {
                puntosRestantes++;
            } else if (mapaActual[i][j] == 'C') {
                pacmanFila = i;
                pacmanCol = j;
                pacmanFilaIni = i;
                pacmanColIni = j;
            } else if (mapaActual[i][j] == 'F' && numFantasmas < MAX_FANTASMAS) {
                fanFila[numFantasmas] = i;
                fanCol[numFantasmas] = j;
                fanFilaIni[numFantasmas] = i;
                fanColIni[numFantasmas] = j;
                fanCeldaPrevia[numFantasmas] = ' ';
                numFantasmas++;
            }
        }
    }
}

int verificarColision() {
    for (int i = 0; i < numFantasmas; i++) {
        if (pacmanFila == fanFila[i] && pacmanCol == fanCol[i]) {
            return 1;
        }
    }
    return 0;
}

void reiniciarPosiciones() {
    mapaActual[pacmanFila][pacmanCol] = ' ';
    pacmanFila = pacmanFilaIni;
    pacmanCol = pacmanColIni;
    mapaActual[pacmanFila][pacmanCol] = 'C';

    for (int i = 0; i < numFantasmas; i++) {
        mapaActual[fanFila[i]][fanCol[i]] = fanCeldaPrevia[i];
        fanFila[i] = fanFilaIni[i];
        fanCol[i] = fanColIni[i];
        fanCeldaPrevia[i] = ' ';
        mapaActual[fanFila[i]][fanCol[i]] = 'F';
    }
}