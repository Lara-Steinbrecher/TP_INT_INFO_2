# TP_INT_INFO_2

Realizado por: Lara Diaz Steinbrecher 
Para la materia: Informática 2

## Ascensor de carga

El proyecto está desarrollado en lenguaje C, utilizando una Raspberry Pi Pico para el control de un ascensor de carga con un sistema de regulación de peso.


### Funcionamiento

NOTA:
> Dado que no pude conseguir motores para mover el mini ascensor que he realizado, se ha simulado con LEDs y botones el movimiento del ascensor  por los diferentes pisos, asi como tambien la pantalla indica cuando se abren las puertas y cuando se cierran, asi como la alarma.

Al iniciar el programa, el ascensor realizará una primera etapa de homing, durante la cual se posicionará en el piso 0 o inicial. Una vez finalizada esta etapa, pasará al modo de espera (standby)

Cuando el usuario presione el botón de abrir la puerta, la balanza dentro del ascensor medirá el peso inicial, como inicialmente no hay nada dentro del ascensor, entonces aparecerá en pantalla el menú de configuración: donde el usuario podrá poner el piso al que desea llevar el paquete (en mi ejemplo hay 3 pisos: 0 1 y 2), y el peso de a 100gr (Siendo el limite de 900gr, ya que la balanza es de 1kg), para ello pulsara el botón de lvl tantas veces como piso al que quiera ir, por ejemplo, si quiere ir al segundo piso, presionará el botón 2 veces, en caso de que presione 3 veces, como solo hay 3 pisos, se reiniciará el contador de lvl, y volverá a 0; Lo mismo ocurrira con el peso, podrá presionar el boton hasta llegar a 800gr, luego de ello volvera a 0.
Cuando el usuario termine de setear los parametros, deberá presionar ambos botones simultáneamente, enviando los datos devuelta para que el ascensor chequee el peso del paquete puesto.

Si el peso supera el límite establecido, se activará una alarma en pantalla para indicar que se debe retirar el excedente. Cuando el usuario retire el paquete y la balanza registre un peso de cero, se habilitará nuevamente el modo de configuración para permitir un nuevo ciclo de funcionamiento. Si la balanza registra el peso adecuado, la puerta se cerrará y subirá o bajará de piso según el piso que haya puesto el usuario.

Acá es donde se apretan los botones que simulan ser los fines de carrera que serian ser apretados por el ascensor.

Cuando el ascensor llegue al piso correcto, abrirá sus puertas para que se retire el paquete. Una vez sin peso, volverá al menú de configuración.

Si no se ingresan nuevos parámetros, las puertas se cerrarán y el ascensor regresará al modo de espera.



### Componentes

- Raspberry Pi Pico
- Celda de carga de 1kg
- Modulo Amplificador HX711
- Display OLED Blanco 0.96 Interfaz I2C
- Botones
- LEDs




## Diagrama de Maquina de Estado

![](FSM.jpeg)
