
#include "misratypes.h"
#include "nvic.h"
#include "simple_R7FA0E107.h"
#include "dtc.h"
#include "control.h"
#include "temp_cal.h"
#include "dataflash.h"
#include "adc12.h"
#include "port.h"
#include "uart.h"

// 受信用
volatile uint8_t rcv_data[64];
volatile uint8_t rcv_over;

volatile uint8_t rcv_crc_err;
volatile uint16_t rcv_status;

volatile uint8_t rxi0_cnt;  //　受信割り込み回数

uint16_t rcv_crc_code;

// 送信用
volatile uint8_t sd_data[64];

volatile uint8_t txi0_cnt;  //　送信割り込み回数

//
// 送信割り込み
// SAU0_UART_TXI0 : IRQ 18 (vector 34)
// 1)送信の転送終了割り込みで、先頭のデータ送信後に1回起動される、また、
// 2) DTCで、指定数の送信後、この割り込みが実行される。
//

void SAU0_TXI0_IRQHandler(void) {

	txi0_cnt++;  // 送信割り込み回数 インクリメント (debug用)

}

//
// 受信割り込み
// SAU0_UART_RXI0 :IRQ 27 (vector 43)
//
//  受信データは、DTCにより受信バッファへ格納される。
//  受信する全データ(8byte固定)が受信バッファへ格納された後、この割り込み処理が実行される。
//
void SAU0_RXI0_IRQHandler(void) {

	 rxi0_cnt++;  // 受信割り込み回数 インクリメント(debug用)

	 // DTCENST0 ST27は、DTC転送終了後=0になるため、再設定
	 R_ICU->DTCENSET_b[0].SET27 = 0x01; // イベント番号 27(RXI0)による DTC許可
	 while (R_ICU->DTCENST_b[0].ST27 == 0x00) {  // DTC許可待ち
	 }

	RXI0_DTC.DAR = &rcv_data[0];      // デスティネーションアドレス
	RXI0_DTC.CRA = DTC_UART_RCV_NUMBER;            // 転送回数

    rcv_over = 1; // 受信完了

}

//
// コマンド受信の対する、コマンド処理とレスポンス作成処理
//

void comm_cmd(void)
{
      uint8_t fl_err;

     rcv_crc_code = buf_crc_cal(&rcv_data[0], DTC_UART_RCV_NUMBER);  // 全受信データのCRC計算

     if ( rcv_crc_code != 0 ) {
           rcv_crc_err = 1;		// CRCエラー
           return;
      }
      else{
      	    rcv_crc_err = 0;
      }


     if ( rcv_data[0] == 0x20 ) {   // 読み出しコマンド
	    resp_monitor_read();       // レスポンス作成
      }
     else if ( rcv_data[0] == 0x03 ) {	// パラメータ書き込みコマンド
    	 resp_para_write();			// パラメータ変更とレスポンス作成
      }


     set_dtc_txi0(); // 送信用 DTC 設定

     R_SAU0->SDR_b[0].DAT = sd_data[0]; // 最初のデータの送信

}

//
// 　パラメータ書き込とレスポンス作成
//
// 受信データ:
// rcv_data[0]  0x03 :パラメータ書き込みコマンド
//         [1]  dummy data 0x00
//         [2]  SV 下位バイト    10倍した値、800ならば80.0[℃]
//         [3]  　: 上位バイト
//         [4]  Kp 下位バイト 　10倍した値 10ならば Kp=1.0
//         [5]  :  上位バイト
//         [6]  Ti 下位バイト  10倍した値 1200ならば Ti=120[sec]
//         [7]  :  上位バイト
//         [8]  Td 下位バイト  10倍した値 100ならば Td=10[sec]
//         [9]  :  上位バイト
//  	   [10]  CRC 上位バイト
//         [11]  CRC 下位バイト

//
// 送信データ:
//     sd_data[0] :  0x83 (書き込みコマンドのレスポンス)
//     sd_data[1] : err_fg( 0:データフラッシュへ書き込み成功 1:書き込み失敗)
//         [2]  SV 下位バイト    10倍した値、800ならば80.0[℃]
//         [3]  　: 上位バイト
//         [4]  Kp 下位バイト 　10倍した値 10ならば Kp=1.0
//         [5]  :  上位バイト
//         [6]  Ti 下位バイト  10倍した値 1200ならば Ti=120[sec]
//         [7]  :  上位バイト
//         [8]  Td 下位バイト  10倍した値 100ならば Td=10[sec]
//         [9]  :  上位バイト
//		   [10]  dummy data 0x00
//         [11]  dummy data 0x00
//                 :
//         [33]  dummy data 0x00
//         [34]  CRC 上位バイト
//         [35]  CRC 下位バイト
//
void resp_para_write(void)
{
	uint16_t sv_comm;
	uint16_t Kp_comm;
	uint16_t Ti_comm;
	uint16_t Td_comm;

	uint16_t sv_df;
	uint16_t Kp_df;
	uint16_t Ti_df;
	uint16_t Td_df;

	uint16_t i;
	uint16_t crc;
	uint32_t err_fg;

		sv_comm = rcv_data[2];
		sv_comm = sv_comm | (rcv_data[3] << 8 );

		Kp_comm = rcv_data[4];
		Kp_comm = Kp_comm | (rcv_data[5] << 8 );

		Ti_comm = rcv_data[6];
		Ti_comm = Ti_comm | (rcv_data[7] << 8 );

		Td_comm = rcv_data[8];
		Td_comm = Td_comm | (rcv_data[9] << 8 );

		pid_sv_temp = sv_comm / 10.0;	// SV値
		pid_kp = Kp_comm / 10.0;    // Kp
		pid_i = Ti_comm / 10.0;     // I
		pid_d = Td_comm / 10.0;		// D


		data_copy(&flash_wr_data_buf[0], &sv_comm, 2);		// SV（10倍した値)を書き込み用バッファへコピー
		data_copy(&flash_wr_data_buf[2], &Kp_comm, 2);
		data_copy(&flash_wr_data_buf[4], &Ti_comm, 2);
		data_copy(&flash_wr_data_buf[6], &Td_comm, 2);

		err_fg =  pid_para_write_df();		// データフラッシュへ書込み

		data_copy(&sv_df, (const void *)(uintptr_t)DATA_FLASH_READ_BASE_ADRS, 2);  // 書き込みデータの読み出し
		data_copy(&Kp_df, (const void *)(uintptr_t)(DATA_FLASH_READ_BASE_ADRS + 2), 2);
		data_copy(&Ti_df, (const void *)(uintptr_t)(DATA_FLASH_READ_BASE_ADRS + 4), 2);
		data_copy(&Td_df, (const void *)(uintptr_t)(DATA_FLASH_READ_BASE_ADRS + 6), 2);

		sd_data[0] = 0x83;
		sd_data[1] = err_fg;

		sd_data[2] = sv_df;
		sd_data[3] = sv_df >> 8;

		sd_data[4] = Kp_df;
		sd_data[5] = Kp_df >> 8;

		sd_data[6] = Ti_df;
		sd_data[7] = Ti_df  >> 8;

		sd_data[8] = Td_df;
		sd_data[9] = Td_df  >> 8;

		for(i = 10; i < (DTC_UART_SND_NUMBER - 2); i++ ){
			sd_data[i] = 0x00;
		}

		crc = buf_crc_cal( &sd_data[0], DTC_UART_SND_NUMBER - 2);  // 送信データ(2 byte)のCRC計算

		sd_data[DTC_UART_SND_NUMBER - 2] = crc >> 8;	// CRC上位バイト
		sd_data[DTC_UART_SND_NUMBER - 1] = crc;			// CRC下位バイト

}


//
// モニタデータ読み出しコマンドのレスポンス作成
// 受信データ:
//  rcv_data[ ]:
//           0:　0x20 (読み出しコマンド)
//           1: dummy 0
//           2: dummy 0
//           3: dummy 0
//           4: dummy 0
//           5: dummy 0
//			 6: dummy 0
//           7: dummy 0
//			 8: dummy 0
//           9: dummy 0
//          10: CRC 上位バイト
//          11: CRC 下位バイト
//
//送信データ :
// sd_data[ ]:
//         0:コマンドに対するレスポンス(0xa0)
//         1: dummy 0
//         2:mode_run_stop (run=1,stop=0)
//         3:mode_auto_manual (auto=1,manual=0)
//         4:PV (下位バイト側) (10倍した値 800なら、80.0[℃] )
//         5: :	(上位バイト側)
//         6:SV (下位バイト側) (10倍した値 800なら、80.0[℃] )
//         7: : (上位バイト側)
//         8:MV (下位バイト側）　(10倍した値 100なら、10.0[%] )
//		   9: : (上位バイト側)
//        10:Kp 比例ゲイン(下位バイト側)(10倍した値 10なら、1.0 )
//		  11: :         (上位バイト側)
//        12:Ti 積分時間(下位バイト側) (10倍した値 100なら、10.0[sec])
// 		  13: :         (上位バイト側)
//		  14:Td 微分時間(下位バイト側) (10倍した値 100なら、10.0[sec])
//		  15: :         (上位バイト側)
//        16:Manual_MV (下位バイト側）　(10倍した値 100なら、10.0[%] )
//		  17: :        (上位バイト側)
//        18:SLG-1 Ch0温度  (下位バイト側) (10倍した値 800なら、80.0[℃] )
//        19: 	 :          (上位バイト側)
//        20:SLG-1 Ch1温度  (下位バイト側) (10倍した値 800なら、80.0[℃] )
//        21: 	 :          (上位バイト側)
//        22:SLG-1 Ch2温度  (下位バイト側) (未使用)
//        23: 	 :          (上位バイト側)
//        24:SLG-1 Ch3温度  (下位バイト側) (10倍した値 250なら、25.0[℃] )
//        25: 	 :          (上位バイト側)
//        26:SLG-2 Ch0温度  (下位バイト側) (10倍した値 800なら、80.0[℃] )
//        27: 	 :          (上位バイト側)
//        28:SLG-2 Ch1温度  (下位バイト側) (10倍した値 800なら、80.0[℃] )
//        29: 	 :          (上位バイト側)
//        30:SLG-2 Ch2温度  (下位バイト側) (未使用)
//        31: 	 :          (上位バイト側)
//        32:SLG-2 Ch3温度  (下位バイト側) (10倍した値 250なら、25.0[℃] )
//        33: 	 :          (上位バイト側)
//        34: 	CRC 上位バイト
//        35: 	CRC 下位バイト
//
//
void  resp_monitor_read(void)
{
	uint8_t i;
	uint8_t pt;

	uint16_t pv;
	uint16_t sv;
	uint16_t mv;

	uint16_t kp;
	uint16_t ti;
	uint16_t td;
	uint16_t m_mv;

	uint16_t slg_ch0[2];
	uint16_t slg_ch1[2];
	uint16_t slg_ch2[2];
	uint16_t slg_ch3[2];

	uint16_t crc;

	sd_data[0] = 0xa0;	 	// コマンドに対するレスポンス
	sd_data[1] = 0x00;	    //
	sd_data[2] = mode_run_stop;		//
	sd_data[3] = mode_auto_manual;  //

	pv = pid_pv_temp * 10.0;	// float32からuintへ変換
	sv = pid_sv_temp * 10.0;
	mv = pid_mv_percent * 10.0;

    m_mv = manual_mv * 1000.0;

	kp = pid_kp * 10.0;
	ti = pid_i * 10.0;
	td = pid_d * 10.0;

	sd_data[4] = pv;
	sd_data[5] = pv >> 8;

	sd_data[6] = sv;
	sd_data[7] = sv >> 8;

	sd_data[8] = mv;
	sd_data[9] = mv >> 8;

	sd_data[10] = kp;
	sd_data[11] = kp >> 8;

	sd_data[12] = ti;
	sd_data[13] = ti >> 8;

	sd_data[14] = td;
	sd_data[15] = td >> 8;

	sd_data[16] = m_mv;
	sd_data[17] = m_mv >> 8;

	for ( i = 0;  i < 2; i++ ) {
	  slg_ch0[i] = slg_ch0_temp[i] * 10.0;
	  slg_ch1[i] = slg_ch1_temp[i] * 10.0;
	  slg_ch2[i] = 0;
	  slg_ch3[i] = slg_ch3_temp[i] * 10.0;
	}


	for ( i = 0;  i < 2; i++ ) {
	   pt = i * 8 + 18;

	   sd_data[pt]     = slg_ch0[i];	     // ch0 温度 (下位バイト側)
	   sd_data[pt + 1] = slg_ch0[i] >> 8;   //  :   　　(上位バイト側)

	   sd_data[pt + 2] = slg_ch1[i];        // ch1 温度 (下位バイト側)
	   sd_data[pt + 3] = slg_ch1[i] >> 8;   //   : (上位バイト側)

	   sd_data[pt + 4] = slg_ch2[i];        // ch2 未使用
	   sd_data[pt + 5] = slg_ch2[i]>> 8;    //     未使用

	   sd_data[pt + 6] = slg_ch3[i];        // ch3 温度 (下位バイト側)
	   sd_data[pt + 7] = slg_ch3[i]>> 8;    //   :   　  (上位バイト側)
	}

	crc = buf_crc_cal( &sd_data[0], DTC_UART_SND_NUMBER - 2);  // 送信データ(2 byte)のCRC計算

	sd_data[DTC_UART_SND_NUMBER - 2] = crc >> 8;	// CRC上位バイト
	sd_data[DTC_UART_SND_NUMBER - 1] = crc;			// CRC下位バイト

}


// CRCの計算
// buf[size]のCRCコードを作成
//
// 入力:
//    *buf: buf[size]先頭アドレス
//    size:データ数
//
//  CRC-16 CCITT:
//  多項式: X^16 + X^12 + X^5 + 1
//  初期値: 0xffff
//  MSBファースト
//  非反転出力
//
// 参考:「CC-RX コンパイラ　ユーザズマニュアル」( R20UT3248JJ0113 Rev.1.13 )
//        p251 のコードが元
//

uint16_t buf_crc_cal( volatile uint8_t *buf, uint16_t size)
{
    uint16_t crc;

    uint16_t i;

    crc = 0xffff;

    for (i = 0; i < size; i++)
    {
        crc = (uint16_t)((crc >> 8) | ((uint16_t)((uint32_t)crc << 8)));

        crc = (uint16_t)(crc ^ buf[i]);
        crc = (uint16_t)(crc ^ (uint16_t)((crc & 0xff) >> 4));
        crc = (uint16_t)(crc ^ (uint16_t)((crc << 8) << 4));
        crc = (uint16_t)(crc ^ (((crc & 0xff) << 4) << 1));
    }

    return crc;
}



//
// UART0  初期化処理
//   31.25[Kbps] (8 bitデータ,1-Stop,パリティ無し)
// 　SAU ユニット0:
//  チャンネル0 : TXD0 , P101
//  チャンネル1 : RXD0 , P100
//
// 例: ボーレート 31.25[Kbps],  fMCK(UART動作クロック) = 32/8 = 4[MHz] , (
// PCLKB=32[MHz] ) ボーレート
//    = 4[MHz] / ( 2 * ( 63 + 1 ) )
//    = 4000000 / 128
//    = 31250 [bps]
//   SDR00.STCLK[6.0] = 63 = 0x3f = 0011 1111
//
//
void sau0_uart_ch0_ini(void) {

  R_MSTP->MSTPCRB_b.MSTPB6 = 0; // SAU0 のモジュールストップを解除

  R_SAU0->ST = 0x0003U; // SAU ユニット0 チャンネル0=TXD0, チャンネル1=RXD0 停止

  R_SAU0->SPS_b.PRS0 = 0x03; // 動作クロック設定 CK00 = 32/8 = 4[MHz]

  R_SAU0->SMR[0] =   0x0022;
              // TXD0(チャンネル0)の設定
              // CKS = 0 : チャンネル0の動作クロック(fMCK)=CK00
              // CCS = 0 :
              // 転送クロックは、fMCKの分周クロック。分周はSDR00.STCLKで指定
              // MD1:UARTモード
              // MD0: 割り込み要因 = 転送終了割り込み


  R_SAU0->SCR[0] = 0x8097; // TXD0 通信フォーマットの設定
                           //   8bit,1-Stop,パリティ無し
                           //   TRXE=1,0 :送信のみ行う
  	  	  	  	  	  	   //  PTC=0,0 :パリティなし
  	  	  	  	  	  	   //  DIR=1 :LSBファースト
  	  	  	  	  	  	   //  SLC=0,1 : 1 Stop ビット
  	  	  	  	  	  	   //  DLS=1,1 : 8 bitデータ
  R_SAU0->SDR_b[0].STCLK = 0x3f; // TXD0 通信速度の設定  31.25[Kbps]

  R_SAU0->SMR[1] =	0x0122; // RXD0(チャンネル1)の設定
              	  	  	  	// CKS = 0 : チャンネル0の動作クロック(fMCK)=CK00
              	  	  	  	// CCS = 0 :転送クロックは、fMCKの分周クロック。分周はSDR01.STCLKで指定
              	  	  	  	// STS= 1 :スタートトリガ要因 RXDq 端子の有効エッジ（UART 受信時に選択）
  	  	  	  	  	  	    // MD1:UARTモード
  	  	  	  	  	  	  	// MD0: 割り込み要因 = 転送終了割り込み

  R_SAU0->SCR[1] = 0x4097; // RXD0 通信フォーマットの設定
                           //  8bit,1-Stop,パリティ無し
                           //  TRXE=0,1 :受信のみ行う
                           //  EOC=0 :エラー割り込み信号SAU0_UART_ERRI1の発生禁止（SAU0_UART_RXI1 が発生）
                           //  PTC=0,0 :パリティなし
                           //  DIR=1 :LSBファースト
                           //  SLC=1 : 1 Stop ビット
                           //  DLS=1,1 : 8 bitデータ

  R_SAU0->SDR_b[1].STCLK = 0x3f; // RXD0 通信速度の設定  31.25[Kbps]

  p100_rxd0_p101_txd0(); // P100:RXD0, P101:TXD0 端子設定

  // TXD0 のアイドルレベルを High にしてシリアル出力を有効化
  R_SAU0->SOE_b.SOE = 0;  // シリアル通信動作による出力禁止
  R_SAU0->SOL_b.SOL0 = 0; // チャンネル0(TXD0) レベル反転無し
  R_SAU0->SO_b.SO = 1;    // シリアルデータ出力値= 1
  R_SAU0->SOE_b.SOE = 1;  // シリアル通信動作による出力許可

  // 受信側のエラーフラグをクリア
  R_SAU0->SIR[1] = 0x0007U;

  R_SAU0->SS_b.SS = 0x03; // TXD0(Ch0),RXD0(ch1)動作開始
}

//
//  P100 = RXD0, P101 = TXD0 に設定
//
void p100_rxd0_p101_txd0(void) {
  R_PMISC->PWPR_b.B0WI = 0;  // PFSWEビットへの書き込み許可
  R_PMISC->PWPR_b.PFSWE = 1; // PmnPFSレジスタへの書き込み許可

  // R_PFS->PORT[1].PIN[0].PmnPFS_b.PCR = 1;//入力プルアップ有効

  R_PFS->PORT[1].PIN[0].PmnPFS_b.PSEL = 3; // P100:RXD0設定
  R_PFS->PORT[1].PIN[0].PmnPFS_b.ISEL = 0; // IRQn 入力端子として使用しない
  R_PFS->PORT[1].PIN[0].PmnPFS_b.PMC =
      0; // デジタル入出力(アナログ入力ではない）
  R_PFS->PORT[1].PIN[0].PmnPFS_b.PDR = 0; // 入力（入力端子として機能）

  R_PFS->PORT[1].PIN[1].PmnPFS_b.PSEL = 3; // P101:TXD0設定
  R_PFS->PORT[1].PIN[1].PmnPFS_b.ISEL = 0; // IRQn 入力端子として使用しない
  R_PFS->PORT[1].PIN[1].PmnPFS_b.PMC =
      0; // デジタル入出力(アナログ入力ではない）
  R_PFS->PORT[1].PIN[1].PmnPFS_b.PDR = 1; // 出力（出力端子として機能）

  R_PMISC->PWPR_b.PFSWE = 0; // PmnPFSレジスタへの書き込み禁止
  R_PMISC->PWPR_b.B0WI = 1;  // PFSWEビットへの書き込み禁止
}
