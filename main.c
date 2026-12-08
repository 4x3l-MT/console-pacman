/* 
   ============================================================
   PROYECTO FINAL - LOGICA DE PROGRAMACION I
   PACMAN EN CONSOLA (SIMPLIFICADO)
   Integrantes: Rafael Macías Macías  y  Axel Mitchelle Alcalá Rodríguez
   Lenguaje: C 
   ============================================================ 
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#ifdef _WIN32
    #include <conio.h>      /* _getch(): lee una tecla sin esperar ENTER */
#else
    #include <termios.h>    /* modo no canonico en Linux / macOS */
    #include <unistd.h>
#endif

// --- CONSTANTES
#define FILAS 15
#define COLUMNAS 21
#define MAX_FANTASMAS 4

// --- MAPAS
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
    "####################"};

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
    "####################"};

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
    "####################"};

// --- VARIABLES DE ESTADO
char mapaActual[FILAS][COLUMNAS];
int puntuacion = 0;
int vidas = 3;
int nivel;
int puntosRestantes = 0;

// --- DATOS DE PACMAN
int pacmanFila = 1;
int pacmanCol = 1;
int pacmanFilaIni = 1;
int pacmanColIni = 1;
char pacmanDir = 'D';

// --- ARREGLOS PARALELOS DE LOS FANTASMAS (0=blinky, 1=pinky, 2=inky, 3=clyde)
int numFantasmas = 0;
int fanFila[MAX_FANTASMAS];
int fanCol[MAX_FANTASMAS];
int fanFilaIni[MAX_FANTASMAS];
int fanColIni[MAX_FANTASMAS];
char fanCeldaPrevia[MAX_FANTASMAS];

// --- PROTOTIPOS DE FUNCIONES 
void jugarPartida();
void mostrarInstrucciones();
char leerDireccion();
char leerTecla();
void cargarMapaAleatorio();
void inicializarEntidades();
void mostrarMapa();
int esMovimientoValido(int nuevaFila, int nuevaColumna);
void moverPacman(char direccion);
void moverHaciaObjetivo(int indiceFantasma, int objFila, int objCol);
void moverAleatorio(int indiceFantasma);
void moverFantasmas();
int verificarColision();
void reiniciarPosiciones();


// ----------- FUNCION PRINCIPAL -----------
int main()
{
    srand((unsigned int)time(NULL));

    int opcion = 0;
    int salir = 0;

    while (!salir)
    {
#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif
         

        printf("========================================\n");
        printf("            PACMAN EN CONSOLA           \n");
        printf("========================================\n");
        printf("1. Jugar\n");
        printf("2. Instrucciones\n");
        printf("3. Salir\n");
        printf("----------------------------------------\n");
        printf("Selecciona una opcion: ");

        if (scanf("%d", &opcion) != 1)
        {
            opcion = 0;
            while (getchar() != '\n'); // limpia los caracteres restantes de la entrada.  
            printf("\nEntrada invalida. Escribe un numero.\n");
            printf("Presiona una tecla para continuar...");
            leerTecla();
            continue;
        }

        switch (opcion) {
            case 1:
                jugarPartida();
                break;
            case 2:
                mostrarInstrucciones();
                break;

            case 3:
                printf("\nGracias por jugar.\n");
                salir = 1;
                break;

            default:
                break;
        }
    }

    return 0;
}



// --- IMPLEMENTACIONES ---

void jugarPartida()
{
    puntuacion = 0;
    vidas = 3;
    nivel = 1;
    pacmanDir = 'D';

    cargarMapaAleatorio();
    inicializarEntidades();

    int jugando = 1;
    char tecla;

    while (jugando)
    {
    #ifdef _WIN32
            system("cls");
    #else
            system("clear");
    #endif

        mostrarMapa();

        // verificar victoria
        if (puntosRestantes <= 0)
        {
            if (nivel < 3)
            {
                printf("\n  NIVEL %d COMPLETADO! Puntuacion: %d\n", nivel, puntuacion);
                printf("  Presiona una tecla para empezar el nivel %d...", nivel + 1);
                leerTecla();
                nivel++;
                cargarMapaAleatorio();
                inicializarEntidades();
                continue;
            }
            printf("\n  FELICIDADES! Completaste los 3 niveles.\n");
            printf("  Puntuacion final: %d\n", puntuacion);
            jugando = 0;
            break;
        }

        // Derrota
        if (vidas <= 0)
        {
            printf("\nGAME OVER. Te has quedado sin vidas.\n");
            printf("Puntuacion final: %d\n", puntuacion);
            jugando = 0;
            break;
        }

        printf("\nMover (W/A/S/D) o Salir al menu (Q): ");
        printf("  Tecla: ");

        tecla = leerDireccion();

        if (tecla == 'q' || tecla == 'Q')
        {
            jugando = 0;
            break;
        }

        if (tecla != 'W' && tecla != 'A' && tecla != 'S' && tecla != 'D')
        {
            continue;
        }

        // mover a pacman
        moverPacman(tecla);

        // verificar si pacman choco al moverse
        if (verificarColision())
        {
            vidas--;

            printf("\n\n  Un fantasma te atrapo. Te quedan %d vidas.\n", vidas);
            printf("  Presiona una tecla para continuar...");
            leerTecla();

            if (vidas > 0)
            {
                reiniciarPosiciones();
            }
            continue;
        }

        // mover a los fantasmas
        moverFantasmas();

        // verificar si un fantasma atrapo a pacman
        if (verificarColision())
        {
            vidas--;

            printf("\n\n  Un fantasma te atrapo. Te quedan %d vidas.\n", vidas);
            printf("  Presiona una tecla para continuar...");
            leerTecla();
            if (vidas > 0)
            {
                reiniciarPosiciones();
            }
        }
    }

    printf("\nPresiona ENTER para volver al menu...");
    leerTecla();
}

void mostrarInstrucciones()
{
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
    printf("========================================\n");
    printf("             INSTRUCCIONES              \n");
    printf("========================================\n");
    printf(" OBJETIVO\n");
    printf("  Comer todos los puntos (.) del laberinto\n");
    printf("  sin que te atrapen los fantasmas (F).\n\n");
    printf(" CONTROLES\n");
    printf("  W / flecha arriba ...... subir\n");
    printf("  S / flecha abajo ....... bajar\n");
    printf("  A / flecha izquierda ... ir a la izquierda\n");
    printf("  D / flecha derecha ..... ir a la derecha\n");
    printf("  Q ...................... volver al menu\n");
    printf(" REGLAS\n");
    printf("  - Cada punto vale 10 puntos.\n");
    printf("  - Empiezas con 3 vidas.\n");
    printf("  - Si un fantasma te toca pierdes una vida y\n");
    printf("    todos regresan a su posicion inicial.\n");
    printf("  - Hay 3 niveles; en cada uno se carga un mapa\n");
    printf("    elegido de forma aleatoria.\n\n");
    printf(" FANTASMAS\n");
    printf("  * Blinky: Te persigue directamente.\n");
    printf("  * Pinky: Intenta emboscarte por delante.\n");
    printf("  * Inky: Movimiento impredecible.\n");
    printf("  * Clyde: Te persigue de lejos y se mueve aleatoriamente de cerca.\n");
    printf("  Ninguno puede atravesar las paredes (#).\n");
    printf("========================================\n");
    leerTecla();
}

void cargarMapaAleatorio()
{
    int seleccion = rand() % 3;

    for (int i = 0; i < FILAS; i++)
    {
        for (int j = 0; j < COLUMNAS; j++)
        {
            if (seleccion == 0)
            {
                mapaActual[i][j] = MAPA_1[i][j];
            }
            else if (seleccion == 1)
            {
                mapaActual[i][j] = MAPA_2[i][j];
            }
            else
            {
                mapaActual[i][j] = MAPA_3[i][j];
            }
        }
    }
}

char leerDireccion()
{
    unsigned char c = (unsigned char)leerTecla();

#ifdef _WIN32
    // En Windows las flechas llegan como 0 o 224 y luego un codigo
    if (c == 0 || c == 224)
    {
        unsigned char codigo = (unsigned char)leerTecla();
        if (codigo == 72)
            return 'W'; /* arriba  */
        if (codigo == 80)
            return 'S'; /* abajo   */
        if (codigo == 75)
            return 'A'; /* izquierda */
        if (codigo == 77)
            return 'D'; /* derecha */
        return 0;
    }
#else
    // En Linux ymacOS las flechas llegan como ESC [ A / B / C / D
    if (c == 27)
    {
        unsigned char c2 = (unsigned char)leerTecla();
        if (c2 == '[')
        {
            unsigned char c3 = (unsigned char)leerTecla();
            if (c3 == 'A')
                return 'W';
            if (c3 == 'B')
                return 'S';
            if (c3 == 'C')
                return 'D';
            if (c3 == 'D')
                return 'A';
        }
        return 0;
    }
#endif

    c = (unsigned char)toupper(c);
    if (c == 'W' || c == 'A' || c == 'S' || c == 'D' || c == 'Q')
    {
        return (char)c;
    }
    return 0;
}

char leerTecla() {
    #ifdef _WIN32
        return (char)_getch();
    #else
        struct termios original, temporal;
        char c;

        tcgetattr(STDIN_FILENO, &original);     //guarda la configuracion normal  
        temporal = original;
        temporal.c_lflag &= ~(ICANON | ECHO);   // sin ENTER
        temporal.c_cc[VMIN] = 1;
        temporal.c_cc[VTIME] = 0;
        tcsetattr(STDIN_FILENO, TCSANOW, &temporal);

        c = (char)getchar();

        tcsetattr(STDIN_FILENO, TCSANOW, &original);  // restaura la configuracion 
        return c;
    #endif
}

void inicializarEntidades()
{
    numFantasmas = 0;
    puntosRestantes = 0;

    for (int i = 0; i < FILAS; i++)
    {
        for (int j = 0; j < COLUMNAS; j++)
        {
            if (mapaActual[i][j] == '.')
            {
                puntosRestantes++;
            }
            else if (mapaActual[i][j] == 'C')
            {
                pacmanFila = i;
                pacmanCol = j;
                pacmanFilaIni = i;
                pacmanColIni = j;
            }
            else if (mapaActual[i][j] == 'F' && numFantasmas < MAX_FANTASMAS)
            {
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

void mostrarMapa()
{
    printf("========================================\n");
    printf(" NIVEL %d/%d  |  PUNTOS: %d  |  VIDAS: %d\n", nivel, 3, puntuacion, vidas);
    printf(" PUNTOS POR COMER: %d\n", puntosRestantes);
    printf("========================================\n");

    for (int i = 0; i < FILAS; i++)
    {
        printf("%s\n", mapaActual[i]);
    }
}

int esMovimientoValido(int nuevaFila, int nuevaColumna)
{
    if (nuevaFila < 0 || nuevaFila >= FILAS || nuevaColumna < 0 || nuevaColumna >= COLUMNAS - 1)
    {
        return 0;
    }
    if (mapaActual[nuevaFila][nuevaColumna] == '#')
    {
        return 0;
    }
    return 1;
}

void moverPacman(char direccion)
{
    int nuevaFila = pacmanFila;
    int nuevaCol = pacmanCol;

    if (direccion == 'W')
    {
        nuevaFila--;
        pacmanDir = 'W';
    }
    else if (direccion == 'S')
    {
        nuevaFila++;
        pacmanDir = 'S';
    }
    else if (direccion == 'A')
    {
        nuevaCol--;
        pacmanDir = 'A';
    }
    else if (direccion == 'D')
    {
        nuevaCol++;
        pacmanDir = 'D';
    }
    else
    {
        return;
    }

    if (esMovimientoValido(nuevaFila, nuevaCol))
    {
        if (mapaActual[nuevaFila][nuevaCol] == '.')
        {
            puntuacion += 10;
            puntosRestantes--;
        }

        mapaActual[pacmanFila][pacmanCol] = ' ';
        pacmanFila = nuevaFila;
        pacmanCol = nuevaCol;
        mapaActual[pacmanFila][pacmanCol] = 'C';
    }
}

void moverHaciaObjetivo(int idx, int objFila, int objCol)
{
    int df[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};

    int mejorFila = fanFila[idx];
    int mejorCol = fanCol[idx];
    int menorDistancia = 99999;
    int hayMovimiento = 0;

    for (int i = 0; i < 4; i++)
    {
        int nf = fanFila[idx] + df[i];
        int nc = fanCol[idx] + dc[i];

        // evitar que los fantasmas se pisen entre si
        if (esMovimientoValido(nf, nc) && mapaActual[nf][nc] != 'F')
        {
            int dist = abs(nf - objFila) + abs(nc - objCol);
            if (dist < menorDistancia)
            {
                menorDistancia = dist;
                mejorFila = nf;
                mejorCol = nc;
                hayMovimiento = 1;
            }
        }
    }

    if (hayMovimiento)
    {
        mapaActual[fanFila[idx]][fanCol[idx]] = fanCeldaPrevia[idx];

        // guardar el contenido de la nueva casilla (si es pacman, guardar vacio)
        if (mapaActual[mejorFila][mejorCol] == 'C')
        {
            fanCeldaPrevia[idx] = ' ';
        }
        else
        {
            fanCeldaPrevia[idx] = mapaActual[mejorFila][mejorCol];
        }

        fanFila[idx] = mejorFila;
        fanCol[idx] = mejorCol;
        mapaActual[mejorFila][mejorCol] = 'F';
    }
}

void moverAleatorio(int idx)
{
    int df[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};

    int validos[4];
    int totalValidos = 0;

    for (int i = 0; i < 4; i++)
    {
        int nf = fanFila[idx] + df[i];
        int nc = fanCol[idx] + dc[i];
        if (esMovimientoValido(nf, nc) && mapaActual[nf][nc] != 'F')
        {
            validos[totalValidos] = i;
            totalValidos++;
        }
    }

    if (totalValidos > 0)
    {
        int dir = validos[rand() % totalValidos];
        int nf = fanFila[idx] + df[dir];
        int nc = fanCol[idx] + dc[dir];

        mapaActual[fanFila[idx]][fanCol[idx]] = fanCeldaPrevia[idx];

        if (mapaActual[nf][nc] == 'C')
        {
            fanCeldaPrevia[idx] = ' ';
        }
        else
        {
            fanCeldaPrevia[idx] = mapaActual[nf][nc];
        }

        fanFila[idx] = nf;
        fanCol[idx] = nc;
        mapaActual[nf][nc] = 'F';
    }
}

void moverFantasmas()
{
    for (int i = 0; i < numFantasmas; i++)
    {
        if (i == 0)
        {
            // fantasma blinky
            moverHaciaObjetivo(i, pacmanFila, pacmanCol);
        }
        else if (i == 1)
        {
            // fantasma pinky
            int targetFila = pacmanFila;
            int targetCol = pacmanCol;
            if (pacmanDir == 'W')
                targetFila -= 3;
            else if (pacmanDir == 'S')
                targetFila += 3;
            else if (pacmanDir == 'A')
                targetCol -= 3;
            else if (pacmanDir == 'D')
                targetCol += 3;

            moverHaciaObjetivo(i, targetFila, targetCol);
        }
        else if (i == 2)
        {
            // fantasma inky
            int targetFila = pacmanFila + (pacmanFila - fanFila[0]);
            int targetCol = pacmanCol + (pacmanCol - fanCol[0]);
            moverHaciaObjetivo(i, targetFila, targetCol);
        }
        else
        {
            // fantasma clyde
            int dist = abs(fanFila[i] - pacmanFila) + abs(fanCol[i] - pacmanCol);
            if (dist > 5)
            {
                moverHaciaObjetivo(i, pacmanFila, pacmanCol);
            }
            else
            {
                moverAleatorio(i);
            }
        }
    }
}

int verificarColision()
{
    for (int i = 0; i < numFantasmas; i++)
    {
        if (pacmanFila == fanFila[i] && pacmanCol == fanCol[i])
        {
            return 1;
        }
    }
    return 0;
}

void reiniciarPosiciones()
{
    // limpiar pacman actual y reiniciarlo
    mapaActual[pacmanFila][pacmanCol] = ' ';
    pacmanFila = pacmanFilaIni;
    pacmanCol = pacmanColIni;
    mapaActual[pacmanFila][pacmanCol] = 'C';

    // reiniciar fantasmas
    for (int i = 0; i < numFantasmas; i++)
    {
        mapaActual[fanFila[i]][fanCol[i]] = fanCeldaPrevia[i];
        fanFila[i] = fanFilaIni[i];
        fanCol[i] = fanColIni[i];
        fanCeldaPrevia[i] = ' ';
        mapaActual[fanFila[i]][fanCol[i]] = 'F';
    }
}