#ifndef PLINPLON_H
#define PLINPLON_H

#include <stdint.h>

#define HX711_DT  2
#define HX711_SCK 3
#define I2C_PORT i2c0
#define OLED_SDA 4
#define OLED_SCL 5
#define OLED_ADDR 0x3C

#define BOTON 14

typedef struct {
    int limit; // peso maximo que soporta el ascensor
    unsigned int lvl; // Igual a check_lvl - comprueba el piso actual del ascensor (Acordarse de cambiar el diagrama de estado)
    unsigned int weight; // Chequea el peso actual que hay en el ascensor, otra vez, es igual a check_weight

    int set_lvl; // seteo de piso al que quiero ir
    unsigned int set_weight; // seteo el peso de los paquetes
    unsigned int time; // tiempo transcurrido desde la ultima accion del usuario
    

} params_t;

void ssd1306_config(void);
void hx711_init(void);
int hx711_ready(void);
int32_t hx711_read(void);
int f_down_one_lvl(void);




#endif