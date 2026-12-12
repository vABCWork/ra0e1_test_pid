#include "misratypes.h"
#include "simple_R7FA0E107.h"
#include "nvic.h"
#include "uart.h"
#include "tau.h"
#include "iica.h"
#include "dtc.h"
#include "delay.h"
#include "port.h"
#include "temp_cal.h"
#include "control.h"
#include "dataflash.h"
#include "adc12.h"
#include "key.h"
#include "iwdt.h"

int main(void)
{
	// 割り込み優先度の設定 0～128 : 0が最高優先度、128が最低優先度
	NVIC_IPR[IWDT_NMIUNDF_IRQ] = 16;
	NVIC_IPR[SAU0_UART_RXI0_IRQ] = 40;
	NVIC_IPR[SAU0_UART_TXI0_IRQ] = 40;
	NVIC_IPR[ADC12_ADI_IRQ] = 50;
	NVIC_IPR[TAU0_TMI01_IRQ] = 60;
	NVIC_IPR[TAU0_TMI00_IRQ] = 64;
	NVIC_IPR[IICA0_TXRXI_IRQ] = 80;


	IWDT_ini();					// ウォッチドッグタイマインターバル割り込みの許可
	p012_ini();					//P012 出力ポート設定(debug用)
	sw_led_port_ini();			// SW,LEDポートの設定

	tau0_ini();					// TAU0初期化
	tau0_ch0_ini();				// 200msecタイマ初期化
	tau0_ch1_ini();				// 10msecタイマ初期化
	tau0_ch4_ch5_pwm_ini();		// PWM初期化 (Ch4,Ch5)
	p201_tau05_ini();			// P201をTAU0 ch5 (TO05) 出力に設定

	iica_ini();				    // IICA0マスタ初期化 (1[Mbps], 割り込み使用)
	slg_47011_adres_ini();		// SLG I2Cアドレス設定

	sau0_uart_ch0_ini();		// UART0初期化
	initDTC();				    // DTC起動

	adc12_ini();				// ADC12初期化 (AN001, 割り込み使用)


	__asm volatile ("cpsie i");	// 割り込み許可

	data_flash_enable();		// データフラッシュ リードモード

	pid_para_ini();			// PIDパラメータ初期設定
	mode_run_stop = 0;		// Stopモード
	mode_auto_manual = 0;	// Manualモード

	rxi0_cnt = 0;  //　受信割り込み回数のクリア
	txi0_cnt = 0;  //　送信割り込み回数のクリア


	while (1)
	{
		if ( flg_interval == 1 ) {   // 200msec毎
			flg_interval = 0;		// 周期(200msec)フラグのクリア

			slg_47011_buffer_rd(0);  // SLG (0x28) からデータ読み出し
			slg_temp_cal(0);	 //  SLG(0x28) データによる温度計算 9.6[msec]

			slg_47011_buffer_rd(1);  // SLG (0x30) からデータ読み出し
			slg_temp_cal(1);	     //  SLG(0x30) データによる温度計算 5.9[msec] (サーミスタの計算を含まない)

			pre_pid_pv_temp = pid_pv_temp;  // 更新前に1つ前の値としてコピー
			pid_pv_temp = slg_ch0_temp[0];  // 制御用のPV値 = SLG(0x28)のch0

			temp_control();		// 制御演算

			 mode_change();			// モード切り換え
		}

		 if ( rcv_over == 1 ) {	// コマンド受信完了
			 rcv_over = 0;		// コマンド受信フラグのクリア
			 delay_ms(5);		   // 5ms待つ
			 comm_cmd();		// レスポンス作成、送信  DTC転送起動
		}

		 IWDT_Refresh(); // IWDTリフレッシュ要求
	}
}
