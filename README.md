# Pacman en Consola — Proyecto Final de Lógica de Programación I (Opción 7)

**Integrantes:** Rafael Macías Macías y Axel Mitchelle Alcalá Rodríguez
**Materia:** Lógica de Programación I
**Lenguaje:** C

---

## 1. Descripción

Este programa es una versión simplificada de Pacman que se ejecuta en la consola. El jugador
controla a Pacman (`C`) dentro de un laberinto de 15 filas por 20 columnas, come puntos (`.`) y
huye de tres o cuatro fantasmas (`F`). Cada punto vale 10 puntos, el jugador empieza con 3 vidas
y el juego tiene 3 niveles: en cada nivel se carga un laberinto distinto y, al comer todos los
puntos, se pasa al siguiente. Si los fantasmas atrapan a Pacman tres veces, aparece "GAME OVER". 
---

## 2. Controles

| Tecla                  | Acción                               |
| ---------------------- | ------------------------------------ |
| `W` o flecha arriba    | Mover a Pacman hacia arriba          |
| `S` o flecha abajo     | Mover a Pacman hacia abajo           |
| `A` o flecha izquierda | Mover a Pacman hacia la izquierda    |
| `D` o flecha derecha   | Mover a Pacman hacia la derecha      |
| `Q`                    | Salir de la partida y volver al menú |
| Cualquier tecla        | Continuar en las pantallas de pausa  |

Las teclas se leen **sin presionar ENTER** (con `_getch()`).

---

## 3. Símbolos del laberinto

| Símbolo   | Significado                       |
| --------- | --------------------------------- |
| `#`       | Pared (no se puede atravesar)     |
| `.`       | Punto comestible (vale 10 puntos) |
| `C`       | Pacman (el jugador)               |
| `F`       | Fantasma (enemigo)                |
| (espacio) | Camino vacío                      |

---

## 4. Reglas del juego

1. Cada punto vale 10 puntos y la puntuación se muestra siempre en la parte superior.

1. El jugador empieza con 3 vidas.

1. Si un fantasma toca a Pacman se pierde una vida y todos regresan a su posición inicial.

1. Hay 3 niveles; en cada uno se carga un mapa distinto de forma aleatoria (sin repetir el anterior).

1. Ningún personaje puede atravesar las paredes.

1. Al comer todos los puntos del mapa se pasa al siguiente nivel y al terminar los 3 niveles se gana el juego.

---


## 5. Lineamientos cubiertos

| Lineamiento                                     | Dónde se cumple                                          |
| ----------------------------------------------- | -------------------------------------------------------- |
| Laberinto en matriz 15 x 20                     | `MAPA_1`, `MAPA_2` y `MAPA_3`                            |
| Movimiento de Pacman con validación de paredes  | `moverPacman`                                            |
| Fantasmas que se mueven y no atraviesan paredes | `moverAleatorio`, `moverHaciaObjetivo`, `moverFantasmas` |
| Colisiones y vidas                              | `verificarColision`, `variable de vidas`                 |
| Puntuación, victoria y derrota                  | `jugarPartida` (puntos, `puntosRestantes`, "GAME OVER")  |
| Actualización de pantalla                       | `system("cls");`                                         |
| Menú con opciones                               | `main con menu`                                          |
| Modularidad                                     | 14 funciones con prototipos                              |
| Manejo de teclado sin ENTER                     | `leerTecla` y `leerDireccion`                            |
| Validación de entradas                          | `if (scanf("%d", &opcion) != 1)`                         |

## PONGANOS 10 MAESTRA ;D