#include "misratypes.h"
#include "simple_R7FA0E107.h"

//
// linker scriptで定義されるシンボルの宣言
//
extern uint8_t
    _sidata; // 初期値付きの静的変数の初期値のコピー元 (ROM上のアドレス)
extern uint8_t _sdata; // 初期値付きの静的変数のコピー先(RAM上のアドレス)
extern uint8_t
    _edata; // 初期値付きの静的変数のコピー先の終端アドレス(RAM上のアドレス)

extern uint8_t _sbss;      // 初期値なしの静的変数のコピー先(RAM上のアドレス)
extern uint8_t _ebss;      // 初期値なしの静的変数のコピー先の終端アドレス
extern uint8_t __StackTop; // スタックの先頭アドレス

extern int main(void);

void Reset_Handler(void)
    __attribute__((section(".text.Reset_Handler"), naked, noreturn));
static void startup_main(void) __attribute__((used, noreturn));
void Default_Handler(void) __attribute__((noreturn));
void NMI_Handler(void) __attribute__((noreturn));
void HardFault_Handler(void) __attribute__((noreturn));
void SVCall_Handler(void) __attribute__((noreturn));
void PendSV_Handler(void) __attribute__((noreturn));
void SysTick_Handler(void) __attribute__((noreturn));

static void init_static(void);

static void operating_frequency_set(void);

#define DECLARE_IRQ_HANDLER(handler) void handler(void) __attribute__((weak, alias("Default_Handler")))

DECLARE_IRQ_HANDLER(IWDT_NMIUNDF_IRQHandler);
DECLARE_IRQ_HANDLER(LVD_LVD1_IRQHandler);
DECLARE_IRQ_HANDLER(PORT_IRQ0_IRQHandler);
DECLARE_IRQ_HANDLER(PORT_IRQ1_IRQHandler);
DECLARE_IRQ_HANDLER(PORT_IRQ2_IRQHandler);
DECLARE_IRQ_HANDLER(PORT_IRQ3_IRQHandler);
DECLARE_IRQ_HANDLER(PORT_IRQ4_IRQHandler);
DECLARE_IRQ_HANDLER(PORT_IRQ5_IRQHandler);
DECLARE_IRQ_HANDLER(DTC_COMPLETE_IRQHandler);
DECLARE_IRQ_HANDLER(FLASH_FRDYI_IRQHandler);
DECLARE_IRQ_HANDLER(SAU1_TXI2_IRQHandler);
DECLARE_IRQ_HANDLER(SAU1_RXI2_IRQHandler);
DECLARE_IRQ_HANDLER(SAU1_ERRI2_IRQHandler);
DECLARE_IRQ_HANDLER(ELC_SWEVT0_IRQHandler);
DECLARE_IRQ_HANDLER(ELC_SWEVT1_IRQHandler);
DECLARE_IRQ_HANDLER(TRNG_RDREQ_IRQHandler);
DECLARE_IRQ_HANDLER(SAU0_TXI0_IRQHandler);
DECLARE_IRQ_HANDLER(TAU0_TMI00_IRQHandler);
DECLARE_IRQ_HANDLER(SAU0_ERRI0_IRQHandler);
DECLARE_IRQ_HANDLER(TAU0_TMI01H_IRQHandler);
DECLARE_IRQ_HANDLER(SAU0_TXI1_IRQHandler);
DECLARE_IRQ_HANDLER(SAU0_RXI1_IRQHandler);
DECLARE_IRQ_HANDLER(SAU0_ERRI1_IRQHandler);
DECLARE_IRQ_HANDLER(TAU0_TMI03H_IRQHandler);
DECLARE_IRQ_HANDLER(IICA0_TXRXI_IRQHandler);
DECLARE_IRQ_HANDLER(SAU0_RXI0_IRQHandler);
DECLARE_IRQ_HANDLER(TAU0_TMI01_IRQHandler);
DECLARE_IRQ_HANDLER(TAU0_TMI02_IRQHandler);
DECLARE_IRQ_HANDLER(TAU0_TMI03_IRQHandler);
DECLARE_IRQ_HANDLER(ADC12_ADI_IRQHandler);
DECLARE_IRQ_HANDLER(RTC_ALM_OR_PRD_IRQHandler);
DECLARE_IRQ_HANDLER(TML32_ITL_OR_IRQHandler);
DECLARE_IRQ_HANDLER(TAU0_TMI04_IRQHandler);
DECLARE_IRQ_HANDLER(TAU0_TMI05_IRQHandler);
DECLARE_IRQ_HANDLER(TAU0_TMI06_IRQHandler);
DECLARE_IRQ_HANDLER(TAU0_TMI07_IRQHandler);
DECLARE_IRQ_HANDLER(UARTA0_ERRI_IRQHandler);
DECLARE_IRQ_HANDLER(UARTA0_TXI_IRQHandler);
DECLARE_IRQ_HANDLER(UARTA0_RXI_IRQHandler);

//  ARM ベクタテーブルの定義 （ベクタ番号 0〜15）
__attribute__((section(".fixed_vectors"), used))
const uintptr_t __Vectors[] = {(uintptr_t)&__StackTop,        // vector 0
                               (uintptr_t)Reset_Handler,      // 1
                               (uintptr_t)NMI_Handler,        // 2
                               (uintptr_t)HardFault_Handler,  // 3
                               0U,                            // 4: Reserved
                               0U,                            // 5: Reserved
                               0U,                            // 6: Reserved
                               0U,                            // 7: Reserved
                               0U,                            // 8: Reserved
                               0U,                            // 9: Reserved
                               0U,                            // 10: Reserved
                               (uintptr_t)SVCall_Handler,     // 11
                               0U,                            // 12
                               0U,                            // 13
                               (uintptr_t)PendSV_Handler,     // 14
                               (uintptr_t)SysTick_Handler};   // vector 15

//  アプリケーションベクタテーブルの定義
//  IRQ番号 0〜63（ベクタ番号 16〜79）
__attribute__((section(".application_vectors"),
               used)) static const uintptr_t application_vectors[64] = {
    (uintptr_t)IWDT_NMIUNDF_IRQHandler,     // IRQ 0  (vector 16)
    (uintptr_t)LVD_LVD1_IRQHandler,         // IRQ 1  (vector 17)
    (uintptr_t)PORT_IRQ0_IRQHandler,        // IRQ 2  (vector 18)
    (uintptr_t)PORT_IRQ1_IRQHandler,        // IRQ 3  (vector 19)
    (uintptr_t)PORT_IRQ2_IRQHandler,        // IRQ 4  (vector 20)
    (uintptr_t)PORT_IRQ3_IRQHandler,        // IRQ 5  (vector 21)
    (uintptr_t)PORT_IRQ4_IRQHandler,        // IRQ 6  (vector 22)
    (uintptr_t)PORT_IRQ5_IRQHandler,        // IRQ 7  (vector 23)
    0U,                                     // IRQ 8  Reserved
    0U,                                     // IRQ 9  Reserved
    (uintptr_t)DTC_COMPLETE_IRQHandler,     // IRQ 10 (vector 26)
    (uintptr_t)FLASH_FRDYI_IRQHandler,      // IRQ 11 (vector 27)
    (uintptr_t)SAU1_TXI2_IRQHandler,        // IRQ 12 (vector 28)
    (uintptr_t)SAU1_RXI2_IRQHandler,        // IRQ 13 (vector 29)
    (uintptr_t)SAU1_ERRI2_IRQHandler,       // IRQ 14 (vector 30)
    (uintptr_t)ELC_SWEVT0_IRQHandler,       // IRQ 15 (vector 31)
    (uintptr_t)ELC_SWEVT1_IRQHandler,       // IRQ 16 (vector 32)
    (uintptr_t)TRNG_RDREQ_IRQHandler,       // IRQ 17 (vector 33)
    (uintptr_t)SAU0_TXI0_IRQHandler,        // IRQ 18 (vector 34)
    (uintptr_t)TAU0_TMI00_IRQHandler,       // IRQ 19 (vector 35)
    (uintptr_t)SAU0_ERRI0_IRQHandler,       // IRQ 20 (vector 36)
    (uintptr_t)TAU0_TMI01H_IRQHandler,      // IRQ 21 (vector 37)
    (uintptr_t)SAU0_TXI1_IRQHandler,        // IRQ 22 (vector 38)
    (uintptr_t)SAU0_RXI1_IRQHandler,        // IRQ 23 (vector 39)
    (uintptr_t)SAU0_ERRI1_IRQHandler,       // IRQ 24 (vector 40)
    (uintptr_t)TAU0_TMI03H_IRQHandler,      // IRQ 25 (vector 41)
    (uintptr_t)IICA0_TXRXI_IRQHandler,      // IRQ 26 (vector 42)
    (uintptr_t)SAU0_RXI0_IRQHandler,        // IRQ 27 (vector 43)
    (uintptr_t)TAU0_TMI01_IRQHandler,       // IRQ 28 (vector 44)
    (uintptr_t)TAU0_TMI02_IRQHandler,       // IRQ 29 (vector 45)
    (uintptr_t)TAU0_TMI03_IRQHandler,       // IRQ 30 (vector 46)
    (uintptr_t)ADC12_ADI_IRQHandler,        // IRQ 31 (vector 47)
    (uintptr_t)RTC_ALM_OR_PRD_IRQHandler,   // IRQ 32 (vector 48)
    (uintptr_t)TML32_ITL_OR_IRQHandler,     // IRQ 33 (vector 49)
    0U,                                     // IRQ 34 Reserved
    (uintptr_t)TAU0_TMI04_IRQHandler,       // IRQ 35 (vector 51)
    (uintptr_t)TAU0_TMI05_IRQHandler,       // IRQ 36 (vector 52)
    (uintptr_t)TAU0_TMI06_IRQHandler,       // IRQ 37 (vector 53)
    (uintptr_t)TAU0_TMI07_IRQHandler,       // IRQ 38 (vector 54)
    (uintptr_t)UARTA0_ERRI_IRQHandler,      // IRQ 39 (vector 55)
    (uintptr_t)UARTA0_TXI_IRQHandler,       // IRQ 40 (vector 56)
    (uintptr_t)UARTA0_RXI_IRQHandler,       // IRQ 41 (vector 57)
    0U,                                     // IRQ 42 Reserved
    0U,                                     // IRQ 43 Reserved
    0U,                                     // IRQ 44 Reserved
    0U,                                     // IRQ 45 Reserved
    0U,                                     // IRQ 46 Reserved
    0U,                                     // IRQ 47 Reserved
    0U,                                     // IRQ 48 Reserved
    0U,                                     // IRQ 49 Reserved
    0U,                                     // IRQ 50 Reserved
    0U,                                     // IRQ 51 Reserved
    0U,                                     // IRQ 52 Reserved
    0U,                                     // IRQ 53 Reserved
    0U,                                     // IRQ 54 Reserved
    0U,                                     // IRQ 55 Reserved
    0U,                                     // IRQ 56 Reserved
    0U,                                     // IRQ 57 Reserved
    0U,                                     // IRQ 58 Reserved
    0U,                                     // IRQ 59 Reserved
    0U,                                     // IRQ 60 Reserved
    0U,                                     // IRQ 61 Reserved
    0U,                                     // IRQ 62 Reserved
    0U};                                    // IRQ 63 Reserved

//
//  リセットハンドラ
//  リセット解除後に最初に実行される。
//  1) RAM領域の 0 クリア (インラインアセンブラ)
//      __ram_start__ : linkScript.ldで設定 0x2000 4000
//      __ram_end__   : linkScript.ldで設定 0x2000 7000
//  2)　初期値付き静的変数の初期化 (初期値をROMからRAMへコピー)
//  3) 　クロック設定
//  4)  main() 読み出し
//
void Reset_Handler(void) {

  __asm volatile(
      ".syntax unified\n"
      "cpsid i\n"                // 割り込み禁止
      "ldr r0, =__ram_start__\n" // RAM topアドレス(0x2000 4000)
      "ldr r1, =__ram_end__\n"   // end address  (0x2000 7000)
      "movs r2, #0\n"            // r2= 0x00

      "1:\n"              // label_1:
      "cmp r0, r1\n"      // 現在のアドレス(r0)とend address(r1)を比較 r0-r1
      "bcs 2f\n"          // if (r0 >= r1) goto label_2;
      "str r2, [r0]\n"    // [r0]へ 0 設定
      "adds r0, r0, #4\n" // 現在のアドレス + 4　(r0 = r0 + 4)
      "b 1b\n"            // label_1へ

      "2:\n"); // label_2:

  init_static(); // 静的変数（初期値付き）の初期化

  operating_frequency_set(); // クロック設定 ICLK,PCLKB = 32[MHz]

  (void)main(); // メイン処理へ

  while (1) {
  }
}

//
//    静的変数の初期化
// 1) 初期値付きの静的変数の初期値を　ROM上のsidataからRAM上のsdataにコピーする
//   ROM:              RAM:
//     sidata  ---->   sdata 　(終端は edata)
//
static void init_static(void) {

  const uint8_t *source = &_sidata; // 初期値付きの静的変数の初期値のコピー元
  volatile uint8_t *destination = &_sdata; // 初期値付きの静的変数のコピー先

  const volatile uint8_t *data_end =
      &_edata; // 初期値付きの静的変数のコピー先の終端アドレス

  while (destination < data_end) { // 初期値付きの静的変数の初期化
    *destination++ = *source++;    // コピー元からコピー先へ初期値をコピー
  }
}

//    クロックの設定
//   　　　システムクロック (ICLK): 32[MHz]
//  周辺モジュールクロック(PCLKB): 32[MHz]
//
//  オプション設定メモリの OFS1で、高速オンチップオシレータが 32[MHz]となるように設定済み。 (option.c)
//
static void operating_frequency_set(void) {

  R_SYSTEM->PRCR = 0xA501; // レジスタプロテクト解除(クロック発生回路関連レジスタへの書き込み許可)

  R_SYSTEM->HOCODIV = 0x00; // HOCOの分周比を1に設定  32[MHz]

  R_SYSTEM->HOCOCR = 0x00; // HOCOを動作
  while (R_SYSTEM->OSCSF_b.HOCOSF == 0);   // HOCO安定待ち

  R_SYSTEM->FOCOSCR = 0x00; // FOCOをHOCOに設定
  while (R_SYSTEM->FOCOSCR_b.CKST != 0);	// 設定完了か

  R_SYSTEM->FMAINSCR = 0x00; // FMAINをFOCOに設定
  while (R_SYSTEM->FMAINSCR_b.CKST != 0);  // 設定完了か

  R_SYSTEM->ICLKSCR = 0x00; // ICLKをFMAINに設定
  while (R_SYSTEM->ICLKSCR_b.CKST != 0); // 設定完了か

  R_SYSTEM->PRCR = 0xA500; // クロック発生回路関連レジスタへの書き込み禁止
}

// デフォルトハンドラ
void Default_Handler(void) {
  while (1) {
  }
}

void NMI_Handler(void) { Default_Handler(); } // NMIハンドラ

void HardFault_Handler(void) { Default_Handler(); } // HardFaultハンドラ

void SVCall_Handler(void) { Default_Handler(); } // SVCallハンドラ

void PendSV_Handler(void) { Default_Handler(); } // PendSVハンドラ

void SysTick_Handler(void) { Default_Handler(); } // SysTickハンドラ
