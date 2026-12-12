#include "misratypes.h"
#include "simple_R7FA0E107.h"
#include "nvic.h"
#include "port.h"
#include "key.h"
#include "adc12.h"
#include "tau.h"


volatile	uint8_t flg_interval;


//
//  タイマアレイユニット (TAU) チャンネル 0　の割り込み処理
//　　 200[msec]毎に発生
//
void TAU0_TMI00_IRQHandler(void)
{
	flg_interval = 1;

}


//
//  タイマアレイユニット (TAU) チャンネル 1　の割り込み処理
//　　 10[msec]毎に発生
//
void TAU0_TMI01_IRQHandler(void)
{
	sw1_sw2_input_check(0);		// RUN/STOPキー入力チェック
	sw1_sw2_input_check(1);		// Auto/Manualキー入力チェック

	adc12_start();				// ADC12変換開始
}


// タイマアレイユニット(TAU)の初期化
//  1) モジュールストップの解除
//  2) 動作クロック設定
//     入力クロック供給とクロック分周比設定
//    CK00 = 125[KHz]  (PCLKB = 32[MHz] )
//           32MHz/ 2^8 = 32000 KHz/256= 125 [KHz]
//
void tau0_ini(void)
{
	R_MSTP->MSTPCRD_b.MSTPD0 = 0;	// TAUモジュールストップの解除

	R_TAU->TOL0 = 0x0000;			// 全チャンネル正論理(active High)
	R_TAU->TPS0_b.PRS0 = 8;			// CK00 = PCLKB / 256 = 125 kHz
}

//
//  タイマアレイユニット (TAU) チャンネル 0　の初期化
//   インターバルタイマ:　200msecの定周期で、割り込み発生させる設定
//   PCLKB = 32[MHz], 動作クロック CK00 = 32[MHz]/256 = 125[KHz],  1カウント= 8[usec]
//   200[msec] = カウント数 * 8[usec]
//   カウント数 = 25000

void tau0_ch0_ini(void)
{
	R_TAU->TDR0[0].TDR0n = 25000 - 1U;	// 周期=200msec, 200000[usec]/8 =  25000カウント

	R_TAU->TMR0_b[0].OPIRQ = 1;		// カウント終了割り込みを許可
	R_TAU->TMR0_b[0].MD = 0;		// インターバル・タイマモード
	R_TAU->TMR0_b[0].CIS = 0;
	R_TAU->TMR0_b[0].STS = 0;
	R_TAU->TMR0_b[0].MASTER_SPLIT = 0;
	R_TAU->TMR0_b[0].CCS = 0;
	R_TAU->TMR0_b[0].CKS = 0;		// 動作クロックにCK00を選択

	NVIC_ICPR0 = 1UL << TAU0_TMI00_IRQ;	// 保留中の割り込みをクリア
	NVIC_ISER0 = 1UL << TAU0_TMI00_IRQ;	// TAU0 ch00割り込みを許可
	R_TAU->TS0 = 0x0001U;			// チャネル00カウント開始
}


//
//  タイマアレイユニット (TAU) チャンネル 1　の初期化
//   インターバルタイマ:　10msecの定周期で、割り込み発生させる設定
//   PCLKB = 32[MHz], 動作クロック CK00 = 32[MHz]/256 = 125[KHz],  1カウント= 8[usec]
//   10[msec] = カウント数 * 8[usec]
//   カウント数 = 1250

void tau0_ch1_ini(void)
{
	R_TAU->TDR0[1].TDR0n = 1250 - 1U;	// 周期=10msec, 10000[usec]/8 =  1250カウント

	R_TAU->TMR0_b[1].OPIRQ = 1;		// カウント終了割り込みを許可
	R_TAU->TMR0_b[1].MD = 0;		// インターバル・タイマモード
	R_TAU->TMR0_b[1].CIS = 0;
	R_TAU->TMR0_b[1].STS = 0;
	R_TAU->TMR0_b[1].MASTER_SPLIT = 0;
	R_TAU->TMR0_b[1].CCS = 0;
	R_TAU->TMR0_b[1].CKS = 0;		// 動作クロックにCK00を選択

	NVIC_ICPR0 = 1UL << TAU0_TMI01_IRQ;	// 保留中の割り込みをクリア
	NVIC_ISER0 = 1UL << TAU0_TMI01_IRQ;	// TAU0 ch01割り込みを許可

	R_TAU->TS0 = 0x0002U;			// チャネル01カウント開始
}



//
// TAU0 Ch4のCh5 PWM初期化
// Ch4:マスタ、Ch5:スレーブ
// PWM出力: TO05(P201)
// PCLKB=32MHz, CK00=PCLKB/256=125kHz, 1カウント= 8[usec]
//
//  PWM周期=200msec , 200000[usec]/8 =  25000カウント
//
void tau0_ch4_ch5_pwm_ini(void)
{
	R_TAU->TT0 = 0x0030;		// Ch4とCh5停止

	R_TAU->TMR0[4] = 0x0801;	// Ch4: Ch5とペア動作するPWMマスタ(b11 Master=1)
								// 動作クロック=CK00、スタートトリガ=ソフトウェア
								// インターバルタイマモード(PWMマスタ), カウント開始時に割り込み発生

	R_TAU->TMR0[5] = 0x0409;	// Ch5: Ch4とペア動作するPWMスレーブ、動作クロック=CK00
								//  スタートトリガ=マスタチャンネルの割り込み信号
								// ワンカウントモード(PWMのスレーブ),カウント動作中のスタート・トリガを有効とする


	R_TAU->TDR0[4].TDR0n = 25000 - 1U;	// PWM周期=200msec, 200000[usec]/8 =  25000カウント
	R_TAU->TDR0[5].TDR0n = 12500;		// デューティ比=50%で初期化

    R_TAU->TOM0 = 0x0020;		// Ch5のタイマ出力モード:スレーブチャネル出力モード
    R_TAU->TOE0 = 0x0020;		// Ch5のタイマ出力を許可

	R_TAU->TS0 = 0x0030;	// Ch4とCh5カウント開始
}


//
// P201をTAU0 ch5 (TO05) 出力に設定
//
void p201_tau05_ini(void)
{
	R_PMISC->PWPR_b.B0WI = 0;  // PFSWEビットへの書き込み許可
	R_PMISC->PWPR_b.PFSWE = 1; // PmnPFSレジスタへの書き込み許可

	R_PFS->PORT[2].PIN[1].PmnPFS_b.PSEL = 1;	// P201をTAU0 ch5 (TO05) 出力に設定
    R_PFS->PORT[2].PIN[1].PmnPFS_b.ISEL = 0;   // IRQn 入力端子として使用しない
    R_PFS->PORT[2].PIN[1].PmnPFS_b.NCODR = 0;  // N チャネルオープンドレイン制御:CMOS出力
    R_PFS->PORT[2].PIN[1].PmnPFS_b.PDR = 1;		// 出力（出力端子として機能）

	R_PMISC->PWPR_b.PFSWE = 0; // PmnPFSレジスタへの書き込み禁止
	R_PMISC->PWPR_b.B0WI = 1;  // PFSWEビットへの書き込み禁止

}

