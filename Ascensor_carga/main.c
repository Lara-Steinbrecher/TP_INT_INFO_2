#include <stdint.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"

#include "ssd1306.h"
#include "plinplon.h"

#include "estados.h"

int main (void){
    stdio_init_all();
    
    
    
    
    params_t params;
    estados_t estado = homing;
    estados_t (*fsm[])(params_t *params) = {f_homing, f_standby,f_close, f_open, f_check_weight, f_alarm, f_config, f_go_up, f_go_down};
    params = f_inicio();
    while(1) estado = (*fsm[estado])(&params);


}




