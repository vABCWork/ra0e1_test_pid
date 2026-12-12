
#define  RUN_STOP_SW_STATUS (R_PORT1->PIDR_b.PIDR12)   		// P112: RUN/STOP SW (SW1)
#define  Auto_Manual_SW_STATUS  (R_PORT2->PIDR_b.PIDR0)    // P200: Auto/Manual SW (SW2)

#define RUN_STOP_LED (R_PORT1->PODR_b.PODR2)			  // P102: RUN_STOP LED
#define Auto_Manual_LED (R_PORT0->PODR_b.PODR10)		 // P010: Auto_Manual LED

#define ALARM_LED (R_PORT0->PODR_b.PODR13)			     // P013: ALARM LED

void mode_change(void);

void sw1_sw2_input_check( uint8_t id );

