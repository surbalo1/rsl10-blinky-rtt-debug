// app.h - Control de LED con boton en RSL10
// Proyecto basado en ejemplo de ON Semiconductor

#ifndef APP_H
#define APP_H

#include <rsl10.h>

// Macros para configuracion DIO
#define CONCAT(x, y)                    x##y
#define DIO_SRC(x)                      CONCAT(DIO_SRC_DIO_, x)

// Pines de la placa EVB
#define BUTTON_DIO                      5    // Boton SW2
#define LED_DIO                         6    // LED verde
#define RECOVERY_DIO                    12   // Pin de recuperacion

// Estado del LED (modificado por interrupcion)
volatile uint8_t led_toggle_status;

// Funciones
extern void DIO0_IRQHandler(void);
void Initialize(void);

#endif
