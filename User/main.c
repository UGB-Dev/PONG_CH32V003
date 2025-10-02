/********************************** (C) COPYRIGHT *******************************
 * File Name          : main.c
 * Author             : UGB_Dev
 * Version            : V1.0.0
 * Date               : 2025/10/01
 * Description        : PONG.
 *********************************************************************************/

#include "debug.h"
#include "I2C_SOFTWARE.h"
#include "OLED_SSD1306.h"
#include "ADC_MULTI_CHANNEL.h"
#include "PONG.h"

int main(void){
    Delay_Init();
    I2C_SOFT_Init(200000); // 200 kb/s
    OLED_Init();
    OLED_Clear();
    OLED_Print_Buffer();
    ADC_Multi_Channel_Init();
    PONG_Init(); 

    while(1){
        PONG_Actualizar_Var();
        PONG_Colision_Barra();
        PONG_Colision_Borde();
        PONG_Dibujar();
        //Pelota.Posicion.x %= 127;
        //Pelota.Posicion.y %= 63;
    }
}


