// app.c - Control de LED con boton usando interrupciones
// Usa RTT para debug en lugar de UART para evitar conflictos de pines

#define OUTPUT_INTERFACE OUTPUT_RTT

#include "app.h"
#include <printf.h>

// Inicializa RTT para los mensajes de debug
void printf_init(void)
{
    SEGGER_RTT_Init();
}

// Manejador de interrupcion del boton
void DIO0_IRQHandler(void)
{
    static uint8_t ignore_next_dio_int = 0;

    PRINTF("[DEBUG] Interrupcion del boton detectada\n");

    // Sistema de debounce: ignora la siguiente interrupcion despues de cada presion
    if (ignore_next_dio_int == 1)
    {
        ignore_next_dio_int = 0;
        PRINTF("[DEBUG] Interrupcion ignorada (debounce)\n");
    }
    else if (DIO_DATA->ALIAS[BUTTON_DIO] == 0)
    {
        ignore_next_dio_int = 1;

        // Toggle del LED
        if (led_toggle_status == 1)
        {
            led_toggle_status = 0;
            Sys_GPIO_Set_Low(LED_DIO);
            PRINTF(">>> BOTON PRESIONADO: LED APAGADO <<<\n");
        }
        else
        {
            led_toggle_status = 1;
            Sys_GPIO_Set_High(LED_DIO);
            PRINTF(">>> BOTON PRESIONADO: LED ENCENDIDO <<<\n");
        }
    }
}

// Inicializacion del sistema
void Initialize(void)
{
    PRINTF("[DEBUG] Iniciando configuracion del sistema...\n");

    // Deshabilitar interrupciones durante configuracion
    __set_PRIMASK(PRIMASK_DISABLE_INTERRUPTS);
    Sys_NVIC_DisableAllInt();
    Sys_NVIC_ClearAllPendingInt();
    PRINTF("[DEBUG] Interrupciones deshabilitadas\n");

    // Pin de recuperacion para evitar brick
    DIO->CFG[RECOVERY_DIO] = DIO_MODE_INPUT | DIO_WEAK_PULL_UP |
                             DIO_LPF_DISABLE | DIO_6X_DRIVE;
    while (DIO_DATA->ALIAS[RECOVERY_DIO] == 0);
    PRINTF("[DEBUG] Modo de recuperacion verificado\n");

    // Configurar LED como salida
    Sys_DIO_Config(LED_DIO, DIO_MODE_GPIO_OUT_0);
    PRINTF("[DEBUG] DIO6 (LED) configurado como salida\n");

    // Configurar boton como entrada con pull-up
    Sys_DIO_Config(BUTTON_DIO, DIO_MODE_GPIO_IN_0 | DIO_WEAK_PULL_UP |
                   DIO_LPF_DISABLE);
    PRINTF("[DEBUG] DIO5 (boton) configurado como entrada\n");

    // Configurar interrupcion del boton con debounce por hardware
    Sys_DIO_IntConfig(0,
                      DIO_EVENT_TRANSITION | DIO_SRC(BUTTON_DIO) |
                      DIO_DEBOUNCE_ENABLE,
                      DIO_DEBOUNCE_SLOWCLK_DIV1024, 49);
    NVIC_EnableIRQ(DIO0_IRQn);
    PRINTF("[DEBUG] Interrupcion del boton habilitada\n");

    printf_init();

    // Habilitar interrupciones
    __set_PRIMASK(PRIMASK_ENABLE_INTERRUPTS);
    PRINTF("[DEBUG] Interrupciones habilitadas\n");
}

// Main loop
int main(void)
{
    Initialize();
    
    PRINTF("\n===================================\n");
    PRINTF("  DISPOSITIVO INICIALIZADO\n");
    PRINTF("  Presiona el boton (SW2) para\n");
    PRINTF("  encender/apagar el LED\n");
    PRINTF("===================================\n\n");

    // Estado inicial: LED apagado
    led_toggle_status = 0;
    Sys_GPIO_Set_Low(LED_DIO);
    PRINTF("[ESTADO INICIAL] LED: APAGADO\n");

    // Loop principal - solo mantener watchdog
    while (1)
    {
        Sys_Watchdog_Refresh();
        // El LED se controla por interrupcion, no hace falta polling
    }
}
