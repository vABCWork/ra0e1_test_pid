#include "misratypes.h"
#include "simple_R7FA0E107.h"
#include "dataflash.h"
#include "adc12.h"
#include "control.h"


uint8_t mode_run_stop;     // 1: Run 出力有り, 0: Stop(出力 = 0)
uint8_t pre_mode_run_stop; // 1つ前のモード
uint8_t mode_auto_manual;  // 1: Auto(出力=PID演算), 1:Manual(出力=通信による書き込み)
uint8_t pre_mode_auto_manual;

uint8_t flg_cnt_min; // 1: 1分計測中,  0:計測中でない状態

uint16_t pwm_duty_cnt;   // PWM出力のON時間をカウントする変数 (0～25000)

float32_t pid_pv_temp; // 現在の温度  [℃]
float32_t pre_pid_pv_temp;
float32_t pid_sv_temp; // 目標温度　[℃]

float32_t pid_pv; // 現在値 (0～1) pid_pv_temp/TEMP_RANGE
float32_t pid_sv; // 目標値 (0～1) pid_sv_temp/TEMP_RANGE

float32_t pid_kp; // 比例ゲイン Kp

float32_t pid_i; // 積分時間[sec]
float32_t pid_d; // 微分時間[sec]

float32_t pid_ts; // サンプルタイム(Ts)= 演算周期

float32_t pid_en;  // 偏差 pv-sp (今回)　
float32_t pid_en1; // 偏差 (前回)(1制御周期前)( 200[msec[前)
float32_t pid_dn;	// 不完全微分の出力
float32_t pid_dn1;  // 不完全微分の出力(前回)(1制御周期前)( 200[msec[前)

float32_t pid_mv;       // PID演算後の出力(今回) (0～1.0)
float32_t pid_mv1;      // PID演算後の出力(前回)
float32_t pid_delta_mv; // 出力の変化分
float32_t manual_mv;	// ボリュームの値 (0～1.0)

float32_t pid_mv_percent; // PID演算後の出力[%] (0～100[%])

//  PIDパラメータ初期設定
//
//pid_sv_temp = 60.0;  目標 温度[℃]
//pid_kp = 5.0;   比例ゲイン: 立上りを少し速める
//pid_i = 60.0;  積分時間: 過熱につながる積分の蓄積を抑える
//pid_d = 16.0;   微分時間: 温度上昇を早めに抑える
//

void pid_para_ini(void) {

	uint16_t sv_df;
	uint16_t Kp_df;
	uint16_t Ti_df;
	uint16_t Td_df;

	data_copy(&sv_df, (const void *)(uintptr_t)DATA_FLASH_READ_BASE_ADRS, 2);  // 書き込みデータの読み出し
	data_copy(&Kp_df, (const void *)(uintptr_t)(DATA_FLASH_READ_BASE_ADRS + 2), 2);
	data_copy(&Ti_df, (const void *)(uintptr_t)(DATA_FLASH_READ_BASE_ADRS + 4), 2);
	data_copy(&Td_df, (const void *)(uintptr_t)(DATA_FLASH_READ_BASE_ADRS + 6), 2);

	pid_sv_temp = sv_df / 10.0;	// SV値
	pid_kp = Kp_df / 10.0;    // Kp 比例ゲイン
	pid_i = Ti_df / 10.0;     // I 積分時間[sec]
	pid_d = Td_df / 10.0;		// D 微分時間[sec]

  pid_ts = 0.2; // 200[msec] = 0.2[sec]

  pid_en1 = 0.0;
  pid_dn1 = 0.0;
  pid_mv1 = 0.0;

}

//  制御処理　( 演算周期 200[msec] )
//
// ・MV値と PWM出力
//   PWM周期は、200[msec] タイマch4 TDR04 = 25000 - 1
//   Duty（ON期間)は タイマch5 TDR05で設定
//
//  pid_mv : PWM出力: TDR05
//    0.0  :  0[%]  :  0
//    0.5  :  50[%] : 12500
//    1.0  : 100[%] : 25000
//

void temp_control(void) {

  pid_control();                          // 制御演算

  pwm_duty_cnt = 25000 * pid_mv;

  R_TAU->TDR0[5].TDR0n = pwm_duty_cnt; 		// PWM Duty設定


}

//
//    制御演算　 ( 演算周期 200[msec] )
//    速度型 PID (PI制御）
///   MVn = ΔMVn + MVn-1
// 　今回の出力　= 出力変化分 + 1演算周期前の出力
//
// 出力変化分(ΔMVn) = P動作出力変化分 +　I動作出力変化分 + D動作出力変化分
//  ΔMVn =  Kp*( En - En1 ) + Kp * ( Ts/Ti ) * En + Kp*( Dn - Dn1)
//
//  D動作は不完全微分(Lagged Derivative):
//  Dn = (0.125 /((Ts/Td) + 0.125))*Dn1 + ( 1/((Ts/Td) + 0.125))*(En - En1)
//
// Kp:比例ゲイン,  Ti:積分時間[sec],  Td:微分時間[sec]  Ts:演算周期[sec]
// En:今回の偏差, En1:1演算周期前の偏差,  Dn: 不完全微分による出力(Kp含まない)
//
//補足) D動作が完全微分(Ideal Derivative)の場合:
//   ΔMVn =  Kp*( En - En1 ) + Kp * ( Ts/Ti ) * En + Kp * (Td/Ts)(En - 2En1 + En2) (微分は完全(ideal)微分使用)
//  D動作出力: Kp * (Td/Ts)(En - En1)、　1演算周期前のD動作出力: Kp * (Td/Ts)(En1 - En2)
//
//

void pid_control(void) {

  pid_sv = pid_sv_temp / TEMP_RANGE; // 0.0～1.0の範囲(0～100%)にスケーリング
  pid_pv = pid_pv_temp / TEMP_RANGE;

  manual_mv = ad_cnt/4095.0;		// ボリュームの値

  pid_en = pid_sv - pid_pv; // 偏差 En = SV - PV

  if (mode_run_stop == 1) { // Runモードの場合
	  if ( mode_auto_manual == 1 ) {  // Autoモードの場合
		  if (pid_d > 0.0) { // D動作有りの場合
			  pid_dn = (0.125 / ((pid_ts / pid_d) + 0.125))*pid_dn1 + (1.0 / ((pid_ts / pid_d) + 0.125))*(pid_en - pid_en1);
		  }
		  else{  // D動作なし
			  pid_dn = 0.0;
		  }
		  if (pid_i >  0.0) { // I動作あり、PID動作
			  pid_delta_mv = pid_kp * (pid_en - pid_en1)+ pid_kp * (pid_ts/pid_i) * pid_en + pid_kp * (pid_dn - pid_dn1);
		  } else { // I動作なし、PD動作
			  pid_delta_mv = pid_kp * (pid_en - pid_en1) + pid_kp * pid_dn;
		  }
		  pid_mv = pid_mv1 + pid_delta_mv;

		  if (pid_mv > 1.0) { // 1.0(=100[%])を超える場合
			  pid_mv = 1.0;     // 100[%]
		  } else if (pid_mv < 0.0) {
			  pid_mv = 0.0;
		  }
	  }
	  else{		// Manualモードの場合
		  pid_mv = manual_mv;
		  pid_mv1 = pid_mv;				// ManualからAutoへの変更時の初期値用
	  }

  } else { // Stopモードの場合
    pid_mv = 0;
  }

  pid_mv_percent = pid_mv * 100.0; // PID演算後の出力[%] (0～100[%])

  pid_en1 = pid_en; // 次回に、現在の値を1つ前の値として使用
  pid_dn1 = pid_dn;
  pid_mv1 = pid_mv;
}
