/*

    PONG.h

*/

#ifndef __PONG_H__
#define __PONG_H__

#ifdef __cplusplus
 extern "C" {
#endif

#include "stdint.h"
#include "ADC_MULTI_CHANNEL.h"
#include "OLED_SSD1306.h"

#define Width 128
#define Height 64

typedef struct {
    int x;
    int y;
}Position;

typedef struct{
    Position Posicion;
    Position Velocidad;
    uint8_t Vel_Incr;
    uint8_t Cont;
}Ball;

typedef struct {
    uint8_t score;
}Marcador;

typedef struct{
    Marcador A;
    Marcador B;
    Position Barra_A;
    Position Barra_B;
}Player;

extern const uint8_t Linea_Punteada[];

void PONG_Imprimir_Marcador(uint8_t X, uint8_t Y, uint8_t Score);
void PONG_Imprimir_Barra(uint8_t X, uint8_t Y);
void PONG_Init(void);
void PONG_Colision_Borde(void);
void PONG_Colision_Barra(void);
void PONG_Dibujar(void);
void PONG_Actualizar_Var(void);

#ifdef __cplusplus
 }
#endif //__PONG_H__
#endif