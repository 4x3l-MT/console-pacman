#ifndef FANTASMA_H
#define FANTASMA_H

#define MAX_FANTASMAS 4

extern int numFantasmas;
extern int fanFila[MAX_FANTASMAS];
extern int fanCol[MAX_FANTASMAS];
extern int fanFilaIni[MAX_FANTASMAS];
extern int fanColIni[MAX_FANTASMAS];
extern char fanCeldaPrevia[MAX_FANTASMAS];

void moverHaciaObjetivo(int idx, int objFila, int objCol);
void moverAleatorio(int idx);
void moverFantasmas();

#endif