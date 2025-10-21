/*

    PONG.h

*/

#include "PONG.h"

const uint8_t Linea_Punteada[]={4, 14, 24, 34, 44, 54};
Ball Pelota;
Player Jugador;

/***************************************************************
*   @fn PONG_Init
*   Inicializa los valores del juego
****************************************************************/
void PONG_Init(void){
    /* INICIALIZACION DE LA PELOTA */
    Pelota = (Ball){{63,31}, {1, 1}, 1, 0};

    /* CAPTURA EL ADC DE CANAL 4 Y CANAL 6*/
    ADC_Multi_Channel_Read();

    /* INICIALIZACION DE JUGADORES */
    Jugador = (Player){{0}, {0}, {5, 1 + (ADC_VALUE[0]*50)/1024}, {122, 1 + (ADC_VALUE[1]*50)/1024}};
}

/***************************************************************
*   @fn PONG_Dibujar
*   Inicializa los valores del juego
****************************************************************/
void PONG_Dibujar(void){
    /* ASIGNA EN BUFFER EL CONTORNO */
    OLED_Cuadrado(0, 0, Width-1, Height-1);

    /* ASIGNA EN BUFFER EL MARCADOR*/
    PONG_Imprimir_Marcador(25, 8, Jugador.A.score);
    PONG_Imprimir_Marcador(80, 8, Jugador.B.score);

    /* ASIGNA EN BUFFER LA LINEA PUNTEADA */
    for (uint8_t a=0; a<6; a++) {
        OLED_Linea(63, Linea_Punteada[a], 63, Linea_Punteada[a]+5 );
    }

    /* ASIGNA EN BUFFER LA PELOTA */
    OLED_Circulo(Pelota.Posicion.x,Pelota.Posicion.y,2);
        
    /* ASIGNA EN BUFFER LA BARRA A */
    PONG_Imprimir_Barra(Jugador.Barra_A.x,Jugador.Barra_A.y);

    /* ASIGNA EN BUFFER LA BARRA B */
    PONG_Imprimir_Barra(Jugador.Barra_B.x,Jugador.Barra_B.y);

    OLED_Print_Buffer(); // Envia el contenido del buffer al OLED 
    OLED_Clear(); // Borra el contenido del buffer 
}

/***************************************************************
*   @fn PONG_Actualizar_Var
*   Actualiza las posiciones de la pelota asi como las barras
****************************************************************/
void PONG_Actualizar_Var(){
    /* CAPTURA EL ADC DE CANAL 4 Y CANAL 6*/
    ADC_Multi_Channel_Read();
    Jugador.Barra_A.y = 1 + (ADC_VALUE[0]*50)/1024;
    Jugador.Barra_B.y = 1 + (ADC_VALUE[1]*50)/1024;

    /* ACTUALIZA LA POSICION (X,Y) DE LA PELOTA DE ACUERDO AL VECTOR VELOCIDAD */    
    Pelota.Posicion.x += Pelota.Velocidad.x;
    Pelota.Posicion.y += Pelota.Velocidad.y;
}

/***************************************************************
*   @fn PONG_Colision_Borde
*   Determina si la pelota esta fuera de los limites del contorno
*   para actualizar su proxima posicion o finalizar el juego
****************************************************************/
void PONG_Colision_Borde(void){
    /* COLISION EN BORDES DEL EJE Y */
    if(Pelota.Posicion.y >= 62){
        Pelota.Velocidad.y = -Pelota.Vel_Incr;
        Pelota.Posicion.y = 62;
    }
    else if (Pelota.Posicion.y <= 2) {
        Pelota.Velocidad.y = Pelota.Vel_Incr;
        Pelota.Posicion.y = 2;
    }
    
    /* COLISION EN BORDES DEL EJE X */
    if ( (Pelota.Posicion.x <= 1) || (Pelota.Posicion.x >= 126)) {
        Pelota.Vel_Incr = 1;
        if (Pelota.Posicion.x <= 1) {
            Jugador.B.score++;
            Pelota.Velocidad.x = Pelota.Velocidad.y = Pelota.Vel_Incr;
        }
        else {
            Jugador.A.score++;
            Pelota.Velocidad.x = -Pelota.Vel_Incr;
        }
            
        Pelota.Cont = 0;
        Pelota.Posicion.x = 63;
        Pelota.Posicion.y = 31;      
    }
}

/***************************************************************
*   @fn PONG_Colision_Barra
*   Determina si la pelota colisiono con la barra para cambiar su orientacion
****************************************************************/
void PONG_Colision_Barra(void){
    /* COLISION EN BARRA A*/
    if ( Pelota.Posicion.x == 7 ) {
        if ( (Pelota.Posicion.y >= (Jugador.Barra_A.y-2)) && (Pelota.Posicion.y <= (Jugador.Barra_A.y+14))) {
            if (Pelota.Posicion.y == (Jugador.Barra_A.y-2)){
                Pelota.Velocidad.y = -Pelota.Vel_Incr;
                Pelota.Velocidad.x = Pelota.Vel_Incr;
            }
            else if (Pelota.Posicion.y == (Jugador.Barra_A.y+14)) {
                Pelota.Velocidad.y = Pelota.Velocidad.x = Pelota.Vel_Incr;
            }
            else {
                Pelota.Velocidad.x = Pelota.Vel_Incr;
            }
            Pelota.Cont++;
        } 
    }
    /* COLISION EN BARRA B*/
    else if (Pelota.Posicion.x == 121) {
        if ( (Pelota.Posicion.y >= (Jugador.Barra_B.y-2)) && (Pelota.Posicion.y <= (Jugador.Barra_B.y+14))) {
            if (Pelota.Posicion.y == (Jugador.Barra_B.y-2)){
                Pelota.Velocidad.y = Pelota.Velocidad.x = -Pelota.Vel_Incr;
            }
            else if (Pelota.Posicion.y == (Jugador.Barra_B.y+14)) {
                Pelota.Velocidad.y = Pelota.Vel_Incr;
                Pelota.Velocidad.x = -Pelota.Vel_Incr;
            }
            else {
                Pelota.Velocidad.x = -Pelota.Vel_Incr;
            }
            Pelota.Cont++;
        } 
    }
    /* INCREMENTA DIFICULTAD DESPUES DE 10 GOLPES EN */
    if (Pelota.Cont == 10) {
        Pelota.Vel_Incr++;
        Pelota.Cont = 0;
    }
}

/***************************************************************
*   @fn PONG_Imprimir_Marcador
*   Descompone los puntos del jugador en unidades y decenas para
*   posteriormente asignarlas en buffer
****************************************************************/
void PONG_Imprimir_Marcador(uint8_t X, uint8_t Y, uint8_t Score){
    OLED_Print_Char(X, Y, (Score/10)+'0'); // Decenas jugador 
    OLED_Print_Char(X+7, Y, (Score%10)+'0'); // Unidades jugador 
}

/***************************************************************
*   @fn PONG_Imprimir_Barra
*   Asigna en buffer la barra del jugador
****************************************************************/
void PONG_Imprimir_Barra(uint8_t X, uint8_t Y){
    OLED_Linea(X, Y, X, Y+12);
    OLED_Linea(X+1, Y, X+1, Y+12);
}