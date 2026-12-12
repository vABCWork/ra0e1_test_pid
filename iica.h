
extern uint16_t slg_buffer_0[4];
extern uint16_t slg_buffer_1[4];
extern uint16_t slg_buffer_3[4];

extern volatile uint8_t  iic_com_over_fg;

void slg_47011_adres_ini(void);
void slg_47011_buffer_rd( uint8_t slg_index );
void iica_rd_slg_47011(uint16_t rd_adrs, uint8_t iic_slv_adrs);
void iica_sd_start(void);

void IICA0_TXRXI_IRQHandler(void);

void iica_start_condition(void);
void iica_ini(void);

void p109_sdda0_p110_scla0(void);
