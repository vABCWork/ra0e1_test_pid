
#include "misratypes.h"
#include "nvic.h"
#include "simple_R7FA0E107.h"
#include "delay.h"
#include "iwdt.h"

void IWDT_Refresh(void);

//
// IWDTアンダフロー時の処理 (IRQ 0)
//
void IWDT_NMIUNDF_IRQHandler(void) {

	while(1){
		R_PORT0->PODR_b.PODR13 = 1;       // P013 = High アラームLED点灯
		delay_ms(100);  // 100ms待ち
		R_PORT0->PODR_b.PODR13 = 0;       // P013 = High アラームLED消灯
		delay_ms(100);  // 100ms待ち
	}
}


//
// ウオッチドックタイマインターバル割り込みの許可　(IRQ=0の許可とNMI割り込みの禁止)
//
void IWDT_ini(void) {

	  NVIC_ICPR0 = 1UL << IWDT_NMIUNDF_IRQ;	// 保留中の割り込みをクリア
	  NVIC_ISER0 = 1UL << IWDT_NMIUNDF_IRQ; // ウォッチドッグタイマインターバル割り込みを許可

	  R_ICU->NMIER_b.IWDTEN = 0; // NMI割り込みを使用しない

}
//
// 独立ウオッチドックタイマのリフレッシュ
//
void IWDT_Refresh(void) {

  R_IWDT->IWDTRR = 0x00; // IWDTリフレッシュ要求
  R_IWDT->IWDTRR = 0xFF; // IWDTリフレッシュ要求
}
