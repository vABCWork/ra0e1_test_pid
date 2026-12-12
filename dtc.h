
// 転送情報用　構造体 (フルアドレスモード)
struct dtcreg_full {
	uint8_t   wk0;			// 予約
	uint8_t   wk1;			// 予約
	uint8_t   MRB;
	uint8_t   MRA;
	volatile void *SAR;
	volatile void *DAR;
	uint16_t  CRB;
	uint16_t  CRA;
};

#define DTC_UART_RCV_NUMBER		(12)		// 受信は12バイト固定
#define DTC_UART_SND_NUMBER		(36)		// 送信は36バイト固定

extern struct dtcreg_full RXI0_DTC;
extern struct dtcreg_full TXI0_DTC;

void  initDTC(void);

void  set_dtc_txi0(void);
void  set_dtc_rxi0(void);

