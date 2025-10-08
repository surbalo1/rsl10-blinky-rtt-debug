// printf.h - Configuracion de salida de debug
// Permite elegir entre UART o RTT para los mensajes PRINTF

#ifndef PRINTF_H
#define PRINTF_H

// Opciones de salida
#define OUTPUT_DISABLED                -1
#define OUTPUT_UART                    0   // Ojo: conflicto con DIO5/boton
#define OUTPUT_RTT                     1   // Recomendado para este proyecto

// Por defecto deshabilitado
#ifndef OUTPUT_INTERFACE
    #define OUTPUT_INTERFACE           OUTPUT_DISABLED
#endif

// Configuracion para UART
#if OUTPUT_INTERFACE == OUTPUT_UART
    #define THREE_BLOCK_APPN(x, y, z)       x##y##z
    #define DMA_IRQn(x)                     THREE_BLOCK_APPN(DMA, x, _IRQn)
    #define DMA_IRQ_FUNC(x)                 THREE_BLOCK_APPN(DMA, x, _IRQHandler)
    #define VA_NARGS_IMPL(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, N, ...) N
    #define VA_NARGS(...) VA_NARGS_IMPL(__VA_ARGS__, 20, 19, 18, 17, 16, 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1)
    
    int UART_printf(const int narg, const char *sFormat, ...);
    #define PRINTF(...) UART_printf(VA_NARGS(__VA_ARGS__), __VA_ARGS__)
    void printf_init(void);
    void DMA_IRQ_FUNC(DMA_UART_TX)(void);

// Configuracion para RTT (usada en este proyecto)
#elif OUTPUT_INTERFACE == OUTPUT_RTT
    #include <SEGGER_RTT.h>
    void printf_init(void);
    #define PRINTF(...) SEGGER_RTT_printf(0, __VA_ARGS__)

// Sin salida de debug
#else
    #define PRINTF(...)
    #define printf_init()
#endif

#endif /* PRINTF_H */
