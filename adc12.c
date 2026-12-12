#include "misratypes.h"
#include "simple_R7FA0E107.h"
#include "nvic.h"
#include "delay.h"
#include "port.h"
#include "adc12.h"


volatile uint16_t  ad_cnt;

//
// A/D変換　完了割り込み
//
void ADC12_ADI_IRQHandler(void)
{

	ad_cnt = R_ADC_D->ADCR[0];	// 選択モードでのA/D変換結果　（AN001選択)

}


//
//  A/D コンバータの開始
//  A/D対象: AN001の入力値
//
void adc12_start(void)
{
	R_ADC_D->ADM0_b.ADCS = 1;	// A/D変換の開始
}

//
//  A/D コンバータの初期化
//
//
void adc12_ini(void)
{
	 R_MSTP->MSTPCRD_b.MSTPD16 = 0; // ADC12 のモジュールストップを解除

	 an001_ini();				// AN001(P011)　アナログ入力設定

	 R_ADC_D->ADM0 = 0x00;		// AD変換停止, 選択モード, 変換クロック(fAD)= PCLKB/32 = 1[MHz], 通常モード1
	 R_ADC_D->ADM1 = 0x20;		// ソフトウェアトリガ待機なしモード,ワンショット変換モード
	 R_ADC_D->ADM2 = 0x02;		// +側基準電圧=Vcc,-側基準電圧=Vss, 下限≦変換結果≦上限で割り込み発生, 分解能=12bit

	 R_ADC_D->ADUL = 0xff;		// AD変換結果 上限
	 R_ADC_D->ADLL = 0x00;		// AD変換結果 下限

	 R_ADC_D->ADS = 0x01;		// アナログ入力チャンネル　AN001

	 R_ADC_D->ADM0_b.ADCE = 1;	// A/D 電圧コンパレータ動作を許可
	 delay_us(4);				// 約 4[usec]待ち

	 NVIC_ICPR0 = 1UL << ADC12_ADI_IRQ;	// 保留中の割り込みをクリア
	 NVIC_ISER0 = 1UL << ADC12_ADI_IRQ;	// ADC12 ADI割り込みを許可

}


//
//  AN001 の設定 (P011, pin20)
//
void an001_ini(void)
{
		R_PMISC->PWPR_b.B0WI = 0; // PFSWEビットへの書き込み許可
		R_PMISC->PWPR_b.PFSWE = 1; // PmnPFSレジスタへの書き込み許可

		R_PFS->PORT[0].PIN[9].PmnPFS_b.PDR = 0;  // 方向: 出力
		R_PFS->PORT[0].PIN[9].PmnPFS_b.PSEL = 0; //
		R_PFS->PORT[0].PIN[9].PmnPFS_b.PMC = 1;  // アナログ入力機能

		R_PMISC->PWPR_b.PFSWE = 0; // PmnPFSレジスタへの書き込み禁止
		R_PMISC->PWPR_b.B0WI = 1;  // PFSWEビットへの書き込み禁止
}
