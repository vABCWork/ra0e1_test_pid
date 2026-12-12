#include "misratypes.h"
#include "simple_R7FA0E107.h"
#include "nvic.h"
#include "iica.h"


uint8_t slg_adrs[4];	 // IIC スレーブアドレス  7bitアドレス( 例:100 0000 = 0x40 ), 4個分

uint16_t slg_buffer_0[4];      // SLG47011 Buffer0 resultの値
uint16_t slg_buffer_1[4];      // SLG47011 Buffer1 resultの値

uint16_t slg_buffer_3[4];      // SLG47011 Buffer3 resultの値


volatile uint8_t iic_rcv_data[16];   // IIC受信データ
volatile uint8_t iic_sd_data[32];    // 送信データ
volatile uint8_t iic_sd_pt;	     // 送信データ位置
volatile uint8_t iic_rcv_pt;         // 受信データ位置

volatile uint8_t  iic_sd_num;	    // 送信データ数(スレーブアドレスを含む)
volatile uint8_t  iic_rcv_num;      // 受信データ数
volatile uint8_t  iic_com_over_fg;  // 1:STOPコンディションの検出時

volatile uint8_t  iic_int_cnt;     // 割り込み発生回数

// IICA0 割り込み　（マスタ送受信用)
// 割り込みに入る条件:
//  1)スレーブからのACK受信(またはNACK受信）
//  2)マスタからのACKとNACKの送信時
//　 3)STOP検出時
//
// IICCTL00のWTIM :クロックストレッチの制御と、割り込み要求
// WTIM = 1 :第9クロックサイクルの立ち下がりエッジで割り込み要求発生。
//           クロックパルスが9つ出力された後、クロック出力はLow レベルとなり、クロックストレッチが設定される。
//

void IICA0_TXRXI_IRQHandler(void){

	iic_int_cnt = iic_int_cnt + 1;		// 割り込み発生回数のインクリメント

	if ( R_IICA0->IICS0_b.SPD == 1 ) {		// ストップコンディション検知している。
		 iic_com_over_fg = 1;			// IIC通信完了フラグのセット
		 return;
	}
	if ( iic_int_cnt == 1  ) {   // 1回目の割り込みの場合
	     if ( R_IICA0->IICS0_b.ACKD == 1 ) {	   // ACK受信
		    R_IICA0->IICA0 = iic_sd_data[iic_sd_pt];     // データの送信
		    iic_sd_pt++;			 // 送信位置の更新
		}
		else{			    	// NACK受信
		    R_IICA0->IICCTL00_b.SPT = 1;		    // ストップ・コンディション発行
		}
	 }

    else if ( iic_int_cnt == 2  ) {   // 2回目の割り込み
	    R_IICA0->IICA0 = iic_sd_data[iic_sd_pt];     // データの送信
	    iic_sd_pt++;			 // 送信位置の更新
     }

     else if ( iic_int_cnt == 3 ) {		// 3回目の割り込み
	    iica_start_condition();		// スタートコンディションの発行
        R_IICA0->IICA0 = iic_sd_data[iic_sd_pt];    // スレーブアドレスの送信(R/#W=1)
       iic_sd_pt++;		       // 送信位置の更新
     }
     else if ( iic_int_cnt == 4 ) {	// 4回目の割り込み
    	R_IICA0->IICCTL00_b.WTIM = 0; // 8クロックの立下りで割り込み要求
  	    R_IICA0->IICCTL00_b.WREL = 1;		    // クロスストレッチの解除
  	}
     else if ( iic_int_cnt == 5 ) {	// 5回目の割り込み
     	iic_rcv_data[iic_rcv_pt] = R_IICA0->IICA0;	// 受信データの格納
     	iic_rcv_pt++;							// 受信位置の更新
     	R_IICA0->IICCTL00_b.WREL = 1;		    // クロスストレッチの解除
     }
     else if ( iic_int_cnt == 6 ) {		// 6回目の割り込み
     	iic_rcv_data[iic_rcv_pt] = R_IICA0->IICA0;	// 受信データの格納
     	iic_rcv_pt++;			// 受信位置の更新

     	R_IICA0->IICCTL00_b.ACKE = 0; 	// NACK設定
     	R_IICA0->IICCTL00_b.WTIM = 1; 	// 9クロックの立下りで割り込み要求
     	R_IICA0->IICCTL00_b.WREL = 1;   // クロスストレッチの解除
     }

     else if ( iic_int_cnt == 7 ) {	// 7回目の割り込み
    	R_IICA0->IICCTL00_b.ACKE = 1; 		// ACK設定
     	R_IICA0->IICCTL00_b.SPT = 1;		// ストップ・コンディション発行
     }
}


// SLG47011 I2Cスレーブアドレス(7 bit)の設定
//
void slg_47011_adres_ini(void)
{
	slg_adrs[0] = 0x28;	// SLG 1個目のI2Cアドレス
	slg_adrs[1] = 0x30;	// SLG 2個目
	slg_adrs[2] = 0x00; // SLG 3個目(未使用)
	slg_adrs[3] = 0x00;	// SLG 4個目（未使用)
}


//
//    SLG4701の Buffer0 result, Buffer1 result, Buffer3 result からのデータ読み出し
//   入力: slg_index ( 0～3 )
//         slg_adrs[slg_index] : SLGのI2Cアドレス
//
void slg_47011_buffer_rd( uint8_t slg_index )
{
	iica_rd_slg_47011( 0x2212, slg_adrs[slg_index] );  // Buffer0 result読み出し

	while( iic_com_over_fg != 1 ) {    // 送受信完了待ち
	}

	slg_buffer_0[slg_index] = iic_rcv_data[0];	// 受信データをバッファへ格納
	slg_buffer_0[slg_index] = ( slg_buffer_0[slg_index] << 8 ) | iic_rcv_data[1];


	iica_rd_slg_47011( 0x2224, slg_adrs[slg_index] );  // Buffer1 result読み出し
	while( iic_com_over_fg != 1 ) {    // 送受信完了待ち
	}

	slg_buffer_1[slg_index] = iic_rcv_data[0];	// 受信データをバッファへ格納
	slg_buffer_1[slg_index] = ( slg_buffer_1[slg_index] << 8 ) | iic_rcv_data[1];


	iica_rd_slg_47011( 0x2248, slg_adrs[slg_index] );  // Buffer3 result読み出し
	while( iic_com_over_fg != 1 ) {    // 送受信完了待ち
	}

	slg_buffer_3[slg_index] = iic_rcv_data[0];	// 受信データをバッファへ格納
	slg_buffer_3[slg_index] = ( slg_buffer_3[slg_index] << 8 ) | iic_rcv_data[1];

}


//  SLGからのデータ読み出し　(マスタ送受信)(割り込み使用)

// 入力: rd_adrs 読み出しアドレス
//               Buffer0 result = 0x2212
//               Buffer1 result = 0x2224
//               Buffer2 result = 0x2236
//               Buffer3 result = 0x2248
//
//  iic_slv_adrs: SLGスレーブアドレス 7bitアドレス( 例:100 0000 = 0x40 )
//
// IIC 送信バッファ
//   　iic_sd_data[0] : スレーブアドレス(7bit) + 0(=wite)
//                [1] : 読み出しアドレス 上位バイト
//                [2] : 読み出しアドレス 下位バイト
//                [3] : スレーブアドレス(7bit) + Rdビット(1)
//

void iica_rd_slg_47011(uint16_t rd_adrs, uint8_t iic_slv_adrs)
{

	iic_sd_pt = 0;	    // 送信データ位置
	iic_rcv_pt = 0;     // 受信データ位置
	iic_int_cnt = 0;    // 割り込み発生回数のクリア

	iic_sd_data[0] = ( iic_slv_adrs << 1 ) ;  // スレーブアドレスへ書き込み
	iic_sd_data[1] = ( rd_adrs >> 8 );
	iic_sd_data[2] = rd_adrs;
	iic_sd_data[3] = ( iic_sd_data[0] | 0x01);   // 読み出し用　スレーブアドレス

	iica_sd_start();		// IICA 送信開始

}


//  IIC 送信開始
// MSTS0 : IICA ステータス・レジスタ0（IICS0）の bit7
//

void iica_sd_start(void)
{
	iic_sd_pt = 0;			// 送信データ位置クリア
	iic_rcv_pt = 0;         // 受信データ位置クリア
	iic_com_over_fg = 0;	 // 通信完了フラグのクリア

	iica_start_condition();	  // スタートコンディションの発行

    R_IICA0->IICA0 = iic_sd_data[iic_sd_pt];  // スレーブアドレスの送信

    iic_sd_pt++;			 // 送信位置の更新
					 	 	 // スレーブからのACK応答で、割り込みに入る

}

//
// スタート(リスタート）コンディションの発行
// 22.3.16 通信予約
//(2)通信予約が禁止されている場合 (IICF0.IICRSV = 1)
//	スタート・コンディションが生成されたかまたは拒絶されたかは、STCF0（IICF0 レジスタのビット7）で確認でき
//ます。IICCTL00.STT＝1 としてからIICF0.STCF がセット（1）されるまで、fmckの5 クロックの時間がかかりますので、ソフトウェアにより
//この時間を確保してください p493
//
void iica_start_condition(void)
{
	R_IICA0->IICCTL00_b.STT = 1;	// スタートコンディションの発行  (マスタ送信の開始)

	__asm volatile (			    // スタートコンディション検出用の待ち時間
	    "nop \n"
	    "nop \n"
	    "nop \n"
	    "nop \n"
	    "nop \n"
	    "nop \n"
	    "nop \n"
	    "nop \n"
	    "nop \n"
	    "nop \n"
	);

					// スタートコンディション発行できない場合、ループ
	while( R_IICA0->IICF0_b.STCF ) {		// スタート・コンディション発行できず、IICCTL00.STT フラグ・クリア
	}

//	while( R_IICA0->IICS0_b.STD == 0 ) {		// スタート・コンディションを検出待ち
//	}


}




//
//
//  IICA(I2C)  初期化処理
//
//  PCLKB = 32 MHz, fMCK = 16 MHz
//  転送クロック　= fMCK/(IICWL0 +IICWH0) = 1 [MHz]
//               IICWL0 = 8, IICWH0 = 8
//   実測: 890[KHz]
//
void iica_ini(void) {

  R_MSTP->MSTPCRB_b.MSTPB10 = 0; // IICA のモジュールストップを解除
  R_IICA0->IICCTL00_b.IICE = 0;  // 設定中はIICAを停止

  R_IICA0->IICCTL00_b.ACKE = 1; // ACK制御有効
  R_IICA0->IICCTL00_b.WTIM = 1; // 9クロックの立下りで割り込み要求
  R_IICA0->IICCTL00_b.SPIE = 1; // STOP検出割り込み有効

  R_IICA0->IICCTL01_b.PRS = 1; // IICA動作クロック(fMCK)=PCLKB(32[MHz])の2分周, 16[MHz]
  R_IICA0->IICCTL01_b.DFC = 1; // デジタルフィルタ ON
  R_IICA0->IICCTL01_b.SMC = 1; // ファーストモード(max 400[KHz]) or ファーストモードプラス(max 1[MHz])
  R_IICA0->IICCTL01_b.SVADIS = 1; // スレーブアドレス検出を禁止しマスタ専用にする

  R_IICA0->IICWL0 = 0x08;     // SCL Low幅
  R_IICA0->IICWH0 = 0x08;     // SCL High幅

  R_IICA0->IICF0_b.IICRSV = 1;	// 通信予約の禁止
  R_IICA0->IICF0_b.STCEN = 1;	// ストップコンディション検知せずに、スタートコンディション生成許可

  NVIC_ICPR0 = 1UL << IICA0_TXRXI_IRQ; // 保留中の割り込みをクリア
  NVIC_ISER0 = 1UL << IICA0_TXRXI_IRQ; // IICA0割り込みを許可

  R_IICA0->IICCTL00_b.IICE = 1; // IICA動作許可

  p109_sdda0_p110_scla0();		// P109 = SDDA0, P110 = SCLA0 に設定

}


//
//   P109 = SDDA0, P110 = SCLA0 に設定
//
//  参考: 「RA0E1 ユーザズマニュアル 」　「16.5.5 代替機能使用時の注意事項」
//
void p109_sdda0_p110_scla0(void) {
  R_PMISC->PWPR_b.B0WI = 0;  // PFSWEビットへの書き込み許可
  R_PMISC->PWPR_b.PFSWE = 1; // PmnPFSレジスタへの書き込み許可

  R_PFS->PORT[1].PIN[9].PmnPFS_b.PSEL = 3; // P109=SDDA0 設定
  R_PFS->PORT[1].PIN[9].PmnPFS_b.ISEL = 0; // IRQn 入力端子として使用しない
  R_PFS->PORT[1].PIN[9].PmnPFS_b.NCODR = 1; // N チャネルオープンドレイン制御:NMOS オープンドレイン出力
  R_PFS->PORT[1].PIN[9].PmnPFS_b.PMC = 0; // デジタル入出力(アナログ入力ではない）
  R_PFS->PORT[1].PIN[9].PmnPFS_b.PDR = 1; // 出力（出力端子として機能）

  R_PFS->PORT[1].PIN[10].PmnPFS_b.PSEL = 3; // P110:SCLA0設定
  R_PFS->PORT[1].PIN[10].PmnPFS_b.ISEL = 0; // IRQn 入力端子として使用しない
  R_PFS->PORT[1].PIN[9].PmnPFS_b.NCODR = 1; // N チャネルオープンドレイン制御:NMOS オープンドレイン出力
  R_PFS->PORT[1].PIN[10].PmnPFS_b.PMC =0;  // デジタル入出力(アナログ入力ではない）
  R_PFS->PORT[1].PIN[10].PmnPFS_b.PDR = 1; // 出力（出力端子として機能）

  R_PMISC->PWPR_b.PFSWE = 0; // PmnPFSレジスタへの書き込み禁止
  R_PMISC->PWPR_b.B0WI = 1;  // PFSWEビットへの書き込み禁止
}

