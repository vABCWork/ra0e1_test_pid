#include "misratypes.h"
#include "simple_R7FA0E107.h"
#include "dataflash.h"
#include "delay.h"

uint8_t flash_wr_data_buf[256]; // データフラッシュ書込み時に使用
uint8_t flash_rd_data_buf[256]; // データフラッシュ読出し時に使用

uint16_t word_data_0;
uint16_t word_data_1;
uint16_t word_data_2;
uint16_t word_data_3;

//data_flash_test_status
// = 0：読戻し一致
// = 0x101：消去エラー
// = 0x201：書込みエラー
// = 0x301～：読戻し不一致

volatile uint32_t data_flash_test_status;


//
//  制御パラメータのデータフラッシュへの書込み
// データフラッシュ block0(0x4010 0000～) へ、8byte書込み
//  0x4010 0000: SV(Low byte)
//         0001: SV(High byte)
//         0002: Kp(Low byte)
//         0003: Kp(High byte)
//         0004: Ti(Low byte)
//         0005: Ti(High byte)
//         0006: Td(Low byte)
//         0007: Td(High byte()
// 　(10倍した値として、保存される。）
//
// 出力: err_fg = 0: 成功
//              = 1: 失敗 （イレーズまたは書き込みの失敗)
//
//

uint32_t pid_para_write_df(void)
{
	  uint32_t err_fg;

	  err_fg = 0;

	  data_flash_enter_pe_mode(); // データフラッシュをリードモードからP/Eモードにする

	  err_fg = data_flash_erase_block(0); // イレーズ(Block 0)

	  if (err_fg > 0) {            // エラー発生の場合
	  	 data_flash_exit_pe_mode(); //  データフラッシュをP/Eモードからリードモードにする
	  	 return err_fg;
	  }
	  	  	  	  	  	  	  	  	  //flash_wr_data_buf[0]～[7] に sv,Kp,Ti,Td が格納されている。
	  err_fg = data_flash_write(0, &flash_wr_data_buf[0], 8); // 書込み

	  data_flash_exit_pe_mode(); //  データフラッシュをP/E モードからリードモードにする

	  return err_fg;

}




//
//  データフラッシュへの書込みと読出しテスト
//
//  データフラッシュ領域: 0x0010 0000から0x0010 1FFFまで 8Kbyte
//                          1ブロック(256byte)の4ブロックで構成。
//
// ブロック :   読出しアドレス,     　　 :　書込み(プログラム)、イレーズ用アドレス
//     0 : 0x4010 0000 - 0x4010 00FF  :  0xFE00 0000 - 0xFE00 00FF
//     1 : 0x4010 0100 - 0x4010 01FF  :  0xFE00 0100 - 0xFE00 01FF
//     2 : 0x4010 0200 - 0x4010 02FF  :  0xFE00 0200 - 0xFE00 02FF
//     3 : 0x4010 0300 - 0x4010 03FF  :  0xFE00 0300 - 0xFE00 03FF
//
// 　注意:
//  書込み用アドレスと読出しアドレスが異なります。
//  データを書き込む前にイレーズが必要です。
//  イレーズは1ブロック(256byte)単位です。
//
void data_flash_wr_rd_test(void) {
  uint32_t blk_index;
  uint32_t blk_start;

  uint32_t wr_num;
  uint32_t err_fg;
  uint32_t i;

  data_flash_test_status = 0;
  set_flash_write_buf(); // 書き込みデータのセット
  wr_num = 8;            // 書き込みバイト数

  // set_flash_write_buf_256byte(); // 書き込みデータのセット(256byte)
  // wr_num = 256;			// 書き込みバイト数

  data_flash_enter_pe_mode(); // データフラッシュをリードモードからP/Eモードにする
  blk_index = 0; // 書き込み対象ブロック

  err_fg = data_flash_erase_block(blk_index); // イレーズ

  if (err_fg > 0) {            // エラー発生の場合
    data_flash_test_status = 0x100 | err_fg;
    data_flash_exit_pe_mode(); //  データフラッシュをP/E
                               //  モードからリードモードにする
    return;
  }

  err_fg = data_flash_write(blk_index, &flash_wr_data_buf[0], wr_num); // 書込み
  if (err_fg > 0) {            // エラー発生の場合
    data_flash_test_status = 0x200 | err_fg;
    data_flash_exit_pe_mode(); //  データフラッシュをP/E
                               //  モードからリードモードにする
    return;
  }

  data_flash_exit_pe_mode(); //  データフラッシュをP/E モードからリードモードにする

  blk_start = 0x100 * (blk_index) + DATA_FLASH_READ_BASE_ADRS; // ブロック開始アドレス（読出し用)

  data_copy(&flash_rd_data_buf[0], (const void *)(uintptr_t)blk_start,wr_num); // 読み出しデータをRAMへコピー

  for (i = 0; i < wr_num; i++) {
    if (flash_rd_data_buf[i] != flash_wr_data_buf[i]) {
      data_flash_test_status = 0x300 | (i + 1);
      return;
    }
  }
}

//
// フラッシュ書き込み用バッファへデータセット
//
void set_flash_write_buf(void) {
  word_data_0 = 100;
  word_data_1 = 200;
  word_data_2 = 300;
  word_data_3 = 400;

  data_copy(&flash_wr_data_buf[0], &word_data_0, sizeof(word_data_0));
  data_copy(&flash_wr_data_buf[2], &word_data_1, sizeof(word_data_1));
  data_copy(&flash_wr_data_buf[4], &word_data_2, sizeof(word_data_2));
  data_copy(&flash_wr_data_buf[6], &word_data_3, sizeof(word_data_3));
}


//
// データコピー用 memcpyと同じ機能  AI作成
//

void data_copy(void *destination, const void *source, uint32_t size)
{
  uint8_t *dst = (uint8_t *)destination;

  const volatile uint8_t *src = (const volatile uint8_t *)source;

  uint32_t i;

  for (i = 0; i < size; i++) {
    dst[i] = src[i];
  }

}



//
//  データフラッシュへのアクセス許可
// (データフラッシュアクセス無効モードからリードモードへ)
//
void data_flash_enable(void) {

  R_FACI_LP->DFLCTL = 0x01; // データフラッシュへのアクセス許可

  delay_us(1); //  データフラッシュSTOP解除時間(tDSTOP) 1[usec] 待ち　(最低 0.25[usec])
}

//
// データフラッシュをリードモードからP/E モードにする
// Flash-IF クロック通知を行う
//
void data_flash_enter_pe_mode(void) {

  R_FACI_LP->FENTRYR_MF4 = 0xAA80; // データフラッシュP/Eモードに設定
  delay_us(1); //  データフラッシュSTOP解除時間(tDSTOP) 1[usec] 待ち (最低 0.25[usec])

  R_FACI_LP->FPR = 0xa5; // プロテクト解除
  R_FACI_LP->FPMCR = 0x10; // リードモードからデータフラッシュP/E モードに遷移させる
  R_FACI_LP->FPMCR = 0xef;
  R_FACI_LP->FPMCR = 0x10;
  delay_us(2); // 　フラッシュメモリ モード遷移待機時間1 (tDIS) 2[usec] 待ち (最低 2[usec])

  R_FACI_LP->FISR_b.PCKA = 0x1f;	// Flash-IF クロック周波数 = 32[MHz]
}

//
// データフラッシュをP/E モードからリードモードにする
//
void data_flash_exit_pe_mode(void) {
  R_FACI_LP->FPR = 0xa5; // プロテクト解除
  R_FACI_LP->FPMCR =
      0x08; // データフラッシュP/E モードからリードモードに遷移させる
  R_FACI_LP->FPMCR = 0xf7;
  R_FACI_LP->FPMCR = 0x08;

  delay_us(15); // 　フラッシュメモリ モード遷移待機時間2 (tMS) 15[usec] 待ち
                // (最低 15[usec])

  R_FACI_LP->FENTRYR_MF4 = 0xAA00; // リードモードに設定

  while (0x0000 != R_FACI_LP->FENTRYR_MF4) // 設定の確認
  {
  }
}


//
// データフラッシュ ブロック単位のイレーズ
// 入力: block_index:  ブロックインデックス (0～3)
//
// 出力: err_fg = 0 :イレーズ成功
//              = 1 :イレーズ失敗
//
uint32_t data_flash_erase_block(uint32_t block_index) {
  uint32_t block_start;
  uint32_t block_end;
  uint32_t err_fg;

  block_start = 0x100 * (block_index) + DATA_FLASH_WRITE_BASE_ADRS;	//ブロック開始アドレス (書込み用)
  block_end = block_start + 0xff;           // ブロック終了アドレス

  err_fg = data_flash_erase(block_start, block_end);	// データフラッシュ のイレーズ

  return err_fg;
}

//
// データフラッシュ のイレーズ
// 入力: start_adrs:　先頭アドレス
//         end_adrs: 終了アドレス
//
// 出力: err_fg = 0 :イレーズ成功
//              = 1 :イレーズ失敗
//

uint32_t data_flash_erase(uint32_t start_adrs, uint32_t end_adrs)
{

  R_FACI_LP->FSARH = start_adrs >> 16; // フラッシュ処理開始アドレスの設定
  R_FACI_LP->FSARL = start_adrs & 0xFFFF;

  R_FACI_LP->FEARH = end_adrs >> 16; // フラッシュ処理終了アドレスの設定
  R_FACI_LP->FEARL = end_adrs & 0xFFFF;

  R_FACI_LP->FCR = 0x84; // ブロックのイレーズ開始

  while (R_FACI_LP->FSTATR1_b.FRDY == 0) { // 処理完了待ち　(処理完了でFRDY = 1)
  }

  R_FACI_LP->FCR = 0x04;
  R_FACI_LP->FCR = 0x00; // 処理停止

  while (R_FACI_LP->FSTATR1_b.FRDY == 1) { // FRDY = 0の確認待ち (FRDY=0後、次の処理実行可能)
  }

  if ((R_FACI_LP->FSTATR2_b.ILGLERR == 1) || (R_FACI_LP->FSTATR2_b.ERERR == 1)) // イレーズ中にエラー発生またはイリーガルなコマンド発行
  {
    R_FACI_LP->FRESETR_b.FRESET = 1; // フラッシュのリセット
    R_FACI_LP->FRESETR_b.FRESET = 0; // リセット解除
    return 0x01;                     // イレーズ失敗
  }

  return 0; // イレーズ成功
}

//
// データフラッシュ データ書込み
//
// 入力: block_index:  ブロックインデックス (0～3)
// 出力: err_fg = 0 :書込み成功
//              = 1 :書き込み失敗
//
// 　注意:
//  データを書き込む前にイレーズが必要です。
//  イレーズは1ブロック(256byte)単位です。
//  データフラッシュへの書き込みは1バイト単位で行います。
//

uint32_t data_flash_write(uint32_t block_index, uint8_t *wr_buf, uint32_t wr_num)
{
  uint32_t i;
  uint32_t start_adrs;
  uint32_t write_adrs;


  start_adrs = 0x100 * (block_index) + DATA_FLASH_WRITE_BASE_ADRS; // ブロック開始アドレス 書込み用

  for (i = 0; i < wr_num; i++) { // 書き込み処理

    write_adrs = start_adrs + i;
    R_FACI_LP->FSARH = write_adrs >> 16; // 書き込み先アドレスの設定
    R_FACI_LP->FSARL = write_adrs & 0xFFFF;

    R_FACI_LP->FWBL0 = wr_buf[i]; // 書き込みデータ(1byte)セット

    R_FACI_LP->FCR = 0x81; // 書き込み実行

    while (R_FACI_LP->FSTATR1_b.FRDY == 0) { // 処理完了待ち　(処理完了でFRDY = 1)
    }

    R_FACI_LP->FCR = 0x01;
    R_FACI_LP->FCR = 0x00; // 処理停止

    if ((R_FACI_LP->FSTATR2_b.ILGLERR == 1) || (R_FACI_LP->FSTATR2_b.ERERR == 1)) // イレーズ中にエラー発生またはイリーガルなコマンド発行
    {
      R_FACI_LP->FRESETR_b.FRESET = 1; // フラッシュのリセット
      R_FACI_LP->FRESETR_b.FRESET = 0; // リセット解除
      return 0x01;                     // イレーズ失敗
    }
  }

  return 0; // 書き込み成功
}
