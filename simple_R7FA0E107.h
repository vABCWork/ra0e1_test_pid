

#define __O volatile  /*!< Defines 'write only' permissions */
#define __IO volatile /*!< Defines 'read / write' permissions */

/* following defines should be used for structure members */
#define __IM                                                                   \
  volatile const      /*! Defines 'read only' structure member permissions */
#define __OM volatile /*! Defines 'write only' structure member permissions */
#define __IOM                                                                  \
  volatile /*! Defines 'read / write' structure member permissions */




// A/D Converter (R_ADC_D)
// line 1118
//
typedef struct                         /*!< (@ 0x400A1800) R_ADC_D Structure                                          */
{
    union
    {
        __IOM uint8_t ADM0;            /*!< (@ 0x00000000) A/D Converter Mode Register 0                              */

        struct
        {
            __IOM uint8_t ADCE : 1;    /*!< [0..0] A/D Voltage Comparator Operation Control                           */
            __IOM uint8_t LV   : 2;    /*!< [2..1] Select Operation Voltage Mode                                      */
            __IOM uint8_t FR   : 3;    /*!< [5..3] Select Conversion Clock (fAD)                                      */
            __IOM uint8_t ADMD : 1;    /*!< [6..6] Specification of the A/D Conversion Channel Selection
                                        *   Mode                                                                      */
            __IOM uint8_t ADCS : 1;    /*!< [7..7] A/D Conversion Operation Control                                   */
        } ADM0_b;
    };

    union
    {
        __IOM uint8_t ADS;             /*!< (@ 0x00000001) Analog Input Channel Specification Register                */

        struct
        {
            __IOM uint8_t ADS   : 5;   /*!< [4..0] Selection of the Analog Input Channel (See to )                    */
            uint8_t             : 2;
            __IOM uint8_t ADISS : 1;   /*!< [7..7] Select Internal or External of Analog Input (See to )              */
        } ADS_b;
    };

    union
    {
        __IOM uint8_t ADM1;            /*!< (@ 0x00000002) A/D Converter Mode Register 1                              */

        struct
        {
            __IOM uint8_t ADTRS : 3;   /*!< [2..0] Selection of the Hardware Trigger Signal                           */
            __IOM uint8_t ADLSP : 1;   /*!< [3..3] PCLKB Input Frequency Setting                                      */
            uint8_t             : 1;
            __IOM uint8_t ADSCM : 1;   /*!< [5..5] Specification of the A/D Conversion Mode                           */
            __IOM uint8_t ADTMD : 2;   /*!< [7..6] Selection of the A/D Conversion Trigger Mode                       */
        } ADM1_b;
    };
    __IM uint8_t  RESERVED;
    __IM uint16_t RESERVED1[134];

    union
    {
        __IOM uint8_t ADM2;            /*!< (@ 0x00000110) A/D Converter Mode Register 2                              */

        struct
        {
            __IOM uint8_t ADTYP  : 2;  /*!< [1..0] ADTYP                                                              */
            __IOM uint8_t AWC    : 1;  /*!< [2..2] AWC                                                                */
            __IOM uint8_t ADRCK  : 1;  /*!< [3..3] ADRCK                                                              */
            uint8_t              : 1;
            __IOM uint8_t ADREFM : 1;  /*!< [5..5] ADREFM                                                             */
            __IOM uint8_t ADREFP : 2;  /*!< [7..6] ADREFP                                                             */
        } ADM2_b;
    };
    __IOM uint8_t ADUL;                /*!< (@ 0x00000111) Conversion Result Comparison Upper Limit Setting
                                        *                  Register                                                   */
    __IOM uint8_t ADLL;                /*!< (@ 0x00000112) Conversion Result Comparison Lower Limit Setting
                                        *                  Register                                                   */

    union
    {
        __IOM uint8_t ADTES;           /*!< (@ 0x00000113) A/D Test Register                                          */

        struct
        {
            __IOM uint8_t ADTES : 2;   /*!< [1..0] Selection of A/D Conversion Target for Testing                     */
            uint8_t             : 6;
        } ADTES_b;
    };
    __IM uint16_t RESERVED2[6];

    union
    {
        __IM uint16_t ADCR[4];         /*!< (@ 0x00000120) A/D Conversion Result Register                             */

        struct
        {
            uint16_t            : 8;
            __IM uint16_t ADCRH : 8;   /*!< [15..8] 8-bit A/D Conversion Result Register                              */
        } ADCR_b[4];
    };
} R_ADC_D_Type;                        /*!< Size = 296 (0x128)                                                        */


// line 1335
// Cyclic Redundancy Check (CRC) Calculator (R_CRC)
typedef struct /*!< (@ 0x40074000) R_CRC Structure */
{
  union {
    __IOM uint8_t CRCCR0; /*!< (@ 0x00000000) CRC Control Register0 */

    struct {
      __IOM uint8_t GPS : 3; /*!< [2..0] CRC Generating Polynomial Switching */
      uint8_t : 3;
      __IOM uint8_t LMS : 1;   /*!< [6..6] CRC Calculation Switching   */
      __OM uint8_t DORCLR : 1; /*!< [7..7] CRCDOR Register Clear */
    } CRCCR0_b;
  };

  union {
    __IOM uint8_t CRCCR1; /*!< (@ 0x00000001) CRC Control Register1 */

    struct {
      uint8_t : 6;
      __IOM uint8_t CRCSWR : 1; /*!< [6..6] Snoop-on-write/read switch bit */
      __IOM uint8_t CRCSEN : 1; /*!< [7..7] Snoop enable bit */
    } CRCCR1_b;
  };
  __IM uint16_t RESERVED;

  union {
    union {
      __IOM uint32_t CRCDIR; /*!< (@ 0x00000004) CRC Data Input Register */

      struct {
        __IOM uint32_t CRCDIR : 32; /*!< [31..0] Calculation input Data (Case of
                                       CRC-32, CRC-32C )                 */
      } CRCDIR_b;
    };

    union {
      __IOM uint8_t CRCDIR_BY; /*!< (@ 0x00000004) CRC Data Input Register (byte
                                  access)                      */

      struct {
        __IOM uint8_t CRCDIR_BY : 8; /*!< [7..0] Calculation input Data ( Case
                                      * of CRC-8, CRC-16 or CRC-CCITT
                                      *   ) */
      } CRCDIR_BY_b;
    };
  };

  union {
    union {
      __IOM uint32_t CRCDOR; /*!< (@ 0x00000008) CRC Data Output Register */

      struct {
        __IOM uint32_t CRCDOR : 32; /*!< [31..0] Calculation output Data (Case
                                       of CRC-32, CRC-32C )                */
      } CRCDOR_b;
    };

    union {
      __IOM uint16_t CRCDOR_HA; /*!< (@ 0x00000008) CRC Data Output Register
                                   (halfword access)                 */

      struct {
        __IOM uint16_t CRCDOR_HA : 16; /*!< [15..0] Calculation output Data
                                        * (Case of CRC-16 or CRC-CCITT
                                        *   ) */
      } CRCDOR_HA_b;
    };

    union {
      __IOM uint8_t CRCDOR_BY; /*!< (@ 0x00000008) CRC Data Output Register(byte
                                  access)                      */

      struct {
        __IOM uint8_t CRCDOR_BY
            : 8; /*!< [7..0] Calculation output Data (Case of CRC-8 ) */
      } CRCDOR_BY_b;
    };
  };

  union {
    __IOM uint16_t CRCSAR; /*!< (@ 0x0000000C) Snoop Address Register */

    struct {
      __IOM uint16_t CRCSA : 14; /*!< [13..0] snoop address bitSet the I/O
                                    register address to snoop            */
      uint16_t : 2;
    } CRCSAR_b;
  };
  __IM uint16_t RESERVED1;
} R_CRC_Type; /*!< Size = 16 (0x10) */

//
// R_DTC
// line 1505
//
typedef struct /*!< (@ 0x40005400) R_DTC Structure */
{
  union {
    __IOM uint8_t DTCCR; /*!< (@ 0x00000000) DTC Control Register */

    struct {
      uint8_t : 4;
      __IOM uint8_t RRS
          : 1; /*!< [4..4] DTC Transfer Information Read Skip Enable. */
      uint8_t : 3;
    } DTCCR_b;
  };
  __IM uint8_t RESERVED;
  __IM uint16_t RESERVED1;

  union {
    __IOM uint32_t DTCVBR; /*!< (@ 0x00000004) DTC Vector Base Register */

    struct {
      __IOM uint32_t DTCVBR : 32; /*!< [31..0] DTC Vector Base Address. */
    } DTCVBR_b;
  };

  union {
    __IOM uint8_t DTCADMOD; /*!< (@ 0x00000008) DTC Address Mode Register */

    struct {
      __IOM uint8_t SHORT : 1; /*!< [0..0] Short-Address Mode Set */
      uint8_t : 7;
    } DTCADMOD_b;
  };
  __IM uint8_t RESERVED2;
  __IM uint16_t RESERVED3;

  union {
    __IOM uint8_t DTCST; /*!< (@ 0x0000000C) DTC Module Start Register */

    struct {
      __IOM uint8_t DTCST : 1; /*!< [0..0] DTC Module Start */
      uint8_t : 7;
    } DTCST_b;
  };
  __IM uint8_t RESERVED4;

  union {
    __IM uint16_t DTCSTS; /*!< (@ 0x0000000E) DTC Status Register */

    struct {
      __IM uint16_t VECN
          : 8; /*!< [7..0] DTC-Activating Vector Number MonitoringThese bits
                * indicate the vector number for the activating source when DTC
                * transfer is in progress.The value is only valid if DTC
                * transfer is in progress (the value of the ACT flag is 1) */
      uint16_t : 7;
      __IM uint16_t ACT : 1; /*!< [15..15] DTC Active Flag */
    } DTCSTS_b;
  };

  union {
    __IOM uint8_t
        DTCCR_SEC; /*!< (@ 0x00000010) DTC Control Register for secure Region */

    struct {
      uint8_t : 4;
      __IOM uint8_t RRS
          : 1; /*!< [4..4] DTC Transfer Information Read Skip Enable. */
      uint8_t : 3;
    } DTCCR_SEC_b;
  };
  __IM uint8_t RESERVED5;
  __IM uint16_t RESERVED6;

  union {
    __IOM uint32_t DTCVBR_SEC; /*!< (@ 0x00000014) DTC Vector Base Register for
                                  secure Region                 */

    struct {
      __IOM uint32_t DTCVBR : 32; /*!< [31..0] DTC Vector Base Address. */
    } DTCVBR_SEC_b;
  };

  union {
    __IOM uint32_t
        DTCDISP; /*!< (@ 0x00000018) DTC Address Displacement Register */

    struct {
      __IOM uint32_t DTCDISP : 32; /*!< [31..0] DTC Address Displacement */
    } DTCDISP_b;
  };
  __IM uint32_t RESERVED7;

  union {
    __IOM uint32_t DTEVR; /*!< (@ 0x00000020) DTC Error Vector Register */

    struct {
      __IM uint32_t DTEV : 8; /*!< [7..0] DTC Error Vector Number */
      __IM uint32_t DTEVSAM
          : 1; /*!< [8..8] DTC Error Vector Number SA Monitor */
      uint32_t : 7;
      __IOM uint32_t DTESTA : 1; /*!< [16..16] DTC Error Status Flag */
      uint32_t : 15;
    } DTEVR_b;
  };

  union {
    __IOM uint32_t DTCIBR; /*!< (@ 0x00000024) DTC Index Table Base Register */

    struct {
      uint32_t : 10;
      __IOM uint32_t DTCIBR : 22; /*!< [31..10] DTC Index Table Base Address */
    } DTCIBR_b;
  };

  union {
    __IOM uint8_t DTCOR; /*!< (@ 0x00000028) DTC Operation Register */

    struct {
      __IOM uint8_t SQTFRL : 1; /*!< [0..0] Sequence Transfer Stop */
      uint8_t : 7;
    } DTCOR_b;
  };
  __IM uint8_t RESERVED8;
  __IM uint16_t RESERVED9;

  union {
    __IOM uint16_t
        DTCSQE; /*!< (@ 0x0000002C) DTC Sequence Transfer Enable Register */

    struct {
      __IOM uint16_t VECN
          : 8; /*!< [7..0] DTC Sequence Transfer Vector Number Specified */
      uint16_t : 7;
      __IOM uint16_t ESPSEL : 1; /*!< [15..15] DTC Sequence Transfer Enable */
    } DTCSQE_b;
  };
  __IM uint16_t RESERVED10;
} R_DTC_Type; /*!< Size = 48 (0x30) */



//
// Flash Application Command Interface (R_FACI_LP)
//   line 1690

typedef struct                         /*!< (@ 0x407EC000) R_FACI_LP Structure                                        */
{
    __IM uint32_t RESERVED[36];
    __IOM uint8_t DFLCTL;              /*!< (@ 0x00000090) Flash P/E Mode Control Register                            */
    __IM uint8_t  RESERVED1;
    __IM uint16_t RESERVED2;
    __IM uint32_t RESERVED3[27];

    union
    {
        __IOM uint8_t FPMCR;           /*!< (@ 0x00000100) Flash P/E Mode Control Register                            */

        struct
        {
            uint8_t            : 1;
            __IOM uint8_t FMS0 : 1;    /*!< [1..1] Flash Operating Mode Select 0FMS2,1,0: 000: Read mode
                                        *   011: Discharge mode 1 111: Discharge mode 2 101: Code Flash
                                        *   P/E mode 010: Data flash P/E mode Others: Setting prohibited.             */
            uint8_t             : 1;
            __IOM uint8_t RPDIS : 1;   /*!< [3..3] Code Flash P/E Disable                                             */
            __IOM uint8_t FMS1  : 1;   /*!< [4..4] The bit to make data flash a programming modeRefer to
                                        *   the description of the FMS0 bit.                                          */
            uint8_t            : 1;
            __IOM uint8_t VLPE : 1;    /*!< [6..6] Low-Voltage P/E Mode Enable                                        */
            __IOM uint8_t FMS2 : 1;    /*!< [7..7] Flash Operating Mode Select 2.Refer to the description
                                        *   of the FMS0 bit.                                                          */
        } FPMCR_b;
    };
    __IM uint8_t  RESERVED4;
    __IM uint16_t RESERVED5;

    union
    {
        __IOM uint8_t FASR;            /*!< (@ 0x00000104) Flash Area Select Register                                 */

        struct
        {
            __IOM uint8_t EXS : 1;     /*!< [0..0] Extra area select                                                  */
            uint8_t           : 7;
        } FASR_b;
    };
    __IM uint8_t  RESERVED6;
    __IM uint16_t RESERVED7;

    union
    {
        __IOM uint16_t FSARL;             /*!< (@ 0x00000108) Flash Processing Start Address Register L                  */

        struct
        {
            __IOM uint16_t FSAR15_0 : 16; /*!< [15..0] Start address                                                     */
        } FSARL_b;
    };
    __IM uint16_t RESERVED8;
    __IM uint32_t RESERVED9;

    union
    {
        __IOM uint16_t FSARH;             /*!< (@ 0x00000110) Flash Processing Start Address Register H                  */

        struct
        {
            __IOM uint16_t FSAR20_16 : 5; /*!< [4..0] Start address                                                      */
            uint16_t                 : 4;
            __IOM uint16_t FSAR31_25 : 7; /*!< [15..9] Start address                                                     */
        } FSARH_b;
    };
    __IM uint16_t RESERVED10;

    union
    {
        __IOM uint8_t FCR;             /*!< (@ 0x00000114) Flash Control Register                                     */

        struct
        {
            __IOM uint8_t CMD  : 4;    /*!< [3..0] Software Command Setting                                           */
            __IOM uint8_t DRC  : 1;    /*!< [4..4] Data Read Completion                                               */
            uint8_t            : 1;
            __IOM uint8_t STOP : 1;    /*!< [6..6] Forced Processing Stop                                             */
            __IOM uint8_t OPST : 1;    /*!< [7..7] Processing Start                                                   */
        } FCR_b;
    };
    __IM uint8_t  RESERVED11;
    __IM uint16_t RESERVED12;

    union
    {
        __IOM uint16_t FEARL;             /*!< (@ 0x00000118) Flash Processing End Address Register L                    */

        struct
        {
            __IOM uint16_t FEAR15_0 : 16; /*!< [15..0] End address                                                       */
        } FEARL_b;
    };
    __IM uint16_t RESERVED13;
    __IM uint32_t RESERVED14;

    union
    {
        __IOM uint32_t FEARH;             /*!< (@ 0x00000120) Flash Processing End Address Register H                    */

        struct
        {
            __IOM uint32_t FEAR20_16 : 5; /*!< [4..0] End address                                                        */
            uint32_t                 : 4;
            __IOM uint32_t FEAR31_25 : 7; /*!< [15..9] End address                                                       */
            uint32_t                 : 16;
        } FEARH_b;
    };

    union
    {
        __IOM uint32_t FRESETR;        /*!< (@ 0x00000124) Flash Reset Register                                       */

        struct
        {
            __IOM uint32_t FRESET : 1; /*!< [0..0] Software Reset of the registers                                    */
            uint32_t              : 31;
        } FRESETR_b;
    };

    union
    {
        __IM uint32_t FSTATR00;         /*!< (@ 0x00000128) Flash Status Register00                                    */

        struct
        {
            __IM uint32_t ERERR0   : 1; /*!< [0..0] Erase Error Flag0                                                  */
            __IM uint32_t PRGERR0  : 1; /*!< [1..1] Program Error Flag0                                                */
            __IM uint32_t PRGERR01 : 1; /*!< [2..2] Program Error Flag 01                                              */
            __IM uint32_t BCERR0   : 1; /*!< [3..3] Blank Check Error Flag0                                            */
            __IM uint32_t ILGLERR  : 1; /*!< [4..4] Illegal Command Error Flag                                         */
            __IM uint32_t EILGLERR : 1; /*!< [5..5] Extra Area Illegal Command Error Flag                              */
            uint32_t               : 26;
        } FSTATR00_b;
    };

    union
    {
        __IM uint32_t FSTATR1;         /*!< (@ 0x0000012C) Flash Status Register1                                     */

        struct
        {
            uint32_t            : 1;
            __IM uint32_t DRRDY : 1;   /*!< [1..1] Data read request                                                  */
            uint32_t            : 4;
            __IM uint32_t FRDY  : 1;   /*!< [6..6] End status signal of a sequencer                                   */
            __IM uint32_t EXRDY : 1;   /*!< [7..7] End status signal of a Extra programming sequencer                 */
            uint32_t            : 24;
        } FSTATR1_b;
    };

    union
    {
        __IOM uint32_t FWBL0;          /*!< (@ 0x00000130) Flash Write Buffer Register L0                             */

        struct
        {
            __IOM uint32_t WDATA : 16; /*!< [15..0] Program data of the program command                               */
            uint32_t             : 16;
        } FWBL0_b;
    };
    __IM uint32_t RESERVED15;

    union
    {
        __IOM uint32_t FWBH0;          /*!< (@ 0x00000138) Flash Write Buffer Register H0                             */

        struct
        {
            __IOM uint32_t WDATA : 16; /*!< [15..0] Program data of the program command                               */
            uint32_t             : 16;
        } FWBH0_b;
    };

    union
    {
        __IM uint32_t FSTATR01;        /*!< (@ 0x0000013C) Flash Status Register01                                    */

        struct
        {
            __IM uint32_t ERERR1  : 1; /*!< [0..0] Erase Error Flag1                                                  */
            __IM uint32_t PRGERR1 : 1; /*!< [1..1] Program Error Flag1                                                */
            uint32_t              : 1;
            __IM uint32_t BCERR1  : 1; /*!< [3..3] Blank Check Error Flag1                                            */
            uint32_t              : 28;
        } FSTATR01_b;
    };

    union
    {
        __IOM uint32_t FWBL1;               /*!< (@ 0x00000140) Flash Write Buffer Register L1                             */

        struct
        {
            __IOM uint32_t WDATA47_32 : 16; /*!< [15..0] Program data of the program command                               */
            uint32_t                  : 16;
        } FWBL1_b;
    };

    union
    {
        __IOM uint32_t FWBH1;               /*!< (@ 0x00000144) Flash Write Buffer Register H1                             */

        struct
        {
            __IOM uint32_t WDATA63_48 : 16; /*!< [15..0] Program data of the program command                               */
            uint32_t                  : 16;
        } FWBH1_b;
    };

    union
    {
        __IM uint32_t FRBL1;               /*!< (@ 0x00000148) Flash Read Buffer Register L1                              */

        struct
        {
            __IM uint32_t RDATA47_32 : 16; /*!< [15..0] Read data of the consecutive read command                         */
            uint32_t                 : 16;
        } FRBL1_b;
    };

    union
    {
        __IM uint32_t FRBH1;               /*!< (@ 0x0000014C) Flash Read Buffer Register H1                              */

        struct
        {
            __IM uint32_t RDATA63_48 : 16; /*!< [15..0] Read data of the consecutive read command                         */
            uint32_t                 : 16;
        } FRBH1_b;
    };
    __IM uint32_t RESERVED16[12];

    union
    {
        __OM uint32_t FPR;             /*!< (@ 0x00000180) Protection Unlock Register                                 */

        struct
        {
            __OM uint32_t FPR : 8;     /*!< [7..0] Protection Unlock Register                                         */
            uint32_t          : 24;
        } FPR_b;
    };

    union
    {
        __IM uint32_t FPSR;            /*!< (@ 0x00000184) Protection Unlock Status Register                          */

        struct
        {
            __IM uint32_t PERR : 1;    /*!< [0..0] Protect Error Flag                                                 */
            uint32_t           : 31;
        } FPSR_b;
    };

    union
    {
        __IM uint32_t FRBL0;           /*!< (@ 0x00000188) Flash Read Buffer Register L0                              */

        struct
        {
            __IM uint32_t RDATA : 16;  /*!< [15..0] Read data of the consecutive read command                         */
            uint32_t            : 16;
        } FRBL0_b;
    };
    __IM uint32_t RESERVED17;

    union
    {
        __IM uint32_t FRBH0;           /*!< (@ 0x00000190) Flash Read Buffer Register H0                              */

        struct
        {
            __IM uint32_t RDATA : 16;  /*!< [15..0] Read data of the consecutive read command                         */
            uint32_t            : 16;
        } FRBH0_b;
    };
    __IM uint32_t RESERVED18[11];

    union
    {
        __IM uint32_t FSCMR;           /*!< (@ 0x000001C0) Flash Start-Up Setting Monitor Register                    */

        struct
        {
            uint32_t            : 8;
            __IM uint32_t SASMF : 1;   /*!< [8..8] Start-up Area Setting Monitor Flag                                 */
            uint32_t            : 5;
            __IM uint32_t FSPR  : 1;   /*!< [14..14] Access Window Protection Flag                                    */
            uint32_t            : 17;
        } FSCMR_b;
    };
    __IM uint32_t RESERVED19;

    union
    {
        __IM uint32_t FAWSMR;          /*!< (@ 0x000001C8) Flash Access Window Start Address Monitor Register         */

        struct
        {
            __IM uint32_t FAWS : 12;   /*!< [11..0] Flash Access Window Start Address                                 */
            uint32_t           : 20;
        } FAWSMR_b;
    };
    __IM uint32_t RESERVED20;

    union
    {
        __IM uint32_t FAWEMR;          /*!< (@ 0x000001D0) Flash Access Window End Address Monitor Register           */

        struct
        {
            __IM uint32_t FAWE : 12;   /*!< [11..0] Flash Access Window End Address                                   */
            uint32_t           : 20;
        } FAWEMR_b;
    };
    __IM uint32_t RESERVED21;

    union
    {
        __IOM uint32_t FISR;           /*!< (@ 0x000001D8) Flash Initial Setting Register                             */

        struct
        {
            __IOM uint32_t PCKA : 6;   /*!< [5..0] Peripheral Clock Notification                                      */
            __IOM uint32_t SAS  : 2;   /*!< [7..6] Temporary boot swap mode                                           */
            uint32_t            : 24;
        } FISR_b;
    };

    union
    {
        __IOM uint32_t FEXCR;          /*!< (@ 0x000001DC) Flash Extra Area Control Register                          */

        struct
        {
            __IOM uint32_t CMD  : 3;   /*!< [2..0] Processing Start)                                                  */
            uint32_t            : 4;
            __IOM uint32_t OPST : 1;   /*!< [7..7] Software Command Setting                                           */
            uint32_t            : 24;
        } FEXCR_b;
    };

    union
    {
        __IM uint32_t FEAML;           /*!< (@ 0x000001E0) Flash Error Address Monitor Register L                     */

        struct
        {
            __IM uint32_t FEAM : 16;   /*!< [15..0] Flash Error Address Monitor Register                              */
            uint32_t           : 16;
        } FEAML_b;
    };
    __IM uint32_t RESERVED22;

    union
    {
        __IM uint32_t FEAMH;           /*!< (@ 0x000001E8) Flash Error Address Monitor Register H                     */

        struct
        {
            __IM uint32_t FEAM : 16;   /*!< [15..0] Flash Error Address Monitor Register                              */
            uint32_t           : 16;
        } FEAMH_b;
    };
    __IM uint32_t RESERVED23;

    union
    {
        __IM uint32_t FSTATR2;           /*!< (@ 0x000001F0) Flash Status Register2                                     */

        struct
        {
            __IM uint32_t  ERERR    : 1; /*!< [0..0] Erase Error Flag                                                   */
            __IM uint32_t  PRGERR1  : 1; /*!< [1..1] Program Error Flag                                                 */
            __IOM uint32_t PRGERR01 : 1; /*!< [2..2] Program Error Flag 01                                              */
            __IM uint32_t  BCERR    : 1; /*!< [3..3] Blank Check Error Flag                                             */
            __IM uint32_t  ILGLERR  : 1; /*!< [4..4] Illegal Command Error Flag                                         */
            __IM uint32_t  EILGLERR : 1; /*!< [5..5] Extra Area Illegal Command Error Flag                              */
            uint32_t                : 26;
        } FSTATR2_b;
    };
    __IM uint32_t RESERVED24[3];

    union
    {
        __IOM uint8_t HIOTRM;          /*!< (@ 0x00000200) High-speed On-chip Oscillator Trimming Register            */

        struct
        {
            __IOM uint8_t HIOTRM : 6;  /*!< [5..0] HOCO User Trimming                                                 */
            uint8_t              : 2;
        } HIOTRM_b;
    };
    __IM uint8_t  RESERVED25;
    __IM uint16_t RESERVED26;
    __IM uint32_t RESERVED27;
    __IM uint16_t RESERVED28;

    union
    {
        __IOM uint8_t FLMODE;          /*!< (@ 0x0000020A) Flash Operating Mode Control Register                      */

        struct
        {
            uint8_t            : 6;
            __IOM uint8_t MODE : 2;    /*!< [7..6] Operating Mode Select                                              */
        } FLMODE_b;
    };

    union
    {
        __IOM uint8_t FLMWRP;          /*!< (@ 0x0000020B) Flash Operating Mode Protect Register                      */

        struct
        {
            __IOM uint8_t FLMWEN : 1;  /*!< [0..0] Control of Flash Operation Mode Select Register                    */
            uint8_t              : 7;
        } FLMWRP_b;
    };
    __IM uint32_t  RESERVED29[3];
    __IM uint16_t  RESERVED30;
    __IOM uint16_t FENTRYR_MF4;        /*!< (@ 0x0000021A) Flash P/E Mode Entry Register for MF4                      */
    __IM uint32_t  RESERVED31[85];

    union
    {
        __IOM uint32_t FCTLFR;          /*!< (@ 0x00000370) Flash Control Flag Register                                */

        struct
        {
            __IOM uint32_t BANKSWP : 3; /*!< [2..0] Bank Swap Setting                                                  */
            uint32_t               : 29;
        } FCTLFR_b;
    };
    __IM uint32_t  RESERVED32[3855];
    __IM uint16_t  RESERVED33;
    __IOM uint16_t FENTRYR;            /*!< (@ 0x00003FB2) Flash P/E Mode Entry Register                              */
    __IM uint32_t  RESERVED34[3];
    __IOM uint8_t  FLWAITR;            /*!< (@ 0x00003FC0) Flash Wait Cycle Register                                  */
    __IM uint8_t   RESERVED35;
    __IM uint16_t  RESERVED36;

    union
    {
        __IOM uint8_t FLDWAITR;         /*!< (@ 0x00003FC4) Memory Wait Cycle Control Register for Data Flash          */

        struct
        {
            __IOM uint8_t FLDWAIT1 : 1; /*!< [0..0] Memory Wait Cycle Select for Data Flash                            */
            uint8_t                : 7;
        } FLDWAITR_b;
    };
    __IM uint8_t  RESERVED37;
    __IM uint16_t RESERVED38;
    __IOM uint8_t PFBER;               /*!< (@ 0x00003FC8) Prefetch Buffer Enable Register                            */
    __IM uint8_t  RESERVED39;
    __IM uint16_t RESERVED40;
    __IM uint32_t RESERVED41;

    union
    {
        __IOM uint16_t FBKPGCR;        /*!< (@ 0x00003FD0) Flash Bank Program Control Register                        */

        struct
        {
            __IOM uint16_t BKPGEN : 1; /*!< [0..0] Bank Programming Setting Enable                                    */
            uint16_t              : 7;
            __OM uint16_t FEKEY   : 8; /*!< [15..8] Key Code                                                          */
        } FBKPGCR_b;
    };
    __IM uint16_t RESERVED42;

    union
    {
        __IOM uint16_t FBKSWCR;          /*!< (@ 0x00003FD4) Flash Bank Swap Control Register                           */

        struct
        {
            __IOM uint16_t BKSWUPEN : 1; /*!< [0..0] Bank Swap Update Enable                                            */
            uint16_t                : 7;
            __OM uint16_t FEKEY     : 8; /*!< [15..8] Key Code                                                          */
        } FBKSWCR_b;
    };
    __IM uint16_t RESERVED43;
} R_FACI_LP_Type;                        /*!< Size = 16344 (0x3fd8)                                                     */

//
// R_ICU
//
// line 2190
//

typedef struct /*!< (@ 0x40006000) R_ICU Structure */
{
  union {
    __IOM uint8_t IRQCR[16]; /*!< (@ 0x00000000) IRQ Control Register [0..15] */

    struct {
      __IOM uint8_t IRQMD : 2; /*!< [1..0] IRQ Detection Sense Select */
      uint8_t : 2;
      __IOM uint8_t FCLKSEL
          : 2; /*!< [5..4] IRQ Digital Filter Sampling Clock Select */
      uint8_t : 1;
      __IOM uint8_t FLTEN : 1; /*!< [7..7] IRQ Digital Filter Enable */
    } IRQCR_b[16];
  };
  __IM uint32_t RESERVED[60];

  union {
    __IOM uint8_t
        NMICR; /*!< (@ 0x00000100) NMI Pin Interrupt Control Register */

    struct {
      __IOM uint8_t NMIMD : 1; /*!< [0..0] NMI Detection Set */
      uint8_t : 3;
      __IOM uint8_t NFCLKSEL
          : 2; /*!< [5..4] NMI Digital Filter Sampling Clock Select */
      uint8_t : 1;
      __IOM uint8_t NFLTEN : 1; /*!< [7..7] NMI Digital Filter Enable */
    } NMICR_b;
  };
  __IM uint8_t RESERVED1;
  __IM uint16_t RESERVED2;
  __IM uint32_t RESERVED3[7];

  union {
    __IOM uint16_t
        NMIER; /*!< (@ 0x00000120) Non-Maskable Interrupt Enable Register */

    struct {
      __IOM uint16_t IWDTEN
          : 1; /*!< [0..0] IWDT Underflow/Refresh Error Interrupt Enable */
      __IOM uint16_t WDTEN
          : 1; /*!< [1..1] WDT Underflow/Refresh Error Interrupt Enable */
      __IOM uint16_t LVD1EN
          : 1; /*!< [2..2] Voltage-Monitoring 1 Interrupt Enable */
      __IOM uint16_t LVD2EN
          : 1; /*!< [3..3] Voltage-Monitoring 2 Interrupt Enable */
      __IOM uint16_t VBATTEN : 1; /*!< [4..4] VBATT monitor Interrupt Enable */
      uint16_t : 1;
      __IOM uint16_t OSTEN
          : 1; /*!< [6..6] Oscillation Stop Detection Interrupt Enable */
      __IOM uint16_t NMIEN : 1; /*!< [7..7] NMI Pin Interrupt Enable */
      __IOM uint16_t RPEEN : 1; /*!< [8..8] RAM Parity Error Interrupt Enable */
      __IOM uint16_t RECCEN : 1; /*!< [9..9] RAM ECC Error Interrupt Enable */
      __IOM uint16_t BUSSEN
          : 1; /*!< [10..10] MPU Bus Slave Error Interrupt Enable */
      __IOM uint16_t BUSMEN
          : 1; /*!< [11..11] MPU Bus Master Error Interrupt Enable */
      __IOM uint16_t SPEEN
          : 1; /*!< [12..12] CPU Stack pointer monitor Interrupt Enable */
      __IOM uint16_t TZFEN : 1; /*!< [13..13] TZFEN */
      uint16_t : 1;
      __IOM uint16_t CPEEN : 1; /*!< [15..15] CPEEN */
    } NMIER_b;
  };
  __IM uint16_t RESERVED4;
  __IM uint32_t RESERVED5[3];

  union {
    __IOM uint16_t NMICLR; /*!< (@ 0x00000130) Non-Maskable Interrupt Status
                              Clear Register               */

    struct {
      __OM uint16_t IWDTCLR : 1;  /*!< [0..0] IWDT Clear  */
      __OM uint16_t WDTCLR : 1;   /*!< [1..1] WDT Clear   */
      __OM uint16_t LVD1CLR : 1;  /*!< [2..2] LVD1 Clear  */
      __OM uint16_t LVD2CLR : 1;  /*!< [3..3] LVD2 Clear  */
      __OM uint16_t VBATTCLR : 1; /*!< [4..4] VBATT Clear */
      uint16_t : 1;
      __OM uint16_t OSTCLR : 1;  /*!< [6..6] OST Clear  */
      __OM uint16_t NMICLR : 1;  /*!< [7..7] NMI Clear  */
      __OM uint16_t RPECLR : 1;  /*!< [8..8] SRAM Parity Error Clear  */
      __OM uint16_t RECCCLR : 1; /*!< [9..9] SRAM ECC Error Clear */
      __OM uint16_t BUSSCLR : 1; /*!< [10..10] Bus Slave Error Clear */
      __OM uint16_t BUSMCLR : 1; /*!< [11..11] Bus Master Error Clear */
      __OM uint16_t SPECLR
          : 1; /*!< [12..12] CPU Stack Pointer Monitor Interrupt Clear */
      __IOM uint16_t TZFCLR : 1; /*!< [13..13] TZFCLR */
      uint16_t : 1;
      __IOM uint16_t CPECLR : 1; /*!< [15..15] CPECLR */
    } NMICLR_b;
  };
  __IM uint16_t RESERVED6;
  __IM uint32_t RESERVED7[3];

  union {
    __IM uint16_t
        NMISR; /*!< (@ 0x00000140) Non-Maskable Interrupt Status Register */

    struct {
      __IM uint16_t IWDTST
          : 1; /*!< [0..0] IWDT Underflow/Refresh Error Status Flag */
      __IM uint16_t WDTST
          : 1; /*!< [1..1] WDT Underflow/Refresh Error Status Flag */
      __IM uint16_t LVD1ST
          : 1; /*!< [2..2] Voltage-Monitoring 1 Interrupt Status Flag */
      __IM uint16_t LVD2ST
          : 1; /*!< [3..3] Voltage-Monitoring 2 Interrupt Status Flag */
      __IM uint16_t VBATTST
          : 1; /*!< [4..4] VBATT monitor Interrupt Status Flag */
      uint16_t : 1;
      __IM uint16_t OSTST
          : 1; /*!< [6..6] Oscillation Stop Detection Interrupt Status Flag */
      __IM uint16_t NMIST : 1; /*!< [7..7] NMI Status Flag */
      __IM uint16_t RPEST
          : 1; /*!< [8..8] RAM Parity Error Interrupt Status Flag */
      __IM uint16_t RECCST
          : 1; /*!< [9..9] RAM ECC Error Interrupt Status Flag */
      __IM uint16_t BUSSST
          : 1; /*!< [10..10] MPU Bus Slave Error Interrupt Status Flag */
      __IM uint16_t BUSMST
          : 1; /*!< [11..11] MPU Bus Master Error Interrupt Status Flag */
      __IM uint16_t SPEST
          : 1; /*!< [12..12] CPU Stack pointer monitor Interrupt Status Flag */
      __IM uint16_t TZFST : 1; /*!< [13..13] TZFST */
      uint16_t : 1;
      __IM uint16_t CPEST : 1; /*!< [15..15] CPEST */
    } NMISR_b;
  };
  __IM uint16_t RESERVED8;
  __IM uint32_t RESERVED9[111];

  union {
    __IM uint32_t
        DTCENST[2]; /*!< (@ 0x00000300) DTC Enable Status Register [0..1] */

    struct {
      __IM uint32_t ST0 : 1; /*!< [0..0] DTC Enable Status by Event Number i */
      __IM uint32_t ST1 : 1; /*!< [1..1] DTC Enable Status by Event Number i */
      __IM uint32_t ST2 : 1; /*!< [2..2] DTC Enable Status by Event Number i */
      __IM uint32_t ST3 : 1; /*!< [3..3] DTC Enable Status by Event Number i */
      __IM uint32_t ST4 : 1; /*!< [4..4] DTC Enable Status by Event Number i */
      __IM uint32_t ST5 : 1; /*!< [5..5] DTC Enable Status by Event Number i */
      __IM uint32_t ST6 : 1; /*!< [6..6] DTC Enable Status by Event Number i */
      __IM uint32_t ST7 : 1; /*!< [7..7] DTC Enable Status by Event Number i */
      __IM uint32_t ST8 : 1; /*!< [8..8] DTC Enable Status by Event Number i */
      __IM uint32_t ST9 : 1; /*!< [9..9] DTC Enable Status by Event Number i */
      __IM uint32_t ST10
          : 1; /*!< [10..10] DTC Enable Status by Event Number i */
      __IM uint32_t ST11
          : 1; /*!< [11..11] DTC Enable Status by Event Number i */
      __IM uint32_t ST12
          : 1; /*!< [12..12] DTC Enable Status by Event Number i */
      __IM uint32_t ST13
          : 1; /*!< [13..13] DTC Enable Status by Event Number i */
      __IM uint32_t ST14
          : 1; /*!< [14..14] DTC Enable Status by Event Number i */
      __IM uint32_t ST15
          : 1; /*!< [15..15] DTC Enable Status by Event Number i */
      __IM uint32_t ST16
          : 1; /*!< [16..16] DTC Enable Status by Event Number i */
      __IM uint32_t ST17
          : 1; /*!< [17..17] DTC Enable Status by Event Number i */
      __IM uint32_t ST18
          : 1; /*!< [18..18] DTC Enable Status by Event Number i */
      __IM uint32_t ST19
          : 1; /*!< [19..19] DTC Enable Status by Event Number i */
      __IM uint32_t ST20
          : 1; /*!< [20..20] DTC Enable Status by Event Number i */
      __IM uint32_t ST21
          : 1; /*!< [21..21] DTC Enable Status by Event Number i */
      __IM uint32_t ST22
          : 1; /*!< [22..22] DTC Enable Status by Event Number i */
      __IM uint32_t ST23
          : 1; /*!< [23..23] DTC Enable Status by Event Number i */
      __IM uint32_t ST24
          : 1; /*!< [24..24] DTC Enable Status by Event Number i */
      __IM uint32_t ST25
          : 1; /*!< [25..25] DTC Enable Status by Event Number i */
      __IM uint32_t ST26
          : 1; /*!< [26..26] DTC Enable Status by Event Number i */
      __IM uint32_t ST27
          : 1; /*!< [27..27] DTC Enable Status by Event Number i */
      __IM uint32_t ST28
          : 1; /*!< [28..28] DTC Enable Status by Event Number i */
      __IM uint32_t ST29
          : 1; /*!< [29..29] DTC Enable Status by Event Number i */
      __IM uint32_t ST30
          : 1; /*!< [30..30] DTC Enable Status by Event Number i */
      __IM uint32_t ST31
          : 1; /*!< [31..31] DTC Enable Status by Event Number i */
    } DTCENST_b[2];
  };
  __IM uint32_t RESERVED10[2];

  union {
    __IOM uint32_t
        DTCENSET[2]; /*!< (@ 0x00000310) DTC Enable Set Register [0..1] */

    struct {
      __IOM uint32_t SET0 : 1; /*!< [0..0] DTC Enable Set by Event Number i */
      __IOM uint32_t SET1 : 1; /*!< [1..1] DTC Enable Set by Event Number i */
      __IOM uint32_t SET2 : 1; /*!< [2..2] DTC Enable Set by Event Number i */
      __IOM uint32_t SET3 : 1; /*!< [3..3] DTC Enable Set by Event Number i */
      __IOM uint32_t SET4 : 1; /*!< [4..4] DTC Enable Set by Event Number i */
      __IOM uint32_t SET5 : 1; /*!< [5..5] DTC Enable Set by Event Number i */
      __IOM uint32_t SET6 : 1; /*!< [6..6] DTC Enable Set by Event Number i */
      __IOM uint32_t SET7 : 1; /*!< [7..7] DTC Enable Set by Event Number i */
      __IOM uint32_t SET8 : 1; /*!< [8..8] DTC Enable Set by Event Number i */
      __IOM uint32_t SET9 : 1; /*!< [9..9] DTC Enable Set by Event Number i */
      __IOM uint32_t SET10
          : 1; /*!< [10..10] DTC Enable Set by Event Number i */
      __IOM uint32_t SET11
          : 1; /*!< [11..11] DTC Enable Set by Event Number i */
      __IOM uint32_t SET12
          : 1; /*!< [12..12] DTC Enable Set by Event Number i */
      __IOM uint32_t SET13
          : 1; /*!< [13..13] DTC Enable Set by Event Number i */
      __IOM uint32_t SET14
          : 1; /*!< [14..14] DTC Enable Set by Event Number i */
      __IOM uint32_t SET15
          : 1; /*!< [15..15] DTC Enable Set by Event Number i */
      __IOM uint32_t SET16
          : 1; /*!< [16..16] DTC Enable Set by Event Number i */
      __IOM uint32_t SET17
          : 1; /*!< [17..17] DTC Enable Set by Event Number i */
      __IOM uint32_t SET18
          : 1; /*!< [18..18] DTC Enable Set by Event Number i */
      __IOM uint32_t SET19
          : 1; /*!< [19..19] DTC Enable Set by Event Number i */
      __IOM uint32_t SET20
          : 1; /*!< [20..20] DTC Enable Set by Event Number i */
      __IOM uint32_t SET21
          : 1; /*!< [21..21] DTC Enable Set by Event Number i */
      __IOM uint32_t SET22
          : 1; /*!< [22..22] DTC Enable Set by Event Number i */
      __IOM uint32_t SET23
          : 1; /*!< [23..23] DTC Enable Set by Event Number i */
      __IOM uint32_t SET24
          : 1; /*!< [24..24] DTC Enable Set by Event Number i */
      __IOM uint32_t SET25
          : 1; /*!< [25..25] DTC Enable Set by Event Number i */
      __IOM uint32_t SET26
          : 1; /*!< [26..26] DTC Enable Set by Event Number i */
      __IOM uint32_t SET27
          : 1; /*!< [27..27] DTC Enable Set by Event Number i */
      __IOM uint32_t SET28
          : 1; /*!< [28..28] DTC Enable Set by Event Number i */
      __IOM uint32_t SET29
          : 1; /*!< [29..29] DTC Enable Set by Event Number i */
      __IOM uint32_t SET30
          : 1; /*!< [30..30] DTC Enable Set by Event Number i */
      __IOM uint32_t SET31
          : 1; /*!< [31..31] DTC Enable Set by Event Number i */
    } DTCENSET_b[2];
  };
  __IM uint32_t RESERVED11[2];

  union {
    __IOM uint32_t
        DTCENCLR[2]; /*!< (@ 0x00000320) DTC Enable Clear Register [0..1] */

    struct {
      __IOM uint32_t CLR0 : 1; /*!< [0..0] DTC Enable Clear by Event Number i */
      __IOM uint32_t CLR1 : 1; /*!< [1..1] DTC Enable Clear by Event Number i */
      __IOM uint32_t CLR2 : 1; /*!< [2..2] DTC Enable Clear by Event Number i */
      __IOM uint32_t CLR3 : 1; /*!< [3..3] DTC Enable Clear by Event Number i */
      __IOM uint32_t CLR4 : 1; /*!< [4..4] DTC Enable Clear by Event Number i */
      __IOM uint32_t CLR5 : 1; /*!< [5..5] DTC Enable Clear by Event Number i */
      __IOM uint32_t CLR6 : 1; /*!< [6..6] DTC Enable Clear by Event Number i */
      __IOM uint32_t CLR7 : 1; /*!< [7..7] DTC Enable Clear by Event Number i */
      __IOM uint32_t CLR8 : 1; /*!< [8..8] DTC Enable Clear by Event Number i */
      __IOM uint32_t CLR9 : 1; /*!< [9..9] DTC Enable Clear by Event Number i */
      __IOM uint32_t CLR10
          : 1; /*!< [10..10] DTC Enable Clear by Event Number i */
      __IOM uint32_t CLR11
          : 1; /*!< [11..11] DTC Enable Clear by Event Number i */
      __IOM uint32_t CLR12
          : 1; /*!< [12..12] DTC Enable Clear by Event Number i */
      __IOM uint32_t CLR13
          : 1; /*!< [13..13] DTC Enable Clear by Event Number i */
      __IOM uint32_t CLR14
          : 1; /*!< [14..14] DTC Enable Clear by Event Number i */
      __IOM uint32_t CLR15
          : 1; /*!< [15..15] DTC Enable Clear by Event Number i */
      __IOM uint32_t CLR16
          : 1; /*!< [16..16] DTC Enable Clear by Event Number i */
      __IOM uint32_t CLR17
          : 1; /*!< [17..17] DTC Enable Clear by Event Number i */
      __IOM uint32_t CLR18
          : 1; /*!< [18..18] DTC Enable Clear by Event Number i */
      __IOM uint32_t CLR19
          : 1; /*!< [19..19] DTC Enable Clear by Event Number i */
      __IOM uint32_t CLR20
          : 1; /*!< [20..20] DTC Enable Clear by Event Number i */
      __IOM uint32_t CLR21
          : 1; /*!< [21..21] DTC Enable Clear by Event Number i */
      __IOM uint32_t CLR22
          : 1; /*!< [22..22] DTC Enable Clear by Event Number i */
      __IOM uint32_t CLR23
          : 1; /*!< [23..23] DTC Enable Clear by Event Number i */
      __IOM uint32_t CLR24
          : 1; /*!< [24..24] DTC Enable Clear by Event Number i */
      __IOM uint32_t CLR25
          : 1; /*!< [25..25] DTC Enable Clear by Event Number i */
      __IOM uint32_t CLR26
          : 1; /*!< [26..26] DTC Enable Clear by Event Number i */
      __IOM uint32_t CLR27
          : 1; /*!< [27..27] DTC Enable Clear by Event Number i */
      __IOM uint32_t CLR28
          : 1; /*!< [28..28] DTC Enable Clear by Event Number i */
      __IOM uint32_t CLR29
          : 1; /*!< [29..29] DTC Enable Clear by Event Number i */
      __IOM uint32_t CLR30
          : 1; /*!< [30..30] DTC Enable Clear by Event Number i */
      __IOM uint32_t CLR31
          : 1; /*!< [31..31] DTC Enable Clear by Event Number i */
    } DTCENCLR_b[2];
  };
  __IM uint32_t RESERVED12[2];

  union {
    __IM uint32_t INTFLAG[2]; /*!< (@ 0x00000330) Interrupt Request Flag Monitor
                                 Register [0..1]             */

    struct {
      __IM uint32_t IF0 : 1;  /*!< [0..0] Interrupt Request Flag Monitor  */
      __IM uint32_t IF1 : 1;  /*!< [1..1] Interrupt Request Flag Monitor  */
      __IM uint32_t IF2 : 1;  /*!< [2..2] Interrupt Request Flag Monitor  */
      __IM uint32_t IF3 : 1;  /*!< [3..3] Interrupt Request Flag Monitor  */
      __IM uint32_t IF4 : 1;  /*!< [4..4] Interrupt Request Flag Monitor  */
      __IM uint32_t IF5 : 1;  /*!< [5..5] Interrupt Request Flag Monitor  */
      __IM uint32_t IF6 : 1;  /*!< [6..6] Interrupt Request Flag Monitor  */
      __IM uint32_t IF7 : 1;  /*!< [7..7] Interrupt Request Flag Monitor  */
      __IM uint32_t IF8 : 1;  /*!< [8..8] Interrupt Request Flag Monitor  */
      __IM uint32_t IF9 : 1;  /*!< [9..9] Interrupt Request Flag Monitor  */
      __IM uint32_t IF10 : 1; /*!< [10..10] Interrupt Request Flag Monitor */
      __IM uint32_t IF11 : 1; /*!< [11..11] Interrupt Request Flag Monitor */
      __IM uint32_t IF12 : 1; /*!< [12..12] Interrupt Request Flag Monitor */
      __IM uint32_t IF13 : 1; /*!< [13..13] Interrupt Request Flag Monitor */
      __IM uint32_t IF14 : 1; /*!< [14..14] Interrupt Request Flag Monitor */
      __IM uint32_t IF15 : 1; /*!< [15..15] Interrupt Request Flag Monitor */
      __IM uint32_t IF16 : 1; /*!< [16..16] Interrupt Request Flag Monitor */
      __IM uint32_t IF17 : 1; /*!< [17..17] Interrupt Request Flag Monitor */
      __IM uint32_t IF18 : 1; /*!< [18..18] Interrupt Request Flag Monitor */
      __IM uint32_t IF19 : 1; /*!< [19..19] Interrupt Request Flag Monitor */
      __IM uint32_t IF20 : 1; /*!< [20..20] Interrupt Request Flag Monitor */
      __IM uint32_t IF21 : 1; /*!< [21..21] Interrupt Request Flag Monitor */
      __IM uint32_t IF22 : 1; /*!< [22..22] Interrupt Request Flag Monitor */
      __IM uint32_t IF23 : 1; /*!< [23..23] Interrupt Request Flag Monitor */
      __IM uint32_t IF24 : 1; /*!< [24..24] Interrupt Request Flag Monitor */
      __IM uint32_t IF25 : 1; /*!< [25..25] Interrupt Request Flag Monitor */
      __IM uint32_t IF26 : 1; /*!< [26..26] Interrupt Request Flag Monitor */
      __IM uint32_t IF27 : 1; /*!< [27..27] Interrupt Request Flag Monitor */
      __IM uint32_t IF28 : 1; /*!< [28..28] Interrupt Request Flag Monitor */
      __IM uint32_t IF29 : 1; /*!< [29..29] Interrupt Request Flag Monitor */
      __IM uint32_t IF30 : 1; /*!< [30..30] Interrupt Request Flag Monitor */
      __IM uint32_t IF31 : 1; /*!< [31..31] Interrupt Request Flag Monitor */
    } INTFLAG_b[2];
  };
  __IM uint32_t RESERVED13[2];

  union {
    __IOM uint32_t SBYEDCR0; /*!< (@ 0x00000340) Software Standby/Snooze End
                              * Control Register
                              *                  0 */

    struct {
      __IOM uint32_t IWDTED : 1; /*!< [0..0] IWDT Interrupt Software
                                    Standby/Snooze Mode Returns Enable */
      __IOM uint32_t LVD1ED : 1; /*!< [1..1] LVD1 Interrupt Software
                                    Standby/Snooze Mode Returns Enable */
      __IOM uint32_t IRQ0ED : 1; /*!< [2..2] IRQ Interrupt Software
                                    Standby/Snooze Mode Returns Enable */
      __IOM uint32_t IRQ1ED : 1; /*!< [3..3] IRQ Interrupt Software
                                    Standby/Snooze Mode Returns Enable */
      __IOM uint32_t IRQ2ED : 1; /*!< [4..4] IRQ Interrupt Software
                                    Standby/Snooze Mode Returns Enable */
      __IOM uint32_t IRQ3ED : 1; /*!< [5..5] IRQ Interrupt Software
                                    Standby/Snooze Mode Returns Enable */
      __IOM uint32_t IRQ4ED : 1; /*!< [6..6] IRQ Interrupt Software
                                    Standby/Snooze Mode Returns Enable */
      __IOM uint32_t IRQ5ED : 1; /*!< [7..7] IRQ Interrupt Software
                                    Standby/Snooze Mode Returns Enable */
      __IOM uint32_t IRQ6ED : 1; /*!< [8..8] IRQ Interrupt Software
                                    Standby/Snooze Mode Returns Enable */
      __IOM uint32_t IRQ7ED : 1; /*!< [9..9] IRQ Interrupt Software
                                    Standby/Snooze Mode Returns Enable */
      __IOM uint32_t DTCED : 1;  /*!< [10..10] DTC Transfer Complete Interrupt
                                  * Snooze Mode Returns  Enable  */
      uint32_t : 7;
      __IOM uint32_t SPI00RXED
          : 1; /*!< [18..18] SPI00 Transfer End or Buffer Empty Interrupt Snooze
                *   Mode Returns Enable */
      uint32_t : 1;
      __IOM uint32_t UART0ERRED
          : 1; /*!< [20..20] UART0 Reception Communication Error Occurrence
                * Interrupt Snooze Mode Returns Enable */
      uint32_t : 5;
      __IOM uint32_t IICA0ED
          : 1; /*!< [26..26] IICA0 Address Match Interrupt Software
                * Standby/Snooze Mode Returns Enable */
      __IOM uint32_t UART0RXED : 1; /*!< [27..27] UART0 Reception Transfer End
                                     * Interrupt Snooze Mode Returns Enable */
      uint32_t : 3;
      __IOM uint32_t ADC12ED : 1; /*!< [31..31] End of A/D Conversion Interrupt
                                   * Snooze Mode Returns Enable */
    } SBYEDCR0_b;
  };

  union {
    __IOM uint32_t SBYEDCR1; /*!< (@ 0x00000344) Software Standby/Snooze End
                              * Control Register
                              *                  1 */

    struct {
      __IOM uint32_t RTCED : 1; /*!< [0..0] RTC Interrupt Software
                                   Standby/Snooze Mode Returns Enable */
      __IOM uint32_t ITLED
          : 1; /*!< [1..1] Interval Signal of 32-bit Interval Timer Interrupt
                * Software Standby/Snooze Mode Returns Enable */
      uint32_t : 5;
      __IOM uint32_t URE0ED
          : 1; /*!< [7..7] UARTA0 Reception Communication Error Interrupt
                * Software Standby/Snooze Mode Returns Enable */
      __IOM uint32_t UT0ED
          : 1; /*!< [8..8] UARTA0 Transmission Transfer End or Buffer Empty
                * Interrupt Software Standby/Snooze Mode Returns Enable */
      __IOM uint32_t UR0ED
          : 1; /*!< [9..9] UARTA0 Reception Transfer End Interrupt Software
                * Standby/Snooze Mode Returns Enable */
      __IOM uint32_t IICA1ED
          : 1; /*!< [10..10] IICA1 Address Match Interrupt Software
                * Standby/Snooze Mode Returns Enable */
      __IOM uint32_t URE1ED
          : 1; /*!< [11..11] UARTA1 Reception Communication Error Interrupt
                * Software Standby/Snooze Mode Returns Enable */
      __IOM uint32_t UT1ED
          : 1; /*!< [12..12] UARTA1 Transmission Transfer End or Buffer Empty
                * Interrupt Software Standby/Snooze Mode Returns Enable */
      __IOM uint32_t UR1ED
          : 1; /*!< [13..13] UARTA1 Reception Transfer End Interrupt Software
                * Standby/Snooze Mode Returns Enable */
      uint32_t : 2;
      __IOM uint32_t CTSUED : 1; /*!< [16..16] CTSU Measurement End Interrupt
                                  * Snooze Mode Returns Enable */
      uint32_t : 15;
    } SBYEDCR1_b;
  };
} R_ICU_Type; /*!< Size = 840 (0x348) */

//  line 2217  R_MSTP Structure

typedef struct /*!< (@ 0x40047000) R_MSTP Structure */
{
  union {
    __IOM uint32_t
        MSTPCRB; /*!< (@ 0x00000004) Module Stop Control Register B */

    struct {
      __IOM uint32_t MSTPB0 : 1;  /*!< [0..0] Module stop bit 0. See device
                                     hardware manual for usage.           */
      __IOM uint32_t MSTPB1 : 1;  /*!< [1..1] Module stop bit 1. See device
                                     hardware manual for usage.           */
      __IOM uint32_t MSTPB2 : 1;  /*!< [2..2] Module stop bit 2. See device
                                     hardware manual for usage.           */
      __IOM uint32_t MSTPB3 : 1;  /*!< [3..3] Module stop bit 3. See device
                                     hardware manual for usage.           */
      __IOM uint32_t MSTPB4 : 1;  /*!< [4..4] Module stop bit 4. See device
                                     hardware manual for usage.           */
      __IOM uint32_t MSTPB5 : 1;  /*!< [5..5] Module stop bit 5. See device
                                     hardware manual for usage.           */
      __IOM uint32_t MSTPB6 : 1;  /*!< [6..6] Module stop bit 6. See device
                                     hardware manual for usage.           */
      __IOM uint32_t MSTPB7 : 1;  /*!< [7..7] Module stop bit 7. See device
                                     hardware manual for usage.           */
      __IOM uint32_t MSTPB8 : 1;  /*!< [8..8] Module stop bit 8. See device
                                     hardware manual for usage.           */
      __IOM uint32_t MSTPB9 : 1;  /*!< [9..9] Module stop bit 9. See device
                                     hardware manual for usage.           */
      __IOM uint32_t MSTPB10 : 1; /*!< [10..10] Module stop bit 10. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPB11 : 1; /*!< [11..11] Module stop bit 11. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPB12 : 1; /*!< [12..12] Module stop bit 12. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPB13 : 1; /*!< [13..13] Module stop bit 13. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPB14 : 1; /*!< [14..14] Module stop bit 14. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPB15 : 1; /*!< [15..15] Module stop bit 15. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPB16 : 1; /*!< [16..16] Module stop bit 16. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPB17 : 1; /*!< [17..17] Module stop bit 17. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPB18 : 1; /*!< [18..18] Module stop bit 18. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPB19 : 1; /*!< [19..19] Module stop bit 19. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPB20 : 1; /*!< [20..20] Module stop bit 20. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPB21 : 1; /*!< [21..21] Module stop bit 21. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPB22 : 1; /*!< [22..22] Module stop bit 22. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPB23 : 1; /*!< [23..23] Module stop bit 23. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPB24 : 1; /*!< [24..24] Module stop bit 24. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPB25 : 1; /*!< [25..25] Module stop bit 25. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPB26 : 1; /*!< [26..26] Module stop bit 26. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPB27 : 1; /*!< [27..27] Module stop bit 27. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPB28 : 1; /*!< [28..28] Module stop bit 28. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPB29 : 1; /*!< [29..29] Module stop bit 29. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPB30 : 1; /*!< [30..30] Module stop bit 30. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPB31 : 1; /*!< [31..31] Module stop bit 31. See device
                                   * hardware manual for usage. */
    } MSTPCRB_b;
  };

  union {
    __IOM uint32_t
        MSTPCRC; /*!< (@ 0x00000008) Module Stop Control Register C */

    struct {
      __IOM uint32_t MSTPC0 : 1;  /*!< [0..0] Module stop bit 0. See device
                                     hardware manual for usage.           */
      __IOM uint32_t MSTPC1 : 1;  /*!< [1..1] Module stop bit 1. See device
                                     hardware manual for usage.           */
      __IOM uint32_t MSTPC2 : 1;  /*!< [2..2] Module stop bit 2. See device
                                     hardware manual for usage.           */
      __IOM uint32_t MSTPC3 : 1;  /*!< [3..3] Module stop bit 3. See device
                                     hardware manual for usage.           */
      __IOM uint32_t MSTPC4 : 1;  /*!< [4..4] Module stop bit 4. See device
                                     hardware manual for usage.           */
      __IOM uint32_t MSTPC5 : 1;  /*!< [5..5] Module stop bit 5. See device
                                     hardware manual for usage.           */
      __IOM uint32_t MSTPC6 : 1;  /*!< [6..6] Module stop bit 6. See device
                                     hardware manual for usage.           */
      __IOM uint32_t MSTPC7 : 1;  /*!< [7..7] Module stop bit 7. See device
                                     hardware manual for usage.           */
      __IOM uint32_t MSTPC8 : 1;  /*!< [8..8] Module stop bit 8. See device
                                     hardware manual for usage.           */
      __IOM uint32_t MSTPC9 : 1;  /*!< [9..9] Module stop bit 9. See device
                                     hardware manual for usage.           */
      __IOM uint32_t MSTPC10 : 1; /*!< [10..10] Module stop bit 10. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPC11 : 1; /*!< [11..11] Module stop bit 11. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPC12 : 1; /*!< [12..12] Module stop bit 12. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPC13 : 1; /*!< [13..13] Module stop bit 13. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPC14 : 1; /*!< [14..14] Module stop bit 14. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPC15 : 1; /*!< [15..15] Module stop bit 15. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPC16 : 1; /*!< [16..16] Module stop bit 16. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPC17 : 1; /*!< [17..17] Module stop bit 17. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPC18 : 1; /*!< [18..18] Module stop bit 18. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPC19 : 1; /*!< [19..19] Module stop bit 19. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPC20 : 1; /*!< [20..20] Module stop bit 20. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPC21 : 1; /*!< [21..21] Module stop bit 21. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPC22 : 1; /*!< [22..22] Module stop bit 22. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPC23 : 1; /*!< [23..23] Module stop bit 23. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPC24 : 1; /*!< [24..24] Module stop bit 24. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPC25 : 1; /*!< [25..25] Module stop bit 25. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPC26 : 1; /*!< [26..26] Module stop bit 26. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPC27 : 1; /*!< [27..27] Module stop bit 27. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPC28 : 1; /*!< [28..28] Module stop bit 28. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPC29 : 1; /*!< [29..29] Module stop bit 29. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPC30 : 1; /*!< [30..30] Module stop bit 30. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPC31 : 1; /*!< [31..31] Module stop bit 31. See device
                                   * hardware manual for usage. */
    } MSTPCRC_b;
  };

  union {
    __IOM uint32_t
        MSTPCRD; /*!< (@ 0x0000000C) Module Stop Control Register D */

    struct {
      __IOM uint32_t MSTPD0 : 1;  /*!< [0..0] Module stop bit 0. See device
                                     hardware manual for usage.           */
      __IOM uint32_t MSTPD1 : 1;  /*!< [1..1] Module stop bit 1. See device
                                     hardware manual for usage.           */
      __IOM uint32_t MSTPD2 : 1;  /*!< [2..2] Module stop bit 2. See device
                                     hardware manual for usage.           */
      __IOM uint32_t MSTPD3 : 1;  /*!< [3..3] Module stop bit 3. See device
                                     hardware manual for usage.           */
      __IOM uint32_t MSTPD4 : 1;  /*!< [4..4] Module stop bit 4. See device
                                     hardware manual for usage.           */
      __IOM uint32_t MSTPD5 : 1;  /*!< [5..5] Module stop bit 5. See device
                                     hardware manual for usage.           */
      __IOM uint32_t MSTPD6 : 1;  /*!< [6..6] Module stop bit 6. See device
                                     hardware manual for usage.           */
      __IOM uint32_t MSTPD7 : 1;  /*!< [7..7] Module stop bit 7. See device
                                     hardware manual for usage.           */
      __IOM uint32_t MSTPD8 : 1;  /*!< [8..8] Module stop bit 8. See device
                                     hardware manual for usage.           */
      __IOM uint32_t MSTPD9 : 1;  /*!< [9..9] Module stop bit 9. See device
                                     hardware manual for usage.           */
      __IOM uint32_t MSTPD10 : 1; /*!< [10..10] Module stop bit 10. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPD11 : 1; /*!< [11..11] Module stop bit 11. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPD12 : 1; /*!< [12..12] Module stop bit 12. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPD13 : 1; /*!< [13..13] Module stop bit 13. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPD14 : 1; /*!< [14..14] Module stop bit 14. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPD15 : 1; /*!< [15..15] Module stop bit 15. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPD16 : 1; /*!< [16..16] Module stop bit 16. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPD17 : 1; /*!< [17..17] Module stop bit 17. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPD18 : 1; /*!< [18..18] Module stop bit 18. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPD19 : 1; /*!< [19..19] Module stop bit 19. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPD20 : 1; /*!< [20..20] Module stop bit 20. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPD21 : 1; /*!< [21..21] Module stop bit 21. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPD22 : 1; /*!< [22..22] Module stop bit 22. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPD23 : 1; /*!< [23..23] Module stop bit 23. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPD24 : 1; /*!< [24..24] Module stop bit 24. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPD25 : 1; /*!< [25..25] Module stop bit 25. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPD26 : 1; /*!< [26..26] Module stop bit 26. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPD27 : 1; /*!< [27..27] Module stop bit 27. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPD28 : 1; /*!< [28..28] Module stop bit 28. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPD29 : 1; /*!< [29..29] Module stop bit 29. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPD30 : 1; /*!< [30..30] Module stop bit 30. See device
                                   * hardware manual for usage. */
      __IOM uint32_t MSTPD31 : 1; /*!< [31..31] Module stop bit 31. See device
                                   * hardware manual for usage. */
    } MSTPCRD_b;
  };

  union {
    union {
      __IOM uint32_t
          MSTPCRE; /*!< (@ 0x00000010) Module Stop Control Register E */

      struct {
        __IOM uint32_t MSTPE0 : 1;  /*!< [0..0] Module stop bit 0. See device
                                       hardware manual for usage.           */
        __IOM uint32_t MSTPE1 : 1;  /*!< [1..1] Module stop bit 1. See device
                                       hardware manual for usage.           */
        __IOM uint32_t MSTPE2 : 1;  /*!< [2..2] Module stop bit 2. See device
                                       hardware manual for usage.           */
        __IOM uint32_t MSTPE3 : 1;  /*!< [3..3] Module stop bit 3. See device
                                       hardware manual for usage.           */
        __IOM uint32_t MSTPE4 : 1;  /*!< [4..4] Module stop bit 4. See device
                                       hardware manual for usage.           */
        __IOM uint32_t MSTPE5 : 1;  /*!< [5..5] Module stop bit 5. See device
                                       hardware manual for usage.           */
        __IOM uint32_t MSTPE6 : 1;  /*!< [6..6] Module stop bit 6. See device
                                       hardware manual for usage.           */
        __IOM uint32_t MSTPE7 : 1;  /*!< [7..7] Module stop bit 7. See device
                                       hardware manual for usage.           */
        __IOM uint32_t MSTPE8 : 1;  /*!< [8..8] Module stop bit 8. See device
                                       hardware manual for usage.           */
        __IOM uint32_t MSTPE9 : 1;  /*!< [9..9] Module stop bit 9. See device
                                       hardware manual for usage.           */
        __IOM uint32_t MSTPE10 : 1; /*!< [10..10] Module stop bit 10. See device
                                     * hardware manual for usage. */
        __IOM uint32_t MSTPE11 : 1; /*!< [11..11] Module stop bit 11. See device
                                     * hardware manual for usage. */
        __IOM uint32_t MSTPE12 : 1; /*!< [12..12] Module stop bit 12. See device
                                     * hardware manual for usage. */
        __IOM uint32_t MSTPE13 : 1; /*!< [13..13] Module stop bit 13. See device
                                     * hardware manual for usage. */
        __IOM uint32_t MSTPE14 : 1; /*!< [14..14] Module stop bit 14. See device
                                     * hardware manual for usage. */
        __IOM uint32_t MSTPE15 : 1; /*!< [15..15] Module stop bit 15. See device
                                     * hardware manual for usage. */
        __IOM uint32_t MSTPE16 : 1; /*!< [16..16] Module stop bit 16. See device
                                     * hardware manual for usage. */
        __IOM uint32_t MSTPE17 : 1; /*!< [17..17] Module stop bit 17. See device
                                     * hardware manual for usage. */
        __IOM uint32_t MSTPE18 : 1; /*!< [18..18] Module stop bit 18. See device
                                     * hardware manual for usage. */
        __IOM uint32_t MSTPE19 : 1; /*!< [19..19] Module stop bit 19. See device
                                     * hardware manual for usage. */
        __IOM uint32_t MSTPE20 : 1; /*!< [20..20] Module stop bit 20. See device
                                     * hardware manual for usage. */
        __IOM uint32_t MSTPE21 : 1; /*!< [21..21] Module stop bit 21. See device
                                     * hardware manual for usage. */
        __IOM uint32_t MSTPE22 : 1; /*!< [22..22] Module stop bit 22. See device
                                     * hardware manual for usage. */
        __IOM uint32_t MSTPE23 : 1; /*!< [23..23] Module stop bit 23. See device
                                     * hardware manual for usage. */
        __IOM uint32_t MSTPE24 : 1; /*!< [24..24] Module stop bit 24. See device
                                     * hardware manual for usage. */
        __IOM uint32_t MSTPE25 : 1; /*!< [25..25] Module stop bit 25. See device
                                     * hardware manual for usage. */
        __IOM uint32_t MSTPE26 : 1; /*!< [26..26] Module stop bit 26. See device
                                     * hardware manual for usage. */
        __IOM uint32_t MSTPE27 : 1; /*!< [27..27] Module stop bit 27. See device
                                     * hardware manual for usage. */
        __IOM uint32_t MSTPE28 : 1; /*!< [28..28] Module stop bit 28. See device
                                     * hardware manual for usage. */
        __IOM uint32_t MSTPE29 : 1; /*!< [29..29] Module stop bit 29. See device
                                     * hardware manual for usage. */
        __IOM uint32_t MSTPE30 : 1; /*!< [30..30] Module stop bit 30. See device
                                     * hardware manual for usage. */
        __IOM uint32_t MSTPE31 : 1; /*!< [31..31] Module stop bit 31. See device
                                     * hardware manual for usage. */
      } MSTPCRE_b;
    };

    union {
      __IOM uint16_t LSMRWDIS; /*!< (@ 0x00000010) Low Speed Module R/W Disable
                                  Control Register              */

      struct {
        __IOM uint16_t RTCRWDIS
            : 1; /*!< [0..0] RTC Register R/W Enable Control */
        __IOM uint16_t WDTDIS : 1;  /*!< [1..1] WDT Operate Clock Control  */
        __IOM uint16_t IWDTIDS : 1; /*!< [2..2] IWDT Register Clock Control */
        uint16_t : 4;
        __IOM uint16_t WREN : 1; /*!< [7..7] Write Enable for bits [2:0] */
        __OM uint16_t PRKEY : 8; /*!< [15..8] LSMRWDIS Key Code */
      } LSMRWDIS_b;
    };
  };
} R_MSTP_Type; /*!< Size = 20 (0x14) */

//
// R_IICA0
// line 2547
//
typedef struct /*!< (@ 0x400A3000) R_IICA0 Structure */
{
  __IOM uint8_t IICA0; /*!< (@ 0x00000000) IICA Shift Register 0 */

  union {
    __IM uint8_t IICS0; /*!< (@ 0x00000001) IICA Status Register 0 */

    struct {
      __IM uint8_t SPD : 1;  /*!< [0..0] Detection of stop condition  */
      __IM uint8_t STD : 1;  /*!< [1..1] Detection of start condition  */
      __IM uint8_t ACKD : 1; /*!< [2..2] Detection of acknowledge (ACK) */
      __IM uint8_t TRC
          : 1; /*!< [3..3] Detection of transmit and receive status */
      __IM uint8_t COI : 1; /*!< [4..4] Detection of matching addresses */
      __IM uint8_t EXC : 1; /*!< [5..5] Detection of extension code reception */
      __IM uint8_t ALD : 1; /*!< [6..6] Detection of arbitration loss */
      __IM uint8_t MSTS : 1; /*!< [7..7] Master status check flag */
    } IICS0_b;
  };

  union {
    __IOM uint8_t IICF0; /*!< (@ 0x00000002) IICA Flag Register 0 */

    struct {
      __IOM uint8_t IICRSV
          : 1; /*!< [0..0] Communication reservation function disable bit */
      __IOM uint8_t STCEN : 1; /*!< [1..1] Initial start enable trigger */
      uint8_t : 4;
      __IM uint8_t IICBSY : 1; /*!< [6..6] I2C bus status flag */
      __IM uint8_t STCF : 1;   /*!< [7..7] IICCTL00.STT clear flag   */
    } IICF0_b;
  };
  __IM uint8_t RESERVED[253];

  union {
    __IOM uint8_t IICCTL00; /*!< (@ 0x00000100) IICA Control Register 00 */

    struct {
      __IOM uint8_t SPT : 1;  /*!< [0..0] Stop condition trigger  */
      __IOM uint8_t STT : 1;  /*!< [1..1] Start condition trigger  */
      __IOM uint8_t ACKE : 1; /*!< [2..2] Acknowledgment control */
      __IOM uint8_t WTIM : 1; /*!< [3..3] Control of clock stretching and
                                 interrupt request generation       */
      __IOM uint8_t SPIE
          : 1; /*!< [4..4] Enable and disable generation of interrupt request
                * when stop condition is detected */
      __IOM uint8_t WREL
          : 1; /*!< [5..5] Release from the clock stretch state */
      __IOM uint8_t LREL : 1; /*!< [6..6] Exit from communications */
      __IOM uint8_t IICE : 1; /*!< [7..7] I2C operation enable */
    } IICCTL00_b;
  };

  union {
    __IOM uint8_t IICCTL01; /*!< (@ 0x00000101) IICA Control Register 01 */

    struct {
      __IOM uint8_t PRS : 1; /*!< [0..0] IICA operation clock (fMCK) */
      uint8_t : 1;
      __IOM uint8_t DFC : 1; /*!< [2..2] Digital filter operation control */
      __IOM uint8_t SMC : 1; /*!< [3..3] Operation mode switching */
      __IM uint8_t DAD : 1; /*!< [4..4] Detection of SDAA0 pin level (valid only
                             * when IICCTL00.IICE = 1) */
      __IM uint8_t CLD : 1; /*!< [5..5] Detection of SCLA0 pin level (valid only
                             * when IICCTL00.IICE = 1) */
      __IOM uint8_t SVADIS : 1; /*!< [6..6] Address Match Disabling Flag */
      __IOM uint8_t WUP : 1;    /*!< [7..7] IICCTL00.STT clear flag    */
    } IICCTL01_b;
  };
  __IOM uint8_t
      IICWL0; /*!< (@ 0x00000102) IICA Low-level Width Setting Register 0 */
  __IOM uint8_t
      IICWH0; /*!< (@ 0x00000103) IICA High-level Width Setting Register 0 */

  union {
    __IOM uint8_t SVA0; /*!< (@ 0x00000104) Slave Address Register 0 */

    struct {
      uint8_t : 1;
      __IOM uint8_t A
          : 7; /*!< [7..1] 7-bit local address when in slave mode of unit 0 */
    } SVA0_b;
  };
} R_IICA0_Type; /*!< Size = 261 (0x105) */

//
// Independent Watchdog Timer (R_IWDT)
// ( line 2641 )

typedef struct                         /*!< (@ 0x40044400) R_IWDT Structure                                           */
{
    union
    {
        __IOM uint8_t IWDTRR;          /*!< (@ 0x00000000) IWDT Refresh Register                                      */

        struct
        {
            __IOM uint8_t IWDTRR : 8;  /*!< [7..0] The counter is refreshed by writing 0x00 and then writing
                                        *   0xFF to this register.                                                    */
        } IWDTRR_b;
    };
    __IM uint8_t RESERVED;

    union
    {
        __IOM uint16_t IWDTCR;         /*!< (@ 0x00000002) IWDT Control Register                                      */

        struct
        {
            __IOM uint16_t TOPS : 2;   /*!< [1..0] Timeout Period Selection                                           */
            uint16_t            : 2;
            __IOM uint16_t CKS  : 4;   /*!< [7..4] Clock Division Ratio Selection                                     */
            __IOM uint16_t RPES : 2;   /*!< [9..8] Window End Position Selection                                      */
            uint16_t            : 2;
            __IOM uint16_t RPSS : 2;   /*!< [13..12] Window Start Position Selection                                  */
            uint16_t            : 2;
        } IWDTCR_b;
    };

    union
    {
        __IOM uint16_t IWDTSR;          /*!< (@ 0x00000004) IWDT Status Register                                       */

        struct
        {
            __IM uint16_t  CNTVAL : 14; /*!< [13..0] Down-Counter Value                                                */
            __IOM uint16_t UNDFF  : 1;  /*!< [14..14] Underflow Flag                                                   */
            __IOM uint16_t REFEF  : 1;  /*!< [15..15] Refresh Error Flag                                               */
        } IWDTSR_b;
    };

    union
    {
        __IOM uint8_t IWDTRCR;         /*!< (@ 0x00000006) IWDT Reset Control Register                                */

        struct
        {
            uint8_t               : 7;
            __IOM uint8_t RSTIRQS : 1; /*!< [7..7] Reset Interrupt Request Selection                                  */
        } IWDTRCR_b;
    };
    __IM uint8_t RESERVED1;

    union
    {
        __IOM uint8_t IWDTCSTPR;       /*!< (@ 0x00000008) IWDT Count Stop Control Register                           */

        struct
        {
            uint8_t              : 7;
            __IOM uint8_t SLCSTP : 1;  /*!< [7..7] Sleep-Mode Count Stop Control                                      */
        } IWDTCSTPR_b;
    };
    __IM uint8_t  RESERVED2;
    __IM uint16_t RESERVED3;
} R_IWDT_Type;                         /*!< Size = 12 (0xc)                                                           */




// 	 I/O Ports (R_PORT0)  (line:3091)
typedef struct /*!< (@ 0x400A0000) R_PORT0 Structure */
{
  union {
    __IOM uint16_t PODR; /*!< (@ 0x00000000) Pmn Output Data Register */

    struct {
      __IOM uint16_t PODR0 : 1;  /*!< [0..0] Pmn Output Data  */
      __IOM uint16_t PODR1 : 1;  /*!< [1..1] Pmn Output Data  */
      __IOM uint16_t PODR2 : 1;  /*!< [2..2] Pmn Output Data  */
      __IOM uint16_t PODR3 : 1;  /*!< [3..3] Pmn Output Data  */
      __IOM uint16_t PODR4 : 1;  /*!< [4..4] Pmn Output Data  */
      __IOM uint16_t PODR5 : 1;  /*!< [5..5] Pmn Output Data  */
      __IOM uint16_t PODR6 : 1;  /*!< [6..6] Pmn Output Data  */
      __IOM uint16_t PODR7 : 1;  /*!< [7..7] Pmn Output Data  */
      __IOM uint16_t PODR8 : 1;  /*!< [8..8] Pmn Output Data  */
      __IOM uint16_t PODR9 : 1;  /*!< [9..9] Pmn Output Data  */
      __IOM uint16_t PODR10 : 1; /*!< [10..10] Pmn Output Data */
      __IOM uint16_t PODR11 : 1; /*!< [11..11] Pmn Output Data */
      __IOM uint16_t PODR12 : 1; /*!< [12..12] Pmn Output Data */
      __IOM uint16_t PODR13 : 1; /*!< [13..13] Pmn Output Data */
      __IOM uint16_t PODR14 : 1; /*!< [14..14] Pmn Output Data */
      __IOM uint16_t PODR15 : 1; /*!< [15..15] Pmn Output Data */
    } PODR_b;
  };

  union {
    __IOM uint16_t PDR; /*!< (@ 0x00000002) Pmn Direction Register */

    struct {
      __IOM uint16_t PDR0 : 1;  /*!< [0..0] Pmn Direction  */
      __IOM uint16_t PDR1 : 1;  /*!< [1..1] Pmn Direction  */
      __IOM uint16_t PDR2 : 1;  /*!< [2..2] Pmn Direction  */
      __IOM uint16_t PDR3 : 1;  /*!< [3..3] Pmn Direction  */
      __IOM uint16_t PDR4 : 1;  /*!< [4..4] Pmn Direction  */
      __IOM uint16_t PDR5 : 1;  /*!< [5..5] Pmn Direction  */
      __IOM uint16_t PDR6 : 1;  /*!< [6..6] Pmn Direction  */
      __IOM uint16_t PDR7 : 1;  /*!< [7..7] Pmn Direction  */
      __IOM uint16_t PDR8 : 1;  /*!< [8..8] Pmn Direction  */
      __IOM uint16_t PDR9 : 1;  /*!< [9..9] Pmn Direction  */
      __IOM uint16_t PDR10 : 1; /*!< [10..10] Pmn Direction */
      __IOM uint16_t PDR11 : 1; /*!< [11..11] Pmn Direction */
      __IOM uint16_t PDR12 : 1; /*!< [12..12] Pmn Direction */
      __IOM uint16_t PDR13 : 1; /*!< [13..13] Pmn Direction */
      __IOM uint16_t PDR14 : 1; /*!< [14..14] Pmn Direction */
      __IOM uint16_t PDR15 : 1; /*!< [15..15] Pmn Direction */
    } PDR_b;
  };
  __IM uint16_t RESERVED;

  union {
    __IM uint16_t PIDR; /*!< (@ 0x00000006) Pmn State Register */

    struct {
      __IM uint16_t PIDR0 : 1;  /*!< [0..0] Pmn State  */
      __IM uint16_t PIDR1 : 1;  /*!< [1..1] Pmn State  */
      __IM uint16_t PIDR2 : 1;  /*!< [2..2] Pmn State  */
      __IM uint16_t PIDR3 : 1;  /*!< [3..3] Pmn State  */
      __IM uint16_t PIDR4 : 1;  /*!< [4..4] Pmn State  */
      __IM uint16_t PIDR5 : 1;  /*!< [5..5] Pmn State  */
      __IM uint16_t PIDR6 : 1;  /*!< [6..6] Pmn State  */
      __IM uint16_t PIDR7 : 1;  /*!< [7..7] Pmn State  */
      __IM uint16_t PIDR8 : 1;  /*!< [8..8] Pmn State  */
      __IM uint16_t PIDR9 : 1;  /*!< [9..9] Pmn State  */
      __IM uint16_t PIDR10 : 1; /*!< [10..10] Pmn State */
      __IM uint16_t PIDR11 : 1; /*!< [11..11] Pmn State */
      __IM uint16_t PIDR12 : 1; /*!< [12..12] Pmn State */
      __IM uint16_t PIDR13 : 1; /*!< [13..13] Pmn State */
      __IM uint16_t PIDR14 : 1; /*!< [14..14] Pmn State */
      __IM uint16_t PIDR15 : 1; /*!< [15..15] Pmn State */
    } PIDR_b;
  };

  union {
    __OM uint16_t PORR; /*!< (@ 0x00000008) Pmn Output Reset Register */

    struct {
      __OM uint16_t PORR0 : 1;  /*!< [0..0] Pmn Output Reset  */
      __OM uint16_t PORR1 : 1;  /*!< [1..1] Pmn Output Reset  */
      __OM uint16_t PORR2 : 1;  /*!< [2..2] Pmn Output Reset  */
      __OM uint16_t PORR3 : 1;  /*!< [3..3] Pmn Output Reset  */
      __OM uint16_t PORR4 : 1;  /*!< [4..4] Pmn Output Reset  */
      __OM uint16_t PORR5 : 1;  /*!< [5..5] Pmn Output Reset  */
      __OM uint16_t PORR6 : 1;  /*!< [6..6] Pmn Output Reset  */
      __OM uint16_t PORR7 : 1;  /*!< [7..7] Pmn Output Reset  */
      __OM uint16_t PORR8 : 1;  /*!< [8..8] Pmn Output Reset  */
      __OM uint16_t PORR9 : 1;  /*!< [9..9] Pmn Output Reset  */
      __OM uint16_t PORR10 : 1; /*!< [10..10] Pmn Output Reset */
      __OM uint16_t PORR11 : 1; /*!< [11..11] Pmn Output Reset */
      __OM uint16_t PORR12 : 1; /*!< [12..12] Pmn Output Reset */
      __OM uint16_t PORR13 : 1; /*!< [13..13] Pmn Output Reset */
      __OM uint16_t PORR14 : 1; /*!< [14..14] Pmn Output Reset */
      __OM uint16_t PORR15 : 1; /*!< [15..15] Pmn Output Reset */
    } PORR_b;
  };

  union {
    __OM uint16_t POSR; /*!< (@ 0x0000000A) Pmn Output Set Register */

    struct {
      __OM uint16_t POSR0 : 1;  /*!< [0..0] Pmn Output Set  */
      __OM uint16_t POSR1 : 1;  /*!< [1..1] Pmn Output Set  */
      __OM uint16_t POSR2 : 1;  /*!< [2..2] Pmn Output Set  */
      __OM uint16_t POSR3 : 1;  /*!< [3..3] Pmn Output Set  */
      __OM uint16_t POSR4 : 1;  /*!< [4..4] Pmn Output Set  */
      __OM uint16_t POSR5 : 1;  /*!< [5..5] Pmn Output Set  */
      __OM uint16_t POSR6 : 1;  /*!< [6..6] Pmn Output Set  */
      __OM uint16_t POSR7 : 1;  /*!< [7..7] Pmn Output Set  */
      __OM uint16_t POSR8 : 1;  /*!< [8..8] Pmn Output Set  */
      __OM uint16_t POSR9 : 1;  /*!< [9..9] Pmn Output Set  */
      __OM uint16_t POSR10 : 1; /*!< [10..10] Pmn Output Set */
      __OM uint16_t POSR11 : 1; /*!< [11..11] Pmn Output Set */
      __OM uint16_t POSR12 : 1; /*!< [12..12] Pmn Output Set */
      __OM uint16_t POSR13 : 1; /*!< [13..13] Pmn Output Set */
      __OM uint16_t POSR14 : 1; /*!< [14..14] Pmn Output Set */
      __OM uint16_t POSR15 : 1; /*!< [15..15] Pmn Output Set */
    } POSR_b;
  };

  union {
    __IOM uint16_t EORR; /*!< (@ 0x0000000C) Pmn Event Output Reset Register */

    struct {
      __IOM uint16_t EORR0 : 1;  /*!< [0..0] Pmn Event Output Reset  */
      __IOM uint16_t EORR1 : 1;  /*!< [1..1] Pmn Event Output Reset  */
      __IOM uint16_t EORR2 : 1;  /*!< [2..2] Pmn Event Output Reset  */
      __IOM uint16_t EORR3 : 1;  /*!< [3..3] Pmn Event Output Reset  */
      __IOM uint16_t EORR4 : 1;  /*!< [4..4] Pmn Event Output Reset  */
      __IOM uint16_t EORR5 : 1;  /*!< [5..5] Pmn Event Output Reset  */
      __IOM uint16_t EORR6 : 1;  /*!< [6..6] Pmn Event Output Reset  */
      __IOM uint16_t EORR7 : 1;  /*!< [7..7] Pmn Event Output Reset  */
      __IOM uint16_t EORR8 : 1;  /*!< [8..8] Pmn Event Output Reset  */
      __IOM uint16_t EORR9 : 1;  /*!< [9..9] Pmn Event Output Reset  */
      __IOM uint16_t EORR10 : 1; /*!< [10..10] Pmn Event Output Reset */
      __IOM uint16_t EORR11 : 1; /*!< [11..11] Pmn Event Output Reset */
      __IOM uint16_t EORR12 : 1; /*!< [12..12] Pmn Event Output Reset */
      __IOM uint16_t EORR13 : 1; /*!< [13..13] Pmn Event Output Reset */
      __IOM uint16_t EORR14 : 1; /*!< [14..14] Pmn Event Output Reset */
      __IOM uint16_t EORR15 : 1; /*!< [15..15] Pmn Event Output Reset */
    } EORR_b;
  };

  union {
    __IOM uint16_t EOSR; /*!< (@ 0x0000000E) Pmn Event Output Set Register */

    struct {
      __IOM uint16_t EOSR0 : 1;  /*!< [0..0] Pmn Event Output Set  */
      __IOM uint16_t EOSR1 : 1;  /*!< [1..1] Pmn Event Output Set  */
      __IOM uint16_t EOSR2 : 1;  /*!< [2..2] Pmn Event Output Set  */
      __IOM uint16_t EOSR3 : 1;  /*!< [3..3] Pmn Event Output Set  */
      __IOM uint16_t EOSR4 : 1;  /*!< [4..4] Pmn Event Output Set  */
      __IOM uint16_t EOSR5 : 1;  /*!< [5..5] Pmn Event Output Set  */
      __IOM uint16_t EOSR6 : 1;  /*!< [6..6] Pmn Event Output Set  */
      __IOM uint16_t EOSR7 : 1;  /*!< [7..7] Pmn Event Output Set  */
      __IOM uint16_t EOSR8 : 1;  /*!< [8..8] Pmn Event Output Set  */
      __IOM uint16_t EOSR9 : 1;  /*!< [9..9] Pmn Event Output Set  */
      __IOM uint16_t EOSR10 : 1; /*!< [10..10] Pmn Event Output Set */
      __IOM uint16_t EOSR11 : 1; /*!< [11..11] Pmn Event Output Set */
      __IOM uint16_t EOSR12 : 1; /*!< [12..12] Pmn Event Output Set */
      __IOM uint16_t EOSR13 : 1; /*!< [13..13] Pmn Event Output Set */
      __IOM uint16_t EOSR14 : 1; /*!< [14..14] Pmn Event Output Set */
      __IOM uint16_t EOSR15 : 1; /*!< [15..15] Pmn Event Output Set */
    } EOSR_b;
  };

} R_PORT0_Type;

/**　 line 1053
 * @brief R_PFS_PORT_PIN [PIN] (Pin Function Selects)
 */
typedef struct {
  union {
    __IOM uint16_t PmnPFS; /*!< (@ 0x00000000) Pin Function Control Register */

    struct {
      __IOM uint16_t PODR : 1; /*!< [0..0] Pmn Output Data */
      __IM uint16_t PIDR : 1;  /*!< [1..1] Pmn State  */
      __IOM uint16_t PDR : 1;  /*!< [2..2] Pmn Direction  */
      uint16_t : 1;
      __IOM uint16_t PCR : 1;   /*!< [4..4] Pull-up Control   */
      __IOM uint16_t PIM : 1;   /*!< [5..5] Pin Input Buffer Selection   */
      __IOM uint16_t NCODR : 1; /*!< [6..6] N-channel Open-drain Control */
      uint16_t : 1;
      __IOM uint16_t PSEL : 4; /*!< [11..8] Peripheral Select */
      uint16_t : 2;
      __IOM uint16_t ISEL : 1; /*!< [14..14] IRQ Input Enable */
      __IOM uint16_t PMC : 1;  /*!< [15..15] Pin Mode Control  */
    } PmnPFS_b;
  };
} R_PFS_PORT_PIN_Type; /*!< Size = 2 (0x2) */

//
// R_PFS_PORT [PORT] (Port [0..9])
//
// line 1129
typedef struct {
  __IOM R_PFS_PORT_PIN_Type PIN[16]; /*!< (@ 0x00000000) Pin Function Selects */
} R_PFS_PORT_Type;                   /*!< Size = 32 (0x20)                   */

//
//  R_TAU_TDR0 [TDR0] (Timer Data Registers 0[0..7])
//
// line 1137
//
typedef struct {
  union {
    __IOM uint16_t TDR0n; /*!< (@ 0x00000000) Timer Data Register */

    struct {
      __IOM uint8_t TDR0nL; /*!< (@ 0x00000000) Timer Data Register L */
      __IOM uint8_t TDR0nH; /*!< (@ 0x00000001) Timer Data Register H */
    };
  };
} R_TAU_TDR0_Type; /*!< Size = 2 (0x2) */

//
// R_SAU0
//
// line 3348

typedef struct /*!< (@ 0x400A2000) R_SAU0 Structure */
{
  union {
    __IOM uint16_t SDR[4]; /*!< (@ 0x00000000) Serial Data Register */

    struct {
      __IOM uint16_t DAT
          : 9; /*!< [8..0] Data Buffer for Transmit and Receive */
      __IOM uint16_t STCLK : 7; /*!< [15..9] Transfer Clock Setting by Dividing
                                   the Operation Clock            */
    } SDR_b[4];
  };
  __IM uint16_t RESERVED[124];

  union {
    __IM uint16_t SSR[4]; /*!< (@ 0x00000100) Serial Status Register */

    struct {
      __IM uint16_t OVF : 1; /*!< [0..0] Overrun Error Detection Flag */
      __IM uint16_t PEF : 1; /*!< [1..1] Parity or ACK Error Detection Flag */
      __IM uint16_t FEF : 1; /*!< [2..2] Framing Error Detection Flag */
      uint16_t : 2;
      __IM uint16_t BFF
          : 1; /*!< [5..5] Flag Indicating the State of the Buffer Register */
      __IM uint16_t TSF
          : 1; /*!< [6..6] Flag Indicating the State of Communications */
      uint16_t : 9;
    } SSR_b[4];
  };

  union {
    __IOM uint16_t
        SIR[4]; /*!< (@ 0x00000108) Serial Flag Clear Trigger Register */

    struct {
      __IOM uint16_t OVCT
          : 1; /*!< [0..0] Clear Trigger of Overrun Error Flag */
      __IOM uint16_t PECT : 1; /*!< [1..1] Clear Trigger of Parity Error Flag */
      __IOM uint16_t FECT
          : 1; /*!< [2..2] Clear Trigger of Framing Error Flag */
      uint16_t : 13;
    } SIR_b[4];
  };

  union {
    __IOM uint16_t SMR[4]; /*!< (@ 0x00000110) Serial Mode Register */

    struct {
      __IOM uint16_t MD0 : 1; /*!< [0..0] Interrupt Source */
      __IOM uint16_t MD1 : 2; /*!< [2..1] Operation Mode */
      uint16_t : 3;
      __IOM uint16_t SIS0
          : 1; /*!< [6..6] Inversion of Level Receive Data in UART Mode */
      uint16_t : 1;
      __IOM uint16_t STS : 1; /*!< [8..8] Start Trigger Source */
      uint16_t : 5;
      __IOM uint16_t CCS : 1; /*!< [14..14] Transfer Clock (fTCLK) */
      __IOM uint16_t CKS : 1; /*!< [15..15] Operation Clock (fMCK) */
    } SMR_b[4];
  };

  union {
    __IOM uint16_t SCR[4]; /*!< (@ 0x00000118) Serial Communication Operation
                              Setting Register            */

    struct {
      __IOM uint16_t DLS
          : 2; /*!< [1..0] Data Length in Simplified SPI and UART Modes */
      uint16_t : 2;
      __IOM uint16_t SLC : 2; /*!< [5..4] Stop Bit in UART Mode */
      uint16_t : 1;
      __IOM uint16_t DIR : 1; /*!< [7..7] Data Transfer Sequence in Simplified
                                 SPI and UART Modes            */
      __IOM uint16_t PTC : 2; /*!< [9..8] Parity Bit in UART Mode */
      __IOM uint16_t EOC
          : 1; /*!< [10..10] Mask Control of Error Interrupt Signal
                * SAU0_UART_ERRI0 (m = 0), SAU1_UART_ERRI2 (m = 1) */
      uint16_t : 1;
      __IOM uint16_t DCP
          : 2; /*!< [13..12] Data and Clock Phase in Simplified SPI Mode */
      __IOM uint16_t TRXE : 2; /*!< [15..14] Channel Operation Mode */
    } SCR_b[4];
  };

  union {
    __IM uint16_t SE; /*!< (@ 0x00000120) Serial Channel Enable Status */

    struct {
      __IM uint16_t SE : 4; /*!< [3..0] Indication of whether Operation is
                               Enabled or Stopped.             */
      uint16_t : 12;
    } SE_b;
  };

  union {
    __IOM uint16_t SS; /*!< (@ 0x00000122) Serial Channel Start Register */

    struct {
      __IOM uint16_t SS : 4; /*!< [3..0] Operation Start Trigger */
      uint16_t : 12;
    } SS_b;
  };

  union {
    __IOM uint16_t ST; /*!< (@ 0x00000124) Serial Channel Stop Register */

    struct {
      __IOM uint16_t ST : 4; /*!< [3..0] Operation Stop Trigger */
      uint16_t : 12;
    } ST_b;
  };

  union {
    __IOM uint16_t SPS; /*!< (@ 0x00000126) Serial Clock Select Register */

    struct {
      __IOM uint16_t PRS0 : 4; /*!< [3..0] Operation Clock (CK0) */
      __IOM uint16_t PRS1 : 4; /*!< [7..4] Selection of Operation Clock (CK1) */
      uint16_t : 8;
    } SPS_b;
  };

  union {
    __IOM uint16_t SO; /*!< (@ 0x00000128) Serial Output Register */

    struct {
      __IOM uint16_t SO : 4; /*!< [3..0] Serial Data Output */
      uint16_t : 4;
      __IOM uint16_t CKO : 4; /*!< [11..8] Serial Clock Output */
      uint16_t : 4;
    } SO_b;
  };

  union {
    __IOM uint16_t SOE; /*!< (@ 0x0000012A) Serial Output Enable Register */

    struct {
      __IOM uint16_t SOE : 4; /*!< [3..0] Serial Output Enable or Stop */
      uint16_t : 12;
    } SOE_b;
  };
  __IM uint16_t RESERVED1[4];

  union {
    __IOM uint16_t SOL; /*!< (@ 0x00000134) Serial Output Level Register */

    struct {
      __IOM uint16_t SOL0
          : 1; /*!< [0..0] Inverts the transmit signal in UART Mode */
      uint16_t : 1;
      __IOM uint16_t SOL2
          : 1; /*!< [2..2] Inverts the transmit signal in UART Mode */
      uint16_t : 13;
    } SOL_b;
  };
  __IM uint16_t RESERVED2;

  union {
    __IOM uint16_t SSC; /*!< (@ 0x00000138) Serial Standby Control Register */

    struct {
      __IOM uint16_t SWC : 1;  /*!< [0..0] Snooze Mode  */
      __IOM uint16_t SSEC : 1; /*!< [1..1] Generation of Communication Error
                                * Interrupts in Snooze Mode */
      uint16_t : 14;
    } SSC_b;
  };
} R_SAU0_Type; /*!< Size = 314 (0x13a) */

// line 3414
/* ===========================================================================================================================
 */
/* ================                                           R_PFS
 * ================ */
/* ===========================================================================================================================
 */

typedef struct /*!< (@ 0x400A0200) R_PFS Structure */
{
  __IOM R_PFS_PORT_Type PORT[10]; /*!< (@ 0x00000000) Port [0..9] */
} R_PFS_Type;                     /*!< Size = 320 (0x140)                     */

/* ===========================================================================================================================
 */
/* ================                                          R_PMISC
 * ================ */
/* ===========================================================================================================================
 */

typedef struct /*!< (@ 0x400A0340) R_PMISC Structure */
{
  union {
    __IOM uint8_t PWPR; /*!< (@ 0x00000000) Write-Protect Register */

    struct {
      uint8_t : 6;
      __IOM uint8_t PFSWE : 1; /*!< [6..6] PmnPFS Register Write */
      __IOM uint8_t B0WI : 1;  /*!< [7..7] PFSWE Bit Write Disable  */
    } PWPR_b;
  };
} R_PMISC_Type; /*!< Size = 1 (0x1) */

/* ===========================================================================================================================
 */
/* ================                                         R_SYSTEM
 * ================ */
/* ===========================================================================================================================
 */
// line 3700

typedef struct /*!< (@ 0x4001E000) R_SYSTEM Structure */
{
  __IM uint16_t RESERVED[1024];

  union {
    __IOM uint8_t
        CMC; /*!< (@ 0x00000800) Clock Operation Mode Control Register */

    struct {
      __IOM uint8_t MODRV
          : 1; /*!< [0..0] Main Clock Oscillator Drive Capability Switching */
      __IOM uint8_t SODRV
          : 2; /*!< [2..1] Sub-Clock Oscillator Drive Capability Switching */
      __IOM uint8_t XTSEL : 1; /*!< [3..3] Selecting Clock Oscillator */
      __IOM uint8_t SOSEL : 1; /*!< [4..4] Sub Clock Oscillator Switching */
      uint8_t : 1;
      __IOM uint8_t MOSEL : 2; /*!< [7..6] Main Clock Oscillator Switching */
    } CMC_b;
  };
  __IM uint8_t RESERVED1[2];

  union {
    __IOM uint8_t
        SOMRG; /*!< (@ 0x00000803) Sub-clock Oscillator Margin Check Register */

    struct {
      __IOM uint8_t SOSCMRG
          : 2; /*!< [1..0] Sub Clock Oscillator Margin Check Switching */
      uint8_t : 6;
    } SOMRG_b;
  };

  union {
    __IOM uint8_t MIOTRM; /*!< (@ 0x00000804) Middle-speed On-chip Oscillator
                             Trimming Register          */

    struct {
      __IOM uint8_t MIOTRM : 8; /*!< [7..0] MOCO User Trimming */
    } MIOTRM_b;
  };

  union {
    __IOM uint8_t LIOTRM; /*!< (@ 0x00000805) Low-speed On-chip Oscillator
                             Trimming Register             */

    struct {
      __IOM uint8_t LIOTRM : 8; /*!< [7..0] LOCO User Trimming */
    } LIOTRM_b;
  };
  __IM uint16_t RESERVED2;

  union {
    __IOM uint8_t HOCOCR; /*!< (@ 0x00000808) High-speed On-chip Oscillator
                             Control Register             */

    struct {
      __IOM uint8_t HCSTP : 1; /*!< [0..0] HOCO Stop */
      uint8_t : 7;
    } HOCOCR_b;
  };

  union {
    __IOM uint8_t MOCOCR; /*!< (@ 0x00000809) Middle-speed On-chip Oscillator
                             Control Register           */

    struct {
      __IOM uint8_t MCSTP : 1; /*!< [0..0] MOCO Stop */
      uint8_t : 7;
    } MOCOCR_b;
  };

  union {
    __IOM uint8_t LOCOCR; /*!< (@ 0x0000080A) Low-speed On-chip Oscillator
                             Control Register              */

    struct {
      __IOM uint8_t LCSTP : 1; /*!< [0..0] LOCO Stop */
      uint8_t : 7;
    } LOCOCR_b;
  };

  union {
    __IOM uint8_t
        MOSCCR; /*!< (@ 0x0000080B) Main Clock Oscillator Control Register */

    struct {
      __IOM uint8_t MOSTP : 1; /*!< [0..0] Main Clock Oscillator Stop */
      uint8_t : 7;
    } MOSCCR_b;
  };

  union {
    __IOM uint8_t
        SOSCCR; /*!< (@ 0x0000080C) Sub-clock Oscillator Control Register */

    struct {
      __IOM uint8_t SOSTP : 1; /*!< [0..0] Sub Clock Oscillator Stop */
      uint8_t : 7;
    } SOSCCR_b;
  };
  __IM uint8_t RESERVED3;
  __IM uint16_t RESERVED4;

  union {
    __IM uint8_t OSTC; /*!< (@ 0x00000810) Oscillation Stabilization Time
                        * Counter Status Register */

    struct {
      __IM uint8_t MOST
          : 8; /*!< [7..0] Selection of the Oscillation Stabilization Time */
    } OSTC_b;
  };

  union {
    __IOM uint8_t OSTS; /*!< (@ 0x00000811) Oscillation Stabilization Time
                           Select Register             */

    struct {
      __IOM uint8_t OSTSB
          : 3; /*!< [2..0] Selection of the Oscillation Stabilization Time */
      uint8_t : 5;
    } OSTS_b;
  };

  union {
    __IM uint8_t
        OSCSF; /*!< (@ 0x00000812) Oscillation Stabilization Flag Register */

    struct {
      __IM uint8_t HOCOSF
          : 1; /*!< [0..0] HOCO Clock Oscillation Stabilization Flag */
      uint8_t : 7;
    } OSCSF_b;
  };
  __IM uint8_t RESERVED5;
  __IM uint16_t RESERVED6[2];

  union {
    __IOM uint8_t HOCODIV; /*!< (@ 0x00000818) High-speed On-chip Oscillator
                            * Frequency Select Register */

    struct {
      __IOM uint8_t DIV
          : 3; /*!< [2..0] High-speed On-chip Oscillator Clock Division Ratio */
      uint8_t : 5;
    } HOCODIV_b;
  };

  union {
    __IOM uint8_t MOCODIV; /*!< (@ 0x00000819) Middle-speed On-chip Oscillator
                            * Frequency Select Register */

    struct {
      __IOM uint8_t DIV : 2; /*!< [1..0] Selection of the Middle-speed On-chip
                              * Oscillator Clock Frequency */
      uint8_t : 6;
    } MOCODIV_b;
  };

  union {
    __IOM uint8_t
        MOSCDIV; /*!< (@ 0x0000081A) Main System Clock Division Register */

    struct {
      __IOM uint8_t DIV
          : 3; /*!< [2..0] Selection Division Ratio for the Main System Clock */
      uint8_t : 5;
    } MOSCDIV_b;
  };
  __IM uint8_t RESERVED7;
  __IM uint16_t RESERVED8[2];

  union {
    __IOM uint8_t
        FOCOSCR; /*!< (@ 0x00000820) FOCO Clock Source Control Register */

    struct {
      __IOM uint8_t CKSEL : 1; /*!< [0..0] FOCO Clock Source Select */
      __IM uint8_t CKST : 1;   /*!< [1..1] FOCO Clock Source Status   */
      uint8_t : 6;
    } FOCOSCR_b;
  };

  union {
    __IOM uint8_t
        FMAINSCR; /*!< (@ 0x00000821) FMAIN Clock Source Control Register */

    struct {
      __IOM uint8_t CKSEL : 1; /*!< [0..0] FMAIN Clock Source Select */
      __IM uint8_t CKST : 1;   /*!< [1..1] FMAIN Clock Source Status   */
      uint8_t : 6;
    } FMAINSCR_b;
  };

  union {
    __IOM uint8_t
        FSUBSCR; /*!< (@ 0x00000822) FSUB Clock Source Control Register */

    struct {
      __IOM uint8_t CKSEL : 1; /*!< [0..0] FSUB Clock Source Select */
      uint8_t : 7;
    } FSUBSCR_b;
  };

  union {
    __IOM uint8_t
        ICLKSCR; /*!< (@ 0x00000823) ICLK Clock Source Control Register */

    struct {
      __IOM uint8_t CKSEL : 1; /*!< [0..0] ICLK Clock Source Select */
      __IM uint8_t CKST : 1;   /*!< [1..1] ICLK Clock Source Status   */
      uint8_t : 6;
    } ICLKSCR_b;
  };

  union {
    __IOM uint8_t OSMC; /*!< (@ 0x00000824) Subsystem Clock Supply Mode Control
                           Register               */

    struct {
      uint8_t : 4;
      __IOM uint8_t WUTMMCK0
          : 1; /*!< [4..4] Selection of the Operating Clock for the Realtime
                * Clock, 32-bit Interval Timer, Serial Interfaces UARTA0 */
      uint8_t : 3;
    } OSMC_b;
  };
  __IM uint8_t RESERVED9;
  __IM uint16_t RESERVED10[5];

  union {
    __IM uint8_t RESF; /*!< (@ 0x00000830) Reset Control Flag Register */

    struct {
      __IM uint8_t LVIRF : 1; /*!< [0..0] Internal Reset Request by Voltage
                                 Detector (LVD0 or LVD1)          */
      uint8_t : 1;
      __IM uint8_t RPERF
          : 1; /*!< [2..2] Internal Reset Request by RAM Parity Error */
      uint8_t : 1;
      __IM uint8_t IWDTRF : 1; /*!< [4..4] Internal Reset Request by Independent
                                * Watchdog Timer (IWDT) */
      __IM uint8_t SWRF
          : 1; /*!< [5..5] Internal Reset Request by Software Reset */
      uint8_t : 2;
    } RESF_b;
  };

  union {
    __IOM uint8_t PORSR; /*!< (@ 0x00000831) Power-On Reset Status Register */

    struct {
      __IOM uint8_t PORF
          : 1; /*!< [0..0] Checking Occurrence of Power-on Reset */
      uint8_t : 7;
    } PORSR_b;
  };
  __IM uint16_t RESERVED11[7];

  union {
    __IOM uint8_t LVD1CR; /*!< (@ 0x00000840) Voltage Monitor 1 Circuit Control
                             Register                 */

    struct {
      __IOM uint8_t LVD1V : 5; /*!< [4..0] Voltage Detection 1 Level Select */
      __IOM uint8_t IRQSEL
          : 1; /*!< [5..5] Voltage Monitor 1 Interrupt Type Select */
      __IOM uint8_t LVD1SEL : 1; /*!< [6..6] Operation mode of LVD1 */
      __IOM uint8_t LVD1EN : 1;  /*!< [7..7] Enabling Operation of LVD1  */
    } LVD1CR_b;
  };

  union {
    __IOM uint8_t
        LVD1MKR; /*!< (@ 0x00000841) Voltage Monitor 1 Circuit Mask Register */

    struct {
      __IOM uint8_t MK : 1; /*!< [0..0] Specification of Whether to Enable or
                             * Disable Rewriting th LVD1CR Register */
      uint8_t : 7;
    } LVD1MKR_b;
  };
  __IM uint8_t RESERVED12;

  union {
    __IOM uint8_t
        LVD1SR; /*!< (@ 0x00000843) Voltage Monitor 1 Circuit Status Register */

    struct {
      __IOM uint8_t DET
          : 1; /*!< [0..0] Voltage Monitor 1 Voltage Variation Detection Flag */
      __IM uint8_t MON : 1; /*!< [1..1] Voltage Monitor 1 Signal Monitor Flag */
      uint8_t : 6;
    } LVD1SR_b;
  };
  __IM uint16_t RESERVED13[14];

  union {
    __IOM uint16_t SBYCR; /*!< (@ 0x00000860) Standby Control Register */

    struct {
      uint16_t : 7;
      __IOM uint16_t FLSTP
          : 1; /*!< [7..7] Flash Mode in Sleep Mode or in Snooze Mode */
      __IOM uint16_t FWKUP
          : 1; /*!< [8..8] Setting for Starting the High-speed On-chip
                * Oscillator at the Times of Release from Software Standby Mode
                * and of Transitions to Snooze Mode */
      __IOM uint16_t RTCLPC : 1; /*!< [9..9] SOSC Setting in Software Standby
                                    Mode or in Snooze Mode            */
      uint16_t : 5;
      __IOM uint16_t SSBY : 1; /*!< [15..15] Software Standby Mode Select */
    } SBYCR_b;
  };

  union {
    __IOM uint8_t
        PSMCR; /*!< (@ 0x00000862) Power Save Memory Control Register */

    struct {
      __IOM uint8_t RAMSD : 2; /*!< [1..0] Operating Mode of the RAM */
      uint8_t : 6;
    } PSMCR_b;
  };

  union {
    __IOM uint8_t
        SYOCDCR; /*!< (@ 0x00000863) System Control OCD Control Register */

    struct {
      uint8_t : 7;
      __IOM uint8_t DBGEN : 1; /*!< [7..7] Debugger Enable bit */
    } SYOCDCR_b;
  };
  __IM uint16_t RESERVED14[77];

  union {
    __IOM uint16_t PRCR; /*!< (@ 0x000008FE) Protect Register */

    struct {
      __IOM uint16_t PRC0 : 1; /*!< [0..0] Enable writing to the registers
                                * related to the clock generation circuit */
      __IOM uint16_t PRC1 : 1; /*!< [1..1] Enable writing to the registers
                                * related to the low power modes */
      uint16_t : 1;
      __IOM uint16_t PRC3
          : 1; /*!< [3..3] Enable writing to the registers related to the LVD */
      uint16_t : 4;
      __OM uint16_t PRKEY : 8; /*!< [15..8] PRC Key Code */
    } PRCR_b;
  };
  __IM uint16_t RESERVED15[385];

  union {
    __IOM uint16_t
        MSTPCRA; /*!< (@ 0x00000C02) Module Stop Control Register A */

    struct {
      uint16_t : 6;
      __IOM uint16_t MSTPA22 : 1; /*!< [6..6] DTC Module Stop */
      uint16_t : 9;
    } MSTPCRA_b;
  };
} R_SYSTEM_Type; /*!< Size = 3076 (0xc04) */

//
//   R_TAU
//
// line 4211
//

typedef struct /*!< (@ 0x400A2600) R_TAU Structure */
{
  __IOM R_TAU_TDR0_Type
      TDR0[8]; /*!< (@ 0x00000000) Timer Data Registers 0[0..7] */
  __IM uint16_t RESERVED[120];
  __IM uint16_t TCR0[8]; /*!< (@ 0x00000100) Timer Counter Register 0[0..7] */

  union {
    __IOM uint16_t TMR0[8]; /*!< (@ 0x00000110) Timer Mode Register 0[0..7] */

    struct {
      __IOM uint16_t OPIRQ
          : 1; /*!< [0..0] Setting of starting count and interrupt */
      __IOM uint16_t MD
          : 3; /*!< [3..1] Selection of operation mode at channel n */
      uint16_t : 2;
      __IOM uint16_t CIS
          : 2; /*!< [7..6] Selection of TI0n pin input valid edge */
      __IOM uint16_t STS : 3; /*!< [10..8] Setting of start trigger or capture
                               * trigger of channel
                               *   n */
      __IOM uint16_t MASTER_SPLIT
          : 1; /*!< [11..11] Selection between using channel n independently or
                *   simultaneously with another channel (as a slave or master)
                */
      __IOM uint16_t CCS
          : 1; /*!< [12..12] Selection of counter clock (fTCLK) of channel n */
      uint16_t : 1;
      __IOM uint16_t CKS
          : 2; /*!< [15..14] Selection of operation clock (fMCK) of channel n */
    } TMR0_b[8];
  };

  union {
    __IM uint16_t TSR0[8]; /*!< (@ 0x00000120) Timer Status Register 0[0..7] */

    struct {
      __IM uint16_t OVF : 1; /*!< [0..0] Counter overflow state of channel n */
      uint16_t : 15;
    } TSR0_b[8];
  };

  union {
    __IM uint16_t
        TE0; /*!< (@ 0x00000130) Timer Channel Enable Status Register 0 */

    struct {
      __IM uint16_t TE : 8; /*!< [7..0] Indication of operation enabled or
                             * stopped state of channel
                             *   n */
      uint16_t : 1;
      __IM uint16_t TEH1 : 1; /*!< [9..9] Indication of whether operation of the
                               * higher 8-bit timer is enabled or stopped when
                               * channel 1 is in the 8-bit timer mode */
      uint16_t : 1;
      __IM uint16_t TEH3 : 1; /*!< [11..11] Indication of whether operation of
                               * the higher 8-bit timer is enabled or stopped
                               * when channel 3 is in the 8-bit timer mode */
      uint16_t : 4;
    } TE0_b;
  };

  union {
    __IOM uint16_t TS0; /*!< (@ 0x00000132) Timer Channel Start Register 0 */

    struct {
      __IOM uint16_t TS
          : 8; /*!< [7..0] Operation enable (start) trigger of channel n */
      uint16_t : 1;
      __IOM uint16_t TSH1 : 1; /*!< [9..9] Trigger to enable operation (start
                                * operation) of the higher 8-bit timer when
                                * channel 1 is in the 8-bit timer mode */
      uint16_t : 1;
      __IOM uint16_t TSH3 : 1; /*!< [11..11] Trigger to enable operation (start
                                * operation) of the higher 8-bit timer when
                                * channel 3 is in the 8-bit timer mode */
      uint16_t : 4;
    } TS0_b;
  };

  union {
    __IOM uint16_t TT0; /*!< (@ 0x00000134) Timer Channel Stop Register 0 */

    struct {
      __IOM uint16_t TT : 8; /*!< [7..0] Operation stop trigger of channel n */
      uint16_t : 1;
      __IOM uint16_t TTH1
          : 1; /*!< [9..9] Trigger to stop operation of the higher 8-bit timer
                * when channel 1 is in the 8-bit timer mode */
      uint16_t : 1;
      __IOM uint16_t TTH3
          : 1; /*!< [11..11] Trigger to stop operation of the higher 8-bit timer
                *   when channel 3 is in the 8-bit timer mode */
      uint16_t : 4;
    } TT0_b;
  };

  union {
    __IOM uint16_t TPS0; /*!< (@ 0x00000136) Timer Clock Select Register 0 */

    struct {
      __IOM uint16_t PRS0
          : 4; /*!< [3..0] Selection of operation clock (CK00) */
      __IOM uint16_t PRS1
          : 4; /*!< [7..4] Selection of operation clock (CK01) */
      __IOM uint16_t PRS2
          : 2; /*!< [9..8] Selection of operation clock (CK02) */
      uint16_t : 2;
      __IOM uint16_t PRS3
          : 2; /*!< [13..12] Selection of operation clock (CK03) */
      uint16_t : 2;
    } TPS0_b;
  };

  union {
    __IOM uint16_t TO0; /*!< (@ 0x00000138) Timer Output Register 0 */

    struct {
      __IOM uint16_t TO : 8; /*!< [7..0] Timer output of channel n */
      uint16_t : 8;
    } TO0_b;
  };

  union {
    __IOM uint16_t TOE0; /*!< (@ 0x0000013A) Timer Output Enable Register 0 */

    struct {
      __IOM uint16_t TOE
          : 8; /*!< [7..0] Enabling or disabling timer output for channel n */
      uint16_t : 8;
    } TOE0_b;
  };

  union {
    __IOM uint16_t TOL0; /*!< (@ 0x0000013C) Timer Output Level Register 0 */

    struct {
      uint16_t : 1;
      __IOM uint16_t TOL
          : 7; /*!< [7..1] Control of timer output of channel n */
      uint16_t : 8;
    } TOL0_b;
  };

  union {
    __IOM uint16_t TOM0; /*!< (@ 0x0000013E) Timer Output Mode Register 0 */

    struct {
      uint16_t : 1;
      __IOM uint16_t TOM
          : 7; /*!< [7..1] Control of timer output mode of channel n */
      uint16_t : 8;
    } TOM0_b;
  };
} R_TAU_Type; /*!< Size = 320 (0x140) */

//
//             Device Specific Peripheral Address Map
//
#define R_ADC_D_BASE 0x400A1800UL
#define R_BUS_BASE 0x40003000UL
#define R_CRC_BASE 0x40074000UL
#define R_DEBUG_BASE 0x4001B000UL
#define R_DTC_BASE 0x40005400UL
#define R_ELC_BASE 0x40041000UL
#define R_FACI_LP_BASE 0x407EC000UL
#define R_ICU_BASE 0x40006000UL
#define R_IICA0_BASE 0x400A3000UL
#define R_IWDT_BASE 0x40044400UL
#define R_MSTP_BASE 0x40047000UL  		// MSTPCRBのアドレス:0x4004_7000
#define R_PCLBUZ_BASE 0x400A3B00UL
#define R_PORT0_BASE 0x400A0000UL
#define R_PORT1_BASE 0x400A0020UL
#define R_PORT2_BASE 0x400A0040UL
#define R_PORT3_BASE 0x400A0060UL
#define R_PORT4_BASE 0x400A0080UL
#define R_PORT9_BASE 0x400A0120UL
#define R_PORGA_BASE 0x400A1000UL
#define R_PFS_BASE 0x400A0200UL
#define R_PMISC_BASE 0x400A0340UL
#define R_SAU0_BASE 0x400A2000UL
#define R_SAU1_BASE 0x400A2200UL
#define R_SRAM_BASE 0x40002000UL
#define R_SYSTEM_BASE 0x4001E000UL
#define R_TAU_BASE 0x400A2600UL
#define R_TML_BASE 0x400A3800UL
#define R_TRNG_BASE 0x400D1000UL
#define R_UARTA0_BASE 0x400A3400UL
#define R_UARTA_CK_BASE 0x400A3500UL
#define R_RTC_C_BASE 0x400A2C00UL

//
//       Peripheral declaration
//
#define R_ADC_D ((R_ADC_D_Type *)R_ADC_D_BASE)
#define R_BUS ((R_BUS_Type *)R_BUS_BASE)
#define R_CRC ((R_CRC_Type *)R_CRC_BASE)
#define R_DEBUG ((R_DEBUG_Type *)R_DEBUG_BASE)
#define R_DTC ((R_DTC_Type *)R_DTC_BASE)
#define R_ELC ((R_ELC_Type *)R_ELC_BASE)
#define R_FACI_LP ((R_FACI_LP_Type *)R_FACI_LP_BASE)
#define R_ICU ((R_ICU_Type *)R_ICU_BASE)
#define R_IICA0 ((R_IICA0_Type *)R_IICA0_BASE)
#define R_IWDT ((R_IWDT_Type *)R_IWDT_BASE)
#define R_MSTP ((R_MSTP_Type *)R_MSTP_BASE)
#define R_PCLBUZ ((R_PCLBUZ_Type *)R_PCLBUZ_BASE)
#define R_PORT0 ((R_PORT0_Type *)R_PORT0_BASE)
#define R_PORT1 ((R_PORT0_Type *)R_PORT1_BASE)
#define R_PORT2 ((R_PORT0_Type *)R_PORT2_BASE)
#define R_PORT3 ((R_PORT0_Type *)R_PORT3_BASE)
#define R_PORT4 ((R_PORT0_Type *)R_PORT4_BASE)
#define R_PORT9 ((R_PORT0_Type *)R_PORT9_BASE)
#define R_PORGA ((R_PORGA_Type *)R_PORGA_BASE)
#define R_PFS ((R_PFS_Type *)R_PFS_BASE)
#define R_PMISC ((R_PMISC_Type *)R_PMISC_BASE)
#define R_SAU0 ((R_SAU0_Type *)R_SAU0_BASE)
#define R_SAU1 ((R_SAU0_Type *)R_SAU1_BASE)
#define R_SRAM ((R_SRAM_Type *)R_SRAM_BASE)
#define R_SYSTEM ((R_SYSTEM_Type *)R_SYSTEM_BASE)
#define R_TAU ((R_TAU_Type *)R_TAU_BASE)
#define R_TML ((R_TML_Type *)R_TML_BASE)
#define R_TRNG ((R_TRNG_Type *)R_TRNG_BASE)
#define R_UARTA0 ((R_UARTA0_Type *)R_UARTA0_BASE)
#define R_UARTA_CK ((R_UARTA_CK_Type *)R_UARTA_CK_BASE)
#define R_RTC_C ((R_RTC_C_Type *)R_RTC_C_BASE)
