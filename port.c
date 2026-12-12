#include "misratypes.h"
#include "simple_R7FA0E107.h"
#include "port.h"


//
// SW入力、LED出力用ポートの定義
//
//  P010: Auto/Manual LED: Auto=点灯、Manual=消灯
//  P102: Run/Stop LED : Run=点灯、Stop=消灯
//  P013: Alarm LED 出力
//
//  P200: Auto/Manual 切り換え SW入力
//  P112: Run/Stop 切り換え　SW入力
//
//

void sw_led_port_ini(void)
{
		R_PMISC->PWPR_b.B0WI = 0; // PFSWEビットへの書き込み許可
		R_PMISC->PWPR_b.PFSWE = 1; // PmnPFSレジスタへの書き込み許可

								// P010: Auto/Manual LED: Auto=点灯、Manual=消灯
		R_PFS->PORT[0].PIN[10].PmnPFS_b.PODR = 0; // 出力データ: Low
		R_PFS->PORT[0].PIN[10].PmnPFS_b.PDR = 1;  // 方向: 出力
		R_PFS->PORT[0].PIN[10].PmnPFS_b.PSEL = 0; //


								// P102:  Run/Stop LED 出力
		R_PFS->PORT[1].PIN[2].PmnPFS_b.PODR = 0; // 出力データ: Low
		R_PFS->PORT[1].PIN[2].PmnPFS_b.PDR = 1;  // 方向: 出力
		R_PFS->PORT[1].PIN[2].PmnPFS_b.NCODR = 0; // 0: CMOS 出力
		R_PFS->PORT[1].PIN[2].PmnPFS_b.ISEL = 0; //IRQn 入力端子として使用しない
		R_PFS->PORT[1].PIN[2].PmnPFS_b.PSEL = 0; //

								// P013: Alarm LED 出力
		R_PFS->PORT[0].PIN[13].PmnPFS_b.PODR = 0; // 出力データ: Low
		R_PFS->PORT[0].PIN[13].PmnPFS_b.PDR = 1;  // 方向: 出力
		R_PFS->PORT[0].PIN[13].PmnPFS_b.PSEL = 0; //

								// P200:　Auto/Manual 切り換え SW入力
		R_PFS->PORT[2].PIN[00].PmnPFS_b.ISEL = 0; // IRQn 入力端子として使用しない
		R_PFS->PORT[2].PIN[00].PmnPFS_b.PMC = 0;  //

								// P112: Run/Stop 切り換え　SW入力
		R_PFS->PORT[1].PIN[12].PmnPFS_b.PDR = 0;  // 方向: 入力
		R_PFS->PORT[1].PIN[12].PmnPFS_b.PCR = 0;  // 入力プルアップ無効
		R_PFS->PORT[1].PIN[12].PmnPFS_b.PMC = 0;  //
		R_PFS->PORT[1].PIN[12].PmnPFS_b.NCODR = 0; //
		R_PFS->PORT[1].PIN[12].PmnPFS_b.ISEL = 0; // IRQn 入力端子として使用しない
		R_PFS->PORT[1].PIN[12].PmnPFS_b.PSEL = 0; //


		R_PMISC->PWPR_b.PFSWE = 0; // PmnPFSレジスタへの書き込み禁止
		R_PMISC->PWPR_b.B0WI = 1;  // PFSWEビットへの書き込み禁止
}


//
// デバック用端子　ON
//
void debug_port_on(void)
{
	R_PORT0->PODR_b.PODR12 = 1;	// P012 High (for debug)

}

//
// デバック用端子　OFF
//
void debug_port_off(void)
{
	R_PORT0->PODR_b.PODR12 = 0;	// P012 Low (for debug)
}

//
//  P012 の設定 (デバック用 出力ポート)
//
//  端子モード: デジタル入出力
//      方向 : 出力端子
//   出力データ: Low
//
void p012_ini(void)
{
		R_PMISC->PWPR_b.B0WI = 0; // PFSWEビットへの書き込み許可
		R_PMISC->PWPR_b.PFSWE = 1; // PmnPFSレジスタへの書き込み許可

		R_PFS->PORT[0].PIN[12].PmnPFS_b.PODR = 0; // 出力データ: Low
		R_PFS->PORT[0].PIN[12].PmnPFS_b.PDR = 1;  // 方向: 出力
		R_PFS->PORT[0].PIN[12].PmnPFS_b.PSEL = 0; // 端子モード:デジタル入出力
		R_PFS->PORT[0].PIN[12].PmnPFS_b.PMC = 0;  //

		R_PMISC->PWPR_b.PFSWE = 0; // PmnPFSレジスタへの書き込み禁止
		R_PMISC->PWPR_b.B0WI = 1;  // PFSWEビットへの書き込み禁止
}
