/*

    PONG.h

*/

#include "PONG.h"

const uint8_t Linea_Punteada[]={4, 14, 24, 34, 44, 54};
Ball Pelota;
Player Jugador;

void Imprimir_Marcador(uint8_t X, uint8_t Y, uint8_t Score){
    OLED_Print_Char(X, Y, (Score/10)+'0'); // Decenas jugador 
    OLED_Print_Char(X+7, Y, (Score%10)+'0'); // Unidades jugador 
}

void Imprimir_Barra(uint8_t X, uint8_t Y){
    OLED_Linea(X, Y, X, Y+12);
    OLED_Linea(X+1, Y, X+1, Y+12);
}

void PONG_Init(void){
    /* INICIALIZACION DE LA PELOTA */
    Pelota.Posicion.x = 63;
    Pelota.Posicion.y = 31;
    Pelota.Velocidad.x = 1;
    Pelota.Velocidad.y = 1;
    Pelota.Cont=0;
    Pelota.Vel_Incr=1;

    /* INICIALIZACION DE JUGADORES */
    Jugador.A.score=0;
    Jugador.B.score=0;
    Jugador.Barra_A.x = 5; 
    Jugador.Barra_B.x = 122;
}

void PONG_Dibujar(void){
    /* DIBUJA CONTORNO */
        OLED_Cuadrado(0,0,127,63);

        /* DIBUJA MARCADOR*/
        Imprimir_Marcador(25, 8, Jugador.A.score);
        Imprimir_Marcador(80, 8, Jugador.B.score);

        /* DIBUJA LINEA */
        for (uint8_t a=0; a<6; a++) {
            OLED_Linea(63, Linea_Punteada[a], 63, Linea_Punteada[a]+5 );
        }

        /* DIBUJA PELOTA */
        OLED_Circulo(Pelota.Posicion.x,Pelota.Posicion.y,2);
        
        /* BARRA A */
        Imprimir_Barra(Jugador.Barra_A.x,Jugador.Barra_A.y);

        /* BARRA B*/
        Imprimir_Barra(Jugador.Barra_B.x,Jugador.Barra_B.y);

        /* IMPRIME Y BORRA EL BUFFER */
        OLED_Print_Buffer(); 
        OLED_Clear(); 
}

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

void PONG_Actualizar_Var(){
    /* CAPTURA EL ADC DE CANAL 4 Y CANAL 6*/
    ADC_Multi_Channel_Read();
    Jugador.Barra_A.y = 1 + (ADC_VALUE[0]*50)/1024;
    Jugador.Barra_B.y = 1 + (ADC_VALUE[1]*50)/1024;

    /* ACTUALIZACION DE LA POSICION */    
    Pelota.Posicion.x += Pelota.Velocidad.x;
    Pelota.Posicion.y += Pelota.Velocidad.y;
}