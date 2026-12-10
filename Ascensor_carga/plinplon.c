#include <stdint.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"

#include "ssd1306.h"
#include "plinplon.h"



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

void ssd1306_config(void){
    // Inicializar I2C
    i2c_init(i2c0, 400000);

    gpio_set_function(OLED_SDA, GPIO_FUNC_I2C);
    gpio_set_function(OLED_SCL, GPIO_FUNC_I2C);

    gpio_pull_up(OLED_SDA);
    gpio_pull_up(OLED_SCL);

    // Configurar pantalla
    ssd1306_t pantalla;
    pantalla.external_vcc = false;

    ssd1306_init(&pantalla, 128, 64, OLED_ADDR, i2c0);

    // Limpiar pantalla
    ssd1306_clear(&pantalla);

}

int f_down_one_lvl(void){
    // en efecto baja el ascensor,
    // poner aca el coso de que baja 1 piso
}