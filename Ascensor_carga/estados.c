#include "estados.h"
#include <stdint.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"

#include "ssd1306.h"
#include "plinplon.h"


params_t f_inicio(void){

    gpio_init(BOTON);
    gpio_set_dir(BOTON, GPIO_IN);
    ssd1306_config(); //configuro y enciendo la pantalla
    hx711_init();
    sleep_ms(2000);

    params_t plinplin;
    plinplin.limit  = 300; //limite en gramos

    return plinplin;

}

estados_t f_homing(params_t *params){
    unsigned int nivel_actual = params -> lvl;
    while(nivel_actual != 0){
        f_down_one_lvl();
        nivel_actual = params -> lvl;
    }

    return standby;
    
}

estados_t f_standby(void){
    int bt_press = 0;
    bt_press = gpio_get(BOTON);
    while(!bt_press){
        bt_press = gpio_get(BOTON);
        sleep_ms(200);
    }
    return f_open;
}

estados_t f_open(params_t *params){
    //en efecto, poner aca la activacion de la puerta :D
    sleep_ms(30000); // 30 segundos

    return check_weight;
}

estados_t f_check_weight(params_t *params){
    
}