
#define NVIC_ISER0   (*(volatile uint32_t *)0xE000E100UL) // 割り込み有効化 Int Set Register
#define NVIC_ICER0   (*(volatile uint32_t *)0xE000E180UL) // 割り込み無効化 Int Clear Register
#define NVIC_ICPR0   (*(volatile uint32_t *)0xE000E280UL) // 割り込み保留クリア Int Clera Pending

#define NVIC_IPR     ((volatile uint8_t *)0xE000E400UL) // 割り込み優先度レジスタ

#define IWDT_NMIUNDF_IRQ 0U
#define SAU0_UART_TXI0_IRQ 18U
#define TAU0_TMI00_IRQ 19U
#define IICA0_TXRXI_IRQ 26U
#define SAU0_UART_RXI0_IRQ 27U
#define TAU0_TMI01_IRQ 28U
#define ADC12_ADI_IRQ 31U


