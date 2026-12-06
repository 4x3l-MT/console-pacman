#ifndef MAPA_H
#define MAPA_H

#define FILAS 15
#define COLUMNAS 21

extern char mapaActual[FILAS][COLUMNAS];
extern int puntuacion;
extern int vidas;
extern int nivel;
extern int puntosRestantes;

void cargarMapaAleatorio();
void mostrarMapa();
int esMovimientoValido(int nuevaFila, int nuevaColumna);

#endif