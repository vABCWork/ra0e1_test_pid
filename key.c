#include "misratypes.h"
#include "simple_R7FA0E107.h"
#include "nvic.h"
#include "port.h"
#include "control.h"
#include "key.h"

//
// スイッチ入力関係の構造体
//
struct SW_info
{
	uint8_t status;		// 今回の タッチ有り(Low=0),非タッチ(High=1)状態 (10msec毎)

	uint8_t pre_status;	// 前回(10msec前)の タッチ有り(Low=0),非タッチ(High=1)状態

	uint8_t low_cnt;	// 押し下げ状態の回数

	uint8_t one_push;	// 0:キー入力処理要求なし 1:キー入力処理要求(1度押し)　（キー入力処理後に0クリア）

	uint8_t edge_flg;	// 1: 立下り検出済み

};


volatile struct  SW_info  Key_sw[2];	// スイッチ個数分の情報格納領域


//
//   RUN/STOP のモード切り換え、Auto/Manualのモード切り換え
//   メイン処理で 200[msec]毎に実行
//
void mode_change(void)
{
	if ( Key_sw[0].one_push == 1 ){			// RUN/STOP SW ON
		if ( pre_mode_run_stop == 1 ){		// 前回 RUN ならば、
			mode_run_stop = 0;				// 今回はSTOPにする。
			RUN_STOP_LED = 0;				// LED　消灯
		}
		else{								// 前回 STOPならば、
			mode_run_stop = 1;				// 今回はRUNにする。
			RUN_STOP_LED = 1;				// LED 点灯
		}
		Key_sw[0].one_push = 0;				// 処理要求フラグのクリア
	}
	else if ( Key_sw[1].one_push == 1 ){	// Auto/Manual SW ON
		if ( pre_mode_auto_manual == 1 ){	// 前回 Auto ならば、
			mode_auto_manual = 0;			// 今回はManualにする。
			Auto_Manual_LED = 0;			// LED消灯
		}
		else{								// 前回 Manualならば、
			mode_auto_manual = 1;			// 今回はAutoにする。
			Auto_Manual_LED = 1;			// LED点灯
		}
		Key_sw[1].one_push = 0;				// 処理要求フラグのクリア
	}

	pre_mode_run_stop = mode_run_stop;			// 今回の状態をコピー
	pre_mode_auto_manual = mode_auto_manual;

}

//
//   RUN/STOP切り換えSW(SW1), Auto/Manual切り換えSW(SW2) のキー入力の確定処理
//    10[msec] タイマ割り込み内で実行)
//    立下り検出後、4回連続してタッチ有り判定ならば、SWオン確定フラグをセットする。
//
//  入力: id = 0 RUN/STOP
//           = 1 Auto/Manual
//

void sw1_sw2_input_check( uint8_t id )
{
	if ( id == 0 ){
		Key_sw[id].status = RUN_STOP_SW_STATUS;		// Portの状態を格納
	}
	else {
		Key_sw[id].status = Auto_Manual_SW_STATUS;
	}

	 if ( Key_sw[id].status == 0 ) {     // 今回 押下状態

	     if ( Key_sw[id].pre_status == 1 ) {  // 前回 非押下状態 (立下がりの発生)
	     	   Key_sw[id].edge_flg = 1;	  // 立下り検出フラグのセット
	           Key_sw[id].low_cnt =  1;       // Lowカウント = 1 セット
	     }
	     else{				// 前回 押下状態
	      	  if ( Key_sw[id].edge_flg == 1 ) {   // 立下り検出フラグがセットされている場合
		     if ( Key_sw[id].low_cnt > 3 ) {   // 4回以上　押下状態の場合
			    Key_sw[id].one_push = 1;      // キー入力処理要求(1度押し)
			    Key_sw[id].edge_flg = 0;	  // 立下り検出フラグのクリア
		      }
		      else {
		    	Key_sw[id].low_cnt++;         // Lowカウントのインクリメント
		      }
		  }
	     }
	  }      // 今回タッチ状態

	  else {	// 今回 非タッチ状態

	  	Key_sw[id].low_cnt = 0;		//  Lowカウントのクリア
	  }

	  Key_sw[id].pre_status = Key_sw[id].status;   // 現在の状態を、一つ前の状態へコピー
}



