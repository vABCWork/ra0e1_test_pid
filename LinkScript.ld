/* Memory layout for the Renesas RA0 R7FA0E107 3CFJ. */
RAM_START = 0x20004000;
RAM_LENGTH = 0x00003000;
FLASH_START = 0x00000440;
FLASH_LENGTH = 0x0000fbc0;
FLASH_GAP_START = 0x00000000;
FLASH_GAP_LENGTH = 0x00000400;
OPTION_SETTING_OFS0_START = 0x00000400;
OPTION_SETTING_OFS0_LENGTH = 0x00000004;
OPTION_SETTING_OFS1_START = 0x00000404;
OPTION_SETTING_OFS1_LENGTH = 0x00000004;

MEMORY
{
    RAM (rwx) : ORIGIN = RAM_START, LENGTH = RAM_LENGTH
    FLASH (rx) : ORIGIN = FLASH_START, LENGTH = FLASH_LENGTH
    FLASH_GAP (rx) : ORIGIN = FLASH_GAP_START, LENGTH = FLASH_GAP_LENGTH
    OPTION_SETTING_OFS0 (r) : ORIGIN = OPTION_SETTING_OFS0_START, LENGTH = OPTION_SETTING_OFS0_LENGTH
    OPTION_SETTING_OFS1 (r) : ORIGIN = OPTION_SETTING_OFS1_START, LENGTH = OPTION_SETTING_OFS1_LENGTH
}

ENTRY(Reset_Handler)

__StackTop = ORIGIN(RAM) + LENGTH(RAM);
__ram_start__ = ORIGIN(RAM);
__ram_end__ = ORIGIN(RAM) + LENGTH(RAM);

SECTIONS
{
    /* Vectors and reset code occupy the reserved flash gap. */
    .flash_boot ORIGIN(FLASH_GAP) (READONLY) :
    {
        _VECTORS = .;
        KEEP(*(.fixed_vectors))
        KEEP(*(.application_vectors))
        KEEP(*(.text.Reset_Handler))
    }> FLASH_GAP

    /* Initialized data runs in RAM and is copied from flash at startup. */
    .data :
    {
        _sdata = .;
        *(.data*)
        *(vtable)
        _edata = .;
    }> RAM AT > FLASH

    /* Zero-initialized data is cleared by startup code. */
    .bss (NOLOAD) :
    {
        _sbss = .;
        KEEP(*(.bss.RXI0_DTC))
        KEEP(*(.bss.TXI0_DTC))
        *(.bss*)
        *(COMMON)
        _ebss = .;
    }> RAM

    .text (READONLY) :
    {
        *(.text*)
        *(.rodata*)
    }> FLASH

    /* DTC vector entries contain the RAM addresses of their transfer information. */
    /* SAU0_UART_TXI0: IQR番号=イベント番号=18 , 18x4=72 = 0x48 */
    .dtc_vector_txi0 0x0000fc48 (READONLY) :
    {
        LONG(TXI0_DTC)
    }> FLASH
    
   /* SAU0_UART_RXI0: IQR番号=イベント番号=27 , 27x4=108 = 0x6c */
    .dtc_vector_rxi0 0x0000fc6c (READONLY) :
    {
        LONG(RXI0_DTC)
    }> FLASH

    .option_setting_ofs0 ORIGIN(OPTION_SETTING_OFS0) (READONLY) :
    {
        KEEP(*(.option_setting_ofs0))
    }> OPTION_SETTING_OFS0

    .option_setting_ofs1 ORIGIN(OPTION_SETTING_OFS1) (READONLY) :
    {
        KEEP(*(.option_setting_ofs1))
    }> OPTION_SETTING_OFS1
    

    _sidata = LOADADDR(.data);
}
