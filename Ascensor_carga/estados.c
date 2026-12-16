#include "estados.h"
#include <stdint.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"

#include "ssd1306.h"
#include "plinplon.h"


params_t f_inicio(void){

    gpio_init(BOTON); gpio_set_dir(BOTON, GPIO_IN); gpio_pull_up(BOTON);
    gpio_init(GPIO_LVL_WATCH_PIN); gpio_set_dir(GPIO_LVL_WATCH_PIN, GPIO_IN); gpio_pull_up(GPIO_LVL_WATCH_PIN);
    gpio_init(GPIO_WEIGHT_WATCH_PIN); gpio_set_dir(GPIO_WEIGHT_WATCH_PIN, GPIO_IN); gpio_pull_up(GPIO_WEIGHT_WATCH_PIN);
    gpio_init(Fin_1); gpio_set_dir(Fin_1, GPIO_IN); gpio_pull_up(Fin_1);
    gpio_init(Fin_2); gpio_set_dir(Fin_2, GPIO_IN); gpio_pull_up(Fin_2);

    gpio_init(Led_piso0); gpio_set_dir(Led_piso0, GPIO_OUT);
    gpio_init(Led_piso1); gpio_set_dir(Led_piso1, GPIO_OUT);
    gpio_init(Led_piso2); gpio_set_dir(Led_piso2, GPIO_OUT);


    
    hx711_init();
    sleep_ms(2000);
    ssd1306_config();
    params_t plinplin;
    plinplin.limit  = 400; //limite en gramos
    plinplin.set_weight = 0; //por ahora el set weight va a estar en 0
    plinplin.flag = 0;
    plinplin.set_lvl = 0;
    plinplin.time = 0;
    plinplin.j = 0;
    plinplin.i = 0;
    plinplin.lvl = f_check(); //chequea el nivel actual y lo retorna
    return plinplin;

    

}

estados_t f_homing(params_t *params){


    unsigned int nivel_actual = params -> lvl;
    
    
    if(nivel_actual != 0){


        // poner en pantalla: bajando... (aca es donde habria un motor que activaria el siguiente fin de carrera)
        // Escribir texto

        pantalla_down();

        sleep_ms(4000);

        params ->lvl = f_check();
        return homing;
    }

    return standby;
    
}

estados_t f_standby(params_t *params){


    pantalla_standby();


    int bt_press = 0;
    bt_press = gpio_get(BOTON); // tiene pull up asi que cuando no esta presionado es un 1
    sleep_ms(200);
    bt_press = gpio_get(BOTON);
    if(bt_press == 1){
        
        return standby;
    }
    else 
    {
        return open;
    }
}

estados_t f_open(params_t *params){
    //en efecto, poner aca la activacion de la puerta :D
    // poner aca en pantalla: Puerta abierta
    pantalla_abierta();

    uint64_t tiempo_inicio;
    int flag = params -> flag; // uso la flag para evitar guardar constantemente el tiempo, solo se tiene que guardar la primera vez que entro en config
    
    if( flag == 0){
        tiempo_inicio = time_us_64();
        params -> time = tiempo_inicio;
        params -> flag = 1;
    }
    
    tiempo_inicio = params -> time;
    if (time_us_64() - tiempo_inicio >= 5000000) {
        // Pasaron 5 segundos poner en pantalla
        
        params -> flag = 0;  // Salgo de config, asi que flag vuelve a ser 0
        return check_weight;
    }
    return open;
    
}

estados_t f_check_weight(params_t *params){

    
    sleep_ms(2000);
    
    long crudo = hx711_read();


    int weight = (crudo - (-16800))/841;
    unsigned int set_weight = params -> set_weight ;
    int limit = params -> limit; // el limite esta puesto en init

    pantalla_cpeso(weight);

    if (weight >= limit)
    {
        return alarm;
    }
    else if (weight == 0 ){
    
        return config;
        
        
    }
    else if (weight >= set_weight)
    {
        return close;
    }
    else if (weight < set_weight) 
    {
        return check_weight;
    }
    
}

estados_t f_alarm(params_t *params){

    pantalla_pesada();

    long crudo = hx711_read();
    int weight = (crudo / 100) + 174;
    int limit = params -> limit; // el limite esta puesto en init
    if (weight >= limit){
        return alarm;
    }
    else{return check_weight;}
}

estados_t f_config(params_t *params){

    
    int j = params -> j;
    int i = params -> i;
    uint64_t tiempo_inicio;
    int flag = params -> flag; // uso la flag para evitar guardar constantemente el tiempo, solo se tiene que guardar la primera vez que entro en config
    
    if( flag == 0){
        tiempo_inicio = time_us_64();
        params -> time = tiempo_inicio;
        params -> flag = 1;
    }
    
    tiempo_inicio = params -> time;
    pantalla_configurada(tiempo_inicio, j,i);

    sleep_ms(100);
    
    if (gpio_get(GPIO_WEIGHT_WATCH_PIN) == 0 && gpio_get(GPIO_LVL_WATCH_PIN) == 0) {

        

        params -> set_lvl = i;
        params -> set_weight = j;

        params -> j = 0;
        params -> i = 0;

        params->flag = 0;

        return check_weight;
    }
    else if (gpio_get(GPIO_WEIGHT_WATCH_PIN) == 0)
    {
        j = j + 100;

        if (j>=900)
        {
            j = 0;
        }
        
        params -> j = j;
    }
    else if (gpio_get(GPIO_LVL_WATCH_PIN) == 0){
        i++;

        if (i>=3)
        {
            i = 0;
        }
        params -> i = i;
    }
    if (time_us_64() - tiempo_inicio >= 30000000) {
        // Pasaron 30 segundos poner en pantalla
        
        params -> flag = 0;  // Salgo de config, asi que flag vuelve a ser 0
        return close;
    }

    return config;

}

estados_t f_close(params_t *params){

    //en efecto, poner aca la activacion de la puerta :D

    pantalla_cerrada();
    sleep_ms(300);

    int set_lvl = params -> set_lvl;
    unsigned int nivel_actual = params -> lvl;
    // Tengo que de alguna forma comprobar el piso actual
    // Para eso tendria que tener fines de carrera, pero no tengo, asi que usare mas botones :C
    
    if (set_lvl == nivel_actual )
    {
        return standby;
    }
    else if (set_lvl < nivel_actual)
    {
        return go_down;
    }
    else if (set_lvl > nivel_actual)
    {
       return go_up;
    }
    
}

estados_t f_go_down(params_t *params){

    // poner en pantalla: bajando... (aca es donde habria un motor que activaria el siguiente fin de carrera)
    pantalla_down();
    sleep_ms(4000);
    params -> lvl = f_check();



    int set_lvl = params -> set_lvl;
    unsigned int nivel_actual = params -> lvl;

    if (set_lvl == nivel_actual )
    {
        return open;
    }
    else if (set_lvl < nivel_actual)
    {
        return go_down;
    }
    else {
        return go_down;
    }

}

estados_t f_go_up(params_t *params){


    // poner en pantalla: subiendo... (aca es donde habria un motor que activaria el siguiente fin de carrera)
    pantalla_up();
    sleep_ms(4000);
    params -> lvl = f_check();



    int set_lvl = params -> set_lvl;
    unsigned int nivel_actual = params -> lvl;

    if (set_lvl == nivel_actual )
    {
        return open;
    }
    else if (set_lvl > nivel_actual)
    {
        return go_up;
    }
    else {
        return go_up;
    }

}