
#include "misratypes.h"
#include "nvic.h"
#include "simple_R7FA0E107.h"
#include "uart.h"
#include "dtc.h"

struct dtcreg_full RXI0_DTC; // 転送情報 (受信用)
struct dtcreg_full TXI0_DTC; // 転送情報 (送信用)

//
//  DTC 初期設定
//  ROM: 64KB : 0x000 0000 ～ 0x000 ffff
//
//  DTCベクタ 先頭アドレス : 0xffff fe00
//  (ROM CRC32のアドレス :0x0000 fffc)
//
// 注: DTCモジュールストップはReset後、デフォルトで解除されているので、解除処理は不要

void initDTC(void) {

  R_DTC->DTCVBR = 0x0000fc00; // DTCベクタ 先頭アドレス

  set_dtc_rxi0(); // RXI0 受信用 DTC設定

  R_DTC->DTCST_b.DTCST = 1; // DTC転送許可
}

//
//  TXI0 送信用 DTC設定  (送信データ作成後に実行)
//  SAU0_UART_TXI0（転送終了割り込み)(IRQ=18)により、DTC起動。
//    sd_data[] を SDR00 のDAT へ書き込み
//
//  転送モード: ノーマル転送
//  転送元(アドレスインクリメント) :  SCI1　送信バッファ sd_data
//  転送先(アドレス固定) :   R_SAU0->SDR_b[0].DAT
//  転送size   :バイト転送(8bit)
//  転送回数: 送信バイト数
//            転送回数終了後、CPU割り込み(SAU0_UART_TXI0（転送終了割り込み)(IRQ=18))発生に設定
//
//  ノーマル転送: 1 回の転送要求で、1 バイト、1 ワードまたは1
//  ロングワードの転送を行います。転送回数は1 ～ 65536です。
//                転送元アドレスと転送先アドレスは、インクリメント、デクリメント、または固定にそれぞれ設定できます。
//
//

void set_dtc_txi0(void) {

	R_DTC->DTCCR_b.RRS = 0x0;  //転送情報のリードスキップを行わない

  TXI0_DTC.MRA = 0x08; // ノーマル転送、バイト(8 bit)転送、SAR転送後インクリメント
  TXI0_DTC.MRB = 0x00; // DARレジスタ固定、指定した回数のデータ転送が終了したとき、CPUへの割り込み要求発生

  TXI0_DTC.SAR = &sd_data[1];     // ソースアドレス
  TXI0_DTC.DAR = &(R_SAU0->SDR[0]); // デスティネーションアドレス
  TXI0_DTC.CRA = DTC_UART_SND_NUMBER - 1;        // 転送回数 設定

  R_DTC->DTCCR_b.RRS = 0x1;  //転送情報のリードスキップを行う

  R_ICU->DTCENSET_b[0].SET18 = 0x01; // IRQ番号=イベント番号 18(TXI0)による DTC許可
  while (R_ICU->DTCENST_b[0].ST18 == 0x00) {  // DTC許可待ち
  }

  NVIC_ISER0 = (1UL << SAU0_UART_TXI0_IRQ); // TXI0 割り込み許可

}

//
//  UART0 受信用 DTC設定
//  SAU0_UART_RXI0(UART0 受信転送終了)(IRQ=27)により、DTC起動。
//    SDR01のDATを rcv_data[]へ転送
//
//  転送モード: ノーマル転送
//  転送元(アドレス固定) :  SCI1のレシーブデータレジスタ R_SAU0->SDR_b[1].DAT
//  転送先(アドレスインクリメント) :  SCI1 受信バッファ rcv_data
//  転送size   :バイト転送(8bit)
//  転送回数: 8回
//            8byte受信終了後、CPU割り込み(SAU0_UART_RXI0(UART0
//            受信転送終了)(IRQ=27))発生用に設定 コマンド長は、8byte固定
//
//  ノーマル転送: 1 回の転送要求で、1 バイト、1 ワードまたは1
//  ロングワードの転送を行います。転送回数は1 ～ 65536です。
//                転送元アドレスと転送先アドレスは、インクリメント、デクリメント、または固定にそれぞれ設定できます。
//
//

void set_dtc_rxi0(void) {

  R_DTC->DTCCR_b.RRS = 0x0;  //転送情報のリードスキップを行わない

  RXI0_DTC.MRA = 0x04; // ノーマル転送、バイト(8 bit)転送、SAR固定
  RXI0_DTC.MRB = 0x08; // 転送後DARレジスタをインクリメント、指定した回数のデータ転送が終了したとき、CPUへの割り込み要求発生

  RXI0_DTC.SAR = &(R_SAU0->SDR[1]); // ソースアドレス SDR01 (RXD0)
  RXI0_DTC.DAR = &rcv_data[0];      // デスティネーションアドレス
  RXI0_DTC.CRA = DTC_UART_RCV_NUMBER;            // 転送回数

  R_DTC->DTCCR_b.RRS = 0x1;  //転送情報のリードスキップを行う

  R_ICU->DTCENSET_b[0].SET27 = 0x01; // イベント番号 27(RXI0)による DTC許可
  while (R_ICU->DTCENST_b[0].ST27 == 0x00) {  // DTC許可待ち
  }

  NVIC_ISER0 = (1UL << SAU0_UART_RXI0_IRQ); // RXI0 割り込み許可

}
