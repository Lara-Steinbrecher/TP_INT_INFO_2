#include <stdint.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"

#include <stdio.h>
#include <string.h>

#include "ssd1306.h"
#include "plinplon.h"

static ssd1306_t pantalla;


void hx711_init(void) {
    gpio_init(HX711_DT);
    gpio_set_dir(HX711_DT, GPIO_IN);

    gpio_init(HX711_SCK);
    gpio_set_dir(HX711_SCK, GPIO_OUT);

    gpio_put(HX711_SCK, 0);
}

int hx711_ready(void) {
    return gpio_get(HX711_DT) == 0;
}

// Lee un dato de 24 bits
int32_t hx711_read(void) {

    // Esperar a que el dato este disponible
    while (!hx711_ready()) {
        sleep_us(10);
    }

    uint32_t data = 0;

    // Leer los 24 bits
    for (int i = 0; i < 24; i++) {
        gpio_put(HX711_SCK, 1);
        sleep_us(1);

        data = (data << 1) | gpio_get(HX711_DT);

        gpio_put(HX711_SCK, 0);
        sleep_us(1);
    }

    // Pulso adicional: canal A, ganancia 128
    gpio_put(HX711_SCK, 1);
    sleep_us(1);
    gpio_put(HX711_SCK, 0);
    sleep_us(1);

    // Extension de signo (complemento a dos)
    if (data & 0x800000) {
        data |= 0xFF000000;
    }

    return (int32_t)data;
}

void ssd1306_config(){
    // Inicializar I2C
    i2c_init(i2c0, 400000);

    gpio_set_function(OLED_SDA, GPIO_FUNC_I2C);
    gpio_set_function(OLED_SCL, GPIO_FUNC_I2C);

    gpio_pull_up(OLED_SDA);
    gpio_pull_up(OLED_SCL);

    // Configurar pantalla
   
    pantalla.external_vcc = false;

    ssd1306_init(&pantalla, 128, 64, OLED_ADDR, i2c0);

    // Limpiar pantalla
    ssd1306_clear(&pantalla);

}


int f_check(void){
    
    if (gpio_get(Fin_1) == 0)
    {
        gpio_put(Led_piso0, 0);
        gpio_put(Led_piso1, 1);
        gpio_put(Led_piso2, 0);
        
        return 1;
    }
    else if (gpio_get(Fin_2) == 0)
    {
        gpio_put(Led_piso0, 0);
        gpio_put(Led_piso1, 0);
        gpio_put(Led_piso2, 1);
        return 2;
    }
    else
    {   
        gpio_put(Led_piso0, 1);
        gpio_put(Led_piso1, 0);
        gpio_put(Led_piso2, 0);
        return 0;
    }
    
    
}



void pantalla_down() {

    
    ssd1306_clear(&pantalla);
    ssd1306_draw_string(&pantalla, 20, 28, 1, "bajando...");
    // Enviar imagen a la pantalla
    ssd1306_show(&pantalla);
}


void pantalla_up() {

    
    ssd1306_clear(&pantalla);
    ssd1306_draw_string(&pantalla, 20, 28, 1, "subiendo...");
    // Enviar imagen a la pantalla
    ssd1306_show(&pantalla);
}

void pantalla_standby() {

    
    ssd1306_clear(&pantalla);
    ssd1306_draw_string(&pantalla, 20, 28, 1, "Stand by");
    // Enviar imagen a la pantalla
    ssd1306_show(&pantalla);
}

void pantalla_abierta(){
    ssd1306_clear(&pantalla);
    ssd1306_draw_string(&pantalla, 20, 28, 1, "Puerta Abierta");
    // Enviar imagen a la pantalla
    ssd1306_show(&pantalla);
}

void pantalla_cerrada(){
    ssd1306_clear(&pantalla);
    ssd1306_draw_string(&pantalla, 20, 28, 1, "Puerta Cerrada");
    // Enviar imagen a la pantalla
    ssd1306_show(&pantalla);
}

void pantalla_cpeso(int weight){
    char texto[20];
    sprintf(texto, "Peso: %d kg", weight);
    ssd1306_clear(&pantalla);
    ssd1306_draw_string(&pantalla, 20, 28, 1, texto);
    // Enviar imagen a la pantalla
    ssd1306_show(&pantalla);
}

void pantalla_pesada(){
    ssd1306_clear(&pantalla);
    ssd1306_draw_string(&pantalla, 20, 28, 1, "ALARMA, demasiado peso");
    // Enviar imagen a la pantalla
    ssd1306_show(&pantalla);
}

void pantalla_configurada(uint64_t time){


    time = time_us_64() - time;
    time = time / 1000000;

    char texto[30];
    snprintf(texto, sizeof(texto), "Tiempo: %llu", (unsigned long long)time);

    ssd1306_clear(&pantalla);
    ssd1306_draw_string(&pantalla, 20, 28, 1, texto);
    // Enviar imagen a la pantalla
    ssd1306_show(&pantalla);

    sleep_ms(300);

    ssd1306_clear(&pantalla);
    ssd1306_draw_string(&pantalla, 20, 28, 1, "MENU CONFIG");
    // Enviar imagen a la pantalla
    ssd1306_show(&pantalla);
}

