#ifndef PLINPLON_H
#define PLINPLON_H

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define HX711_DT  2
#define HX711_SCK 3
#define I2C_PORT i2c0
#define OLED_SDA 4
#define OLED_SCL 5
#define OLED_ADDR 0x3C



#define GPIO_WEIGHT_WATCH_PIN 15
#define GPIO_LVL_WATCH_PIN 16 // tiene que ser los botones los cuales el usuario usa para configurar y decir que piso y que peso

#define BOTON 14

#define Fin_1 17
#define Fin_2 18

#define Led_piso0 19
#define Led_piso1 20
#define Led_piso2 21


typedef struct {
    int limit; // peso maximo que soporta el ascensor
    unsigned int lvl; // Igual a check_lvl - comprueba el piso actual del ascensor (Acordarse de cambiar el diagrama de estado)
    int flag; // una flag de utilidad
    int set_lvl; // seteo de piso al que quiero ir
    unsigned int set_weight; // seteo el peso de los paquetes
    uint64_t  time; // tiempo transcurrido desde la ultima accion del usuario
    int i;
    int j;

} params_t;


void ssd1306_config();
void hx711_init(void);
int hx711_ready(void);
int32_t hx711_read(void);

int f_check(void);


// FUNCIONES PARA ESCRIBIR EN PANTALLA //

void pantalla_standby();
void pantalla_down();
void pantalla_up();

void pantalla_abierta();
void pantalla_cerrada();

void pantalla_cpeso(int weight);
void pantalla_pesada();

void pantalla_configurada(uint64_t time, int j, int i);




#endif