#ifndef ESTADOS_H
#define ESTADOS_H

#include "plinplon.h"


typedef enum {
    homing = 0,
    standby = 1,
    close = 2,
    open = 3,
    check_weight = 4,
    alarm = 5,
    config = 6,
    go_up = 7,
    go_down = 8,
} estados_t;

params_t f_inicio(void);
estados_t f_homing(params_t *params);
estados_t f_standby(void);
estados_t f_close(void);
estados_t f_open(params_t *params);
estados_t f_check_weight(params_t *params);
estados_t f_alarm(void);
estados_t f_config(void);
estados_t f_go_up(void);
estados_t f_go_down(void);

#endif