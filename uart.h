
extern volatile uint8_t  rcv_data[64];
extern	volatile uint8_t rcv_over;
extern  volatile uint8_t  rcv_cnt;
extern volatile uint8_t rxi0_cnt;


extern volatile uint8_t sd_data[64];
extern volatile uint8_t send_num;
extern volatile uint8_t txi0_cnt;


void SAU0_RXI0_IRQHandler(void);
void SAU0_TXI0_IRQHandler(void);

uint16_t buf_crc_cal( volatile uint8_t *buf, uint16_t size);
void sau0_uart_ch0_ini(void);

void p100_rxd0_p101_txd0(void);

void comm_cmd(void);

void  resp_monitor_read(void);
void resp_para_write(void);
void resp_mode_write(void);
void resp_mv_write(void);
