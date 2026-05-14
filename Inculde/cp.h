
#ifndef     _CP_H_
#define     _CP_H_


#include    "base.h"

#define     SD_SINGLE   0 
#define     SD_TWIN     1 
#define     DD_SINGLE   2 
#define     DD_TWIN     3 
#define     POS3_SINGLE 4 
#define     POS3_TWIN   5


#define     ERR_ON()    GPIOF->ODR &= ~GPIO_Pin_6 
#define     ERR_OFF()   GPIOF->ODR |= GPIO_Pin_6
#define     RDY_ON()    GPIOF->ODR &= ~GPIO_Pin_8    
#define     RDY_OFF()   GPIOF->ODR |= GPIO_Pin_8
#define     WD_TOGGLE() GPIOF->ODR ^= GPIO_Pin_7

// SC_STATE
#define     INIT            (0x00000000)    // I
#define     PRE_MANUAL      (0x00000001)    // M_M_
#define     MANUAL          (0x00000002)    // M
#define     PRE_ONLINE      (0x00000010)    // O_O_
#define     ONLINE          (0x00000020)    // O
#define     FAULT           (0x00000100)    // F
#define     HOME_MODE       (0x00001000)    // H
#define     PRE_FORCED      (0x00010000)    // 
#define     FORCED_MODE     (0x00020000)
#define     SETUP_MODE      (0x00100000)    // S
#define     CALIBRATION     (0x00200000)    // C


// 승강, 주행 위치정보 백업
#define     _LT_POSI_BACKUP_    (RTC->BKP1R)
#define     _TR_POSI_BACKUP_    (RTC->BKP2R)



// SEW INV PARAMETER INDEX
#define     RAMP_FUNCTION   (0x21B80030)    // 8632,0 (0x21B80000 + 0x30)
#define     JERK_TIME       (0x22CA0030)


#define     LED_WD      (StatLED.bit.D00)
#define     LED_ERR     (StatLED.bit.D01)


#define     FK1to2MM    (540)   // FK1, FK2간 거리


#define     FK1     1
#define     FK2     2


// MODE_SEL //기존
/*
#define     JOG_MODE        1
#define     REF_MODE        2
#define     AUTO_MODE       3
#define     CALIB_MODE      4

*/
// MODE_SEL //Drivesync //RHS190829


#define     LIFT_JOG_MODE        1
#define     LIFT_REF_MODE        2
#define     LIFT_AUTO_MODE       3
#define     LIFT_CALIB_MODE      4
//RHS191213
/*
#define     TRAV1_JOG_MODE        1
#define     TRAV1_REF_MODE        2
#define     TRAV1_AUTO_MODE       3
#define     TRAV1_CALIB_MODE      4
*/
  
#define     TRAV1_JOG_MODE        1
#define     TRAV1_REF_MODE        2
#define     TRAV1_AUTO_MODE       3
#define     TRAV1_CALIB_MODE      4

#define     FORK1_JOG_MODE        1
#define     FORK1_REF_MODE        2
#define     FORK1_AUTO_MODE       3
#define     FORK1_CALIB_MODE      4

// 인버터 인터페이스
#ifdef  __USE_MDX
#define     _INV_LIFT_START_            MDX61B.CONTROL1[LIFT].bit.START
#define     _INV_LIFT_STOP_             MDX61B.CONTROL1[LIFT].bit.STOP
#define     _INV_LIFT_MODESEL_          MDX61B.CONTROL1[LIFT].bit.MODE_SEL
#define     _INV_LIFT_RPDSTOP_          MDX61B.CONTROL1[LIFT].bit.RPD_STOP
#define     _INV_LIFT_MTTN_             MDX61B.STATE1[LIFT].bit.MT_TN         //RHS190829
#define     _INV_LIFT_TPR_             MDX61B.STATE1[LIFT].bit.TPR         //RHS190829

#define     _INV_LIFT_JOGP_             MDX61B.CONTROL1[LIFT].bit.JOG_P     
#define     _INV_LIFT_JOGN_             MDX61B.CONTROL1[LIFT].bit.JOG_N
#ifdef  __USE_MDX_FK
#define     _INV_LIFT_MTSEL_            McSel[LIFT]
#else
#define     _INV_LIFT_MTSEL_            Invdummy
#endif
#define     _INV_LIFT_STN_              InvLiftSTN
#define     _INV_LIFT_LSUD_             InvLiftLSUD
#define     _INV_LIFT_HOME_             Invdummy
#define     _INV_LIFT_RESET_            MDX61B.CONTROL1[LIFT].bit.RESET    //MCU_DO.bit.LRST
#define     _INV_LIFT_ERR_              MDX61B.STATE1[LIFT].bit.ERR         //MCU_DI.bit.LFLT
#define     _INV_LIFT_INHB_             MDX61B.CONTROL1[LIFT].bit.CON_INHB
#define     _INV_LIFT_STEPOS1_          MDX61B.STATE1[LIFT].part.POSITION
#define     _INV_LIFT_STESPD1_          MDX61B.STATE2[LIFT].part.SPEED
#define     _INV_LIFT_CTLSPD1_          MDX61B.CONTROL2[LIFT].part.SPEED
#define     _INV_LIFT_LMTSW_            (MDX61B.STATE1[LIFT].bit.LS_CW || MDX61B.STATE1[LIFT].bit.LS_CCW)
#define     _INV_LIFT_INVRD_            MDX61B.STATE1[LIFT].bit.INV_RD
#define 	_INT_LIFT_LMTOFF_			MDX61B.CONTROL1[LIFT].bit.LIMIT_SWOFF
#define 	_INT_LIFT_MAIN_ERR_			MDX61B.STATE3[LIFT].part.MAIN_ERRCODE
#define 	_INT_LIFT_SUB_ERR_			MDX61B.STATE3[LIFT].part.SUB_ERRCODE
#define 	_INT_LIFT_FB_ERR_			MDX61B.STATE3[LIFT].part.FB_ERRCODE

#define     _INV_TRAV1_START_           MDX61B.CONTROL1[TRAV1].bit.START
#define     _INV_TRAV1_STOP_            MDX61B.CONTROL1[TRAV1].bit.STOP
#define     _INV_TRAV1_MODESEL_         MDX61B.CONTROL1[TRAV1].bit.MODE_SEL
#define     _INV_TRAV1_RPDSTOP_         MDX61B.CONTROL1[TRAV1].bit.RPD_STOP
#define     _INV_TRAV1_TPR_             MDX61B.STATE1[TRAV1].bit.TPR         //RHS190829
//#define     _INV_TRAV1_MTTN_            MDX61B.STATE1[TRAV1].bit.MT_TN            //RHS190829
#define     _INV_TRAV1_JOGP_            MDX61B.CONTROL1[TRAV1].bit.JOG_P
#define     _INV_TRAV1_JOGN_            MDX61B.CONTROL1[TRAV1].bit.JOG_N    
#define 	_INT_TRAV1_LMTOFF_			MDX61B.CONTROL1[TRAV1].bit.LIMIT_SWOFF
#define 	_INT_TRAV1_MAIN_ERR_		MDX61B.STATE3[TRAV1].part.MAIN_ERRCODE
#define 	_INT_TRAV1_SUB_ERR_			MDX61B.STATE3[TRAV1].part.SUB_ERRCODE
#define 	_INT_TRAV1_FB_ERR_			MDX61B.STATE3[TRAV1].part.FB_ERRCODE

#ifdef  __USE_MDX_FK
#define     _INV_TRAV1_MTSEL_           McSel[TRAV1]


			//RHS191023
			#define     _INV_FORK1_START_           MDX61B.CONTROL1[FORK1].bit.START
			#define     _INV_FORK1_STOP_            MDX61B.CONTROL1[FORK1].bit.STOP
			#define     _INV_FORK1_MODESEL_         MDX61B.CONTROL1[FORK1].bit.MODE_SEL
			#define     _INV_FORK1_RPDSTOP_         MDX61B.CONTROL1[FORK1].bit.RPD_STOP
			#define     _INV_FORK1_MTTN_            MDX61B.STATE1[FORK1].bit.MT_TN
			#define		_INV_FORK1_IPOSRF_			MDX61B.STATE1[FORK1].bit.IPOS_RF
			#define		_INV_FORK1_TPR_				MDX61B.STATE1[FORK1].bit.TPR
			#define     _INV_FORK1_JOGP_            MDX61B.CONTROL1[FORK1].bit.JOG_P
			#define     _INV_FORK1_JOGN_            MDX61B.CONTROL1[FORK1].bit.JOG_N
			#define     _INV_FORK1_MTSEL_           Invdummy
			#define     _INV_FORK1_HOME_            Invdummy
			#define     _INV_FORK1_RESET_           MDX61B.CONTROL1[FORK1].bit.RESET
			#define     _INV_FORK1_ERR_             MDX61B.STATE1[FORK1].bit.ERR
			#define     _INV_FORK1_INHB_            MDX61B.CONTROL1[FORK1].bit.CON_INHB
			#define 	_INT_FORK1_MAIN_ERR_		MDX61B.STATE3[FORK1].part.MAIN_ERRCODE
			#define 	_INT_FORK1_SUB_ERR_			MDX61B.STATE3[FORK1].part.SUB_ERRCODE
			#define 	_INT_FORK1_FB_ERR_			MDX61B.STATE3[FORK1].part.FB_ERRCODE


			#define     _INV_FORK1_STEPOS1_         MDX61B.STATE1[FORK1].part.POSITION
			#define     _INV_FORK1_STESPD1_         MDX61B.STATE2[FORK1].part.SPEED

			#define     _INV_FORK1_CTLSPD1_         MDX61B.CONTROL2[FORK1].part.SPEED
			#define     _INV_FORK1_INVRD_           MDX61B.STATE1[FORK1].bit.INV_RD
			
			//RHS191023
			#define     _INV_FORK2_START_           MDX61B.CONTROL1[FORK2].bit.START
			#define     _INV_FORK2_STOP_            MDX61B.CONTROL1[FORK2].bit.STOP
			#define     _INV_FORK2_MODESEL_         MDX61B.CONTROL1[FORK2].bit.MODE_SEL
			#define     _INV_FORK2_RPDSTOP_         MDX61B.CONTROL1[FORK2].bit.RPD_STOP
			#define     _INV_FORK2_MTTN_            MDX61B.STATE1[FORK2].bit.MT_TN
			#define		_INV_FORK2_IPOSRF_			MDX61B.STATE1[FORK2].bit.IPOS_RF
			#define		_INV_FORK2_TPR_				MDX61B.STATE1[FORK2].bit.TPR
			#define     _INV_FORK2_JOGP_            MDX61B.CONTROL1[FORK2].bit.JOG_P
			#define     _INV_FORK2_JOGN_            MDX61B.CONTROL1[FORK2].bit.JOG_N
			#define     _INV_FORK2_MTSEL_           Invdummy
			#define     _INV_FORK2_HOME_            Invdummy
			#define     _INV_FORK2_RESET_           MDX61B.CONTROL1[FORK2].bit.RESET//MCU_DO.bit.F1RST
			#define     _INV_FORK2_ERR_             MDX61B.STATE1[FORK2].bit.ERR//!MCU_DI.bit.F1FLT
			#define     _INV_FORK2_INHB_            MDX61B.CONTROL1[FORK2].bit.CON_INHB
			#define     _INV_FORK2_STEPOS1_         MDX61B.STATE1[FORK2].part.POSITION
			#define     _INV_FORK2_STESPD1_         MDX61B.STATE2[FORK2].part.SPEED
			#define     _INV_FORK2_CTLSPD1_         MDX61B.CONTROL2[FORK2].part.SPEED
			//#define     _INV_FORK1_LMTSW_          (MDX61B.STATE1[FORK1].bit.LS_CW || MDX61B.STATE1[FORK1].bit.LS_CCW)
			#define     _INV_FORK2_INVRD_           MDX61B.STATE1[FORK2].bit.INV_RD
			#define 	_INT_FORK2_MAIN_ERR_		MDX61B.STATE3[FORK2].part.MAIN_ERRCODE
			#define 	_INT_FORK2_SUB_ERR_			MDX61B.STATE3[FORK2].part.SUB_ERRCODE
			#define 	_INT_FORK2_FB_ERR_			MDX61B.STATE3[FORK2].part.FB_ERRCODE

#else
#define     _INV_TRAV1_MTSEL_           Invdummy
#endif
#define     _INV_TRAV1_HOME_            Invdummy
#define     _INV_TRAV1_RESET_           MDX61B.CONTROL1[TRAV1].bit.RESET     //MCU_DO.bit.T1RST
#define     _INV_TRAV1_ERR_             MDX61B.STATE1[TRAV1].bit.ERR            //MCU_DI.bit.T1FLT
#define     _INV_TRAV1_INHB_            MDX61B.CONTROL1[TRAV1].bit.CON_INHB
#define     _INV_TRAV1_STEPOS1_         MDX61B.STATE1[TRAV1].part.POSITION
#define     _INV_TRAV1_STESPD1_         MDX61B.STATE2[TRAV1].part.SPEED
#define     _INV_TRAV1_CTLSPD1_         MDX61B.CONTROL2[TRAV1].part.SPEED
#define     _INV_TRAV1_LMTSW_          (MDX61B.STATE1[TRAV1].bit.LS_CW || MDX61B.STATE1[TRAV1].bit.LS_CCW)
#define     _INV_TRAV1_INVRD_           MDX61B.STATE1[TRAV1].bit.INV_RD
#define     _INV_TRAV2_ERR_             MCU_DI.bit.T2FLT
#define     _INV_TRAV2_RESET_           MDX61B.CONTROL1[TRAV2].bit.RESET    
//#define     _INV_TRAV2_RESET_           MCU_DO.bit.T2RST

#else
#define     _INV_LIFT_START_            HIMC[LIFT].CONTROL1.bit.START
#define     _INV_LIFT_STOP_             HIMC[LIFT].CONTROL1.bit.STOP
#define     _INV_LIFT_MODESEL_          HIMC[LIFT].CONTROL1.bit.MODE_SEL
#define     _INV_LIFT_RPDSTOP_          HIMC[LIFT].CONTROL1.bit.RPD_STOP
#define     _INV_LIFT_MTTN_             HIMC[LIFT].STATE3.bit.MT_TN
#define     _INV_LIFT_JOGP_             HIMC[LIFT].CONTROL1.bit.JOG_P
#define     _INV_LIFT_JOGN_             HIMC[LIFT].CONTROL1.bit.JOG_N
#define     _INV_LIFT_MTSEL_            HIMC[LIFT].CONTROL1.bit.MT_SEL
#define     _INV_LIFT_STN_              HIMC[LIFT].CONTROL1.bit.STN
#define     _INV_LIFT_LSUD_             HIMC[LIFT].CONTROL1.bit.LSUD
#define     _INV_LIFT_HOME_             HIMC[LIFT].CONTROL1.bit.HOME
#define     _INV_LIFT_RESET_            HIMC[LIFT].CONTROL1.bit.RESET
#define     _INV_LIFT_ERR_              HIMC[LIFT].STATE3.bit.ERR
#define     _INV_LIFT_INHB_             HIMC[LIFT].CONTROL1.bit.CON_INHB
#define     _INV_LIFT_STEPOS1_          HIMC[LIFT].STATE3.part.POS_M1
#define     _INV_LIFT_STESPD1_          HIMC[LIFT].STATE3.part.SPD_M1
#define     _INV_LIFT_CTLSPD1_          HIMC[LIFT].CONTROL1.part.SPD_M1
#define     _INV_LIFT_LMTSW_            HIMC[LIFT].STATE3.bit.LMT_SW
#define     _INV_LIFT_INVRD_            HIMC[LIFT].STATE3.bit.INV_RD


#define     _INV_TRAV1_START_           HIMC[TRAV1].CONTROL1.bit.START
#define     _INV_TRAV1_STOP_            HIMC[TRAV1].CONTROL1.bit.STOP
#define     _INV_TRAV1_MODESEL_         HIMC[TRAV1].CONTROL1.bit.MODE_SEL
#define     _INV_TRAV1_RPDSTOP_         HIMC[TRAV1].CONTROL1.bit.RPD_STOP
#define     _INV_TRAV1_MTTN_            HIMC[TRAV1].STATE3.bit.MT_TN
#define     _INV_TRAV1_JOGP_            HIMC[TRAV1].CONTROL1.bit.JOG_P
#define     _INV_TRAV1_JOGN_            HIMC[TRAV1].CONTROL1.bit.JOG_N
#define     _INV_TRAV1_MTSEL_           HIMC[TRAV1].CONTROL1.bit.MT_SEL
#define     _INV_TRAV1_HOME_            HIMC[TRAV1].CONTROL1.bit.HOME
#define     _INV_TRAV1_RESET_           HIMC[TRAV1].CONTROL1.bit.RESET
#define     _INV_TRAV1_ERR_             HIMC[TRAV1].STATE3.bit.ERR
#define     _INV_TRAV1_INHB_            HIMC[TRAV1].CONTROL1.bit.CON_INHB
#define     _INV_TRAV1_STEPOS1_         HIMC[TRAV1].STATE3.part.POS_M1
#define     _INV_TRAV1_STESPD1_         HIMC[TRAV1].STATE3.part.SPD_M1
#define     _INV_TRAV1_CTLSPD1_         HIMC[TRAV1].CONTROL1.part.SPD_M1
#define     _INV_TRAV1_LMTSW_           HIMC[TRAV1].STATE3.bit.LMT_SW
#define     _INV_TRAV1_INVRD_           HIMC[TRAV1].STATE3.bit.INV_RD

#endif

#ifdef  __USE_STMC
            // STMC (MITSUBISHI J#3)
#define     _FK1_MT_TN_                 Invdummy
#define     _FK1_RD_                    STMC_DI.bit.FK1_RD
#define     _FK2_MT_TN_                 Invdummy
#define     _FK2_RD_                    STMC_DI.bit.FK2_RD
#endif

#ifdef __USE_HIMC
            // HIMC
#define     _FK1_MT_TN_                 HIMC[TRAV1].STATE4.bit.FK_MT_TN
#define     _FK1_RD_                    HIMC[TRAV1].STATE4.bit.FK_RD
#define     _FK2_MT_TN_                 HIMC[LIFT].STATE4.bit.FK_MT_TN
#define     _FK2_RD_                    HIMC[LIFT].STATE4.bit.FK_RD
#endif


typedef enum
{
    SS_AT_H,    SS_AT_M,    SS_MA_M,    SS_MA_L,    SS_FCD,     SS_HOME1,    SS_HOME2,   SS_EMG,
    SS_CREEP,   SS_HOME12,  SS_HOME2C
    
} SpeedSet_TypeDef;

typedef enum
{
    
    AT_H,   AT_M,   EMG_H,  EMG_M
} DecMm_TypeDef;

typedef union
{
    uint8_t     all;
    struct
    {
        uint8_t     D00     : 1;
        uint8_t     D01     : 1;
        uint8_t     D02     : 1;        
        uint8_t     D03     : 1;
        uint8_t     D04     : 1;
        uint8_t     D05     : 1;
        uint8_t     D06     : 1;
        uint8_t     D07     : 1;        
    }bit;
} Byte_TypeDef;



typedef struct
{
    int32_t     TYPE;
    int32_t     ROW;
    int32_t     TRAV_MM;
    int32_t     LIFT_MM;
    int32_t     INTERLOCK;
} STN_TypeDef;

typedef struct
{
    int32_t*    TYPE;
    int32_t*    ROW;
    int32_t*    TRAV_MM;
    int32_t*    LIFT_MM;
    int32_t*    INTERLOCK;
} pSTN_TypeDef;

typedef struct
{
    int                 CODE;
    int                 SPEED;
    float               fACC;
    float               fDEC;

#ifdef  __USE_MDX
    float               fJT;        // SEW MDX
    int                 ACC_MSEC;   // SEW MDX
    int                 DEC_MSEC;   // SEW MDX
#else
    unsigned    int     ACC;        // HIMC
    unsigned    int     DEC;        // HIMC
    unsigned    int     JTACC;      // HIMC
    unsigned    int     JTDEC;      // HIMC
    float               fJTACC;     // HIMC
    float               fJTDEC;     // HIMC
#endif
}   SPD_TypeDef;


typedef union
{
    uint16_t    all;
    struct
    {
        // CN17
        uint16_t    MD_ARM      : 1;    // MX0
        uint16_t    MTS_ON      : 1;    // MX1
        uint16_t    TS_ON       : 1;    // MX2
        uint16_t    TS_ENB      : 1;    // MX3
        uint16_t    KEY_INSP    : 1;    // MX4
        uint16_t    KEY_AUTO    : 1;    // MX5
        uint16_t    EST         : 1;    // MX6
        uint16_t    LDT         : 1;    // MX7
#ifdef  __USE_MDX
    #ifdef  __USE_STMC        
        // CN18
        uint16_t    M_EST       : 1;    // MX8
        uint16_t    M_KEYSW     : 1;    // MX9
        uint16_t    MI_FLT      : 1;    // MX10
        uint16_t    MX11        : 1;    // MX11
        uint16_t    MX12        : 1;    // MX12
        uint16_t    LFLT        : 1;    // MX13
        uint16_t    T1FLT       : 1;    // MX14
        uint16_t    T2FLT       : 1;    // MX15
    #endif
    #ifdef __USE_MDX_FK       
        // CN18
//        uint16_t    PRDY        : 1;    // MX8        //RHS190828
        uint16_t    INCLFLT        : 1;    // MX8       // 231205 INCLFLT -> GOV
        uint16_t    MX9         : 1;    // MX9      //CJ제일제장 광모뎀 차단 PNP타입
        uint16_t    LST         : 1;    // MX10
        uint16_t    TST         : 1;    // MX11
        uint16_t    LFLT        : 1;    // MX12      //RHS190828
        uint16_t    T1FLT        : 1;    // MX13
        uint16_t    T2FLT       : 1;    // MX14
        uint16_t    F1FLT       : 1;    // MX15
    #endif
#endif
#ifdef __USE_HIMC               
        // CN18
        uint16_t    M_EST       : 1;    // MX8      // 점검용 케이지 E-STOP
        uint16_t    M_KEYSW     : 1;    // MX9      // 점검용 케이지 KEY-SWITCH
        uint16_t    MI_FLT      : 1;    // MX10     // 점검용 케이지 인버터 에러
        uint16_t    MX11        : 1;    // MX11
        uint16_t    LFLT        : 1;    // MX12
        uint16_t    MX13        : 1;    // MX13
        uint16_t    T1FLT       : 1;    // MX14
        uint16_t    T2FLT       : 1;    // MX15
#endif        
    }bit;
} MCUDI_TypeDef;


typedef union
{
    uint16_t    all;
    struct
    {
        // CN19
        uint16_t    LP_RED      : 1;    // MY0
        uint16_t    LP_YEL      : 1;    // MY1
        uint16_t    LP_GRN      : 1;    // MY2
        uint16_t    LP_BZ       : 1;    // MY3

#ifdef  __USE_MDX_FK
        // CN20
        uint16_t    LIHB        : 1;    // MY4
        //직접 모든 인버터 리셋
        //uint16_t    LEN         : 1;    // MY5    //RHS190829    
        uint16_t    PRURUN      : 1;    // MY5      //롯데푸드 냉동타입 호환    
        uint16_t    ALLRST      : 1;    // MY6    //RHS190803        
        
        
//        uint16_t    LFSPD1      : 1;    // MY5
//        uint16_t    LFSPD2      : 1;    // MY6
        uint16_t    INCLSTR     : 1;    // MY7   //RHS190826
        
        // CN21
        uint16_t    T1IHB       : 1;    // MY8
        uint16_t    T1FSPD1     : 1;    // MY9
        uint16_t    T1FSPD2     : 1;    // MY10
        uint16_t    T1PSC       : 1;    // MY11      
#else   
        // CN20
        uint16_t    LIHB        : 1;    // MY4
        uint16_t    LEN         : 1;    // MY5
        uint16_t    LRST        : 1;    // MY6
        uint16_t    MY7         : 1;    // MY7
        
        // CN21
        uint16_t    T1IHB       : 1;    // MY8
        uint16_t    T1EN        : 1;    // MY9
        uint16_t    T1RST       : 1;    // MY10
        uint16_t    MY11        : 1;    // MX11
#endif        
        // CN21     
        uint16_t    T2IHB       : 1;    // MY12
        uint16_t    F1IHB       : 1;    // MY13		//RHS210328
        uint16_t    F2IHB       : 1;    // MY14
        uint16_t    MY15        : 1;    // MX15       
    }bit;
} MCUDO_TypeDef;


void     timer_2ms (void);
void     timer_10ms (void);
void     timer_50ms (void);
void     timer_200ms (void);


void     init_PosNum (void);

void     UpdateStopPos (void);
void     UpdatePosNum (void);
void     AutoProc (void);
void UpdateBDI(void);
void UpdateBDO(void);
void ForcedMode (uint16_t mode);
void FaultRaise(uint16_t FltCode, uint16_t FltSubCode);
void RACK_Create(void);
void STN_Create(void);
void FaultReset(void);
//void RxInstructionClear(void);
void RxInstructionClear(uint16_t FKNUM);
uint32_t ChkTPR (uint32_t TYPE);
void UpdateTsdata (void);
void mcu_ready_clear(void);//RHS190320
void UpdateSpdset (void);
void Update8BITInterlock (void);
void UpdateSensorMask (void);
void UpdateRequest (void);
void UpdateLP (void);
void UpdateGcpCon (void);
void HomeOperation_Lift_DogType (void);
void HomeOperation_Trav_DogType (void);
void HomeOperation_Lift_PosSenType (void);
void HomeOperation_Trav_PosSenType (void);

void ChkDecSensor (void);
uint32_t ChkPosiDataChksum(void);
void ChkHomeCmd (void);
void mcu_ready_set(void);
void ChkSwLmt (void);
void ChkRackData (void);
void UpdateHpChk (void);
void UpdateUpBrake(void);//RHS171015

extern int32_t flg_boot;
extern  SPD_TypeDef SpdSet[5][11];	//RHS210329
extern  SPD_TypeDef SpdData[5];//RHS210329
extern  uint32_t    TsRxCnt;
extern  int32_t     LTINV_PositionOffset;

extern  MCUDI_TypeDef   MCU_DI;
extern  MCUDO_TypeDef   MCU_DO;



extern  Byte_TypeDef     StatLED;
extern  Byte_TypeDef     ModeDIPSW;
extern  uint16_t Old_STMC_DO;
//extern  pSTN_TypeDef    pSTN_INFO[18+1];
extern  STN_TypeDef     STN_INFO[18+1];

extern  int32_t*    pLmtSwFlt;
extern  int32_t*    pflg_REQUEST;
extern  int32_t*    pFk1HomeStopCnt;
extern  int32_t*    pFk2HomeStopCnt;
extern  int32_t*    pFoklrType;
extern  int32_t*    pStnItlType;
extern  int32_t*    pStnDstlrFlt;
extern  int32_t*    pHomeRtnFlt;
extern	int32_t*	pLtCreepStopDly;
extern	int32_t*	pLtCreepStopDly2;
extern	int32_t* pLtHysteresis;	//RHS171007
extern	int32_t* pTrHysteresis;	//RHS171007

extern uint16_t			Fork1Dir;
extern uint16_t			Fork2Dir;
extern uint16_t 		ForkSel;
extern uint16_t 		FkManCmdStop;
extern uint16_t 		ForkSpd;
extern uint32_t    	HomeRtnFltCode;
extern int32_t			UBkStep;	//RHS171015
extern int32_t      POS_STATE[5];		//RHS210328
extern int32_t      POS_CONTROL[5];		//RHS210328

extern  int32_t*    pScId;
extern  int32_t*    pGroupNum;
extern  int32_t*    pProjNum;
extern  int32_t*    pCtrlType[2];
extern  int32_t*    pFkDlyCnt1;
extern  int32_t*    pFkDlyCnt2;
extern  int32_t*    pFkDlyCnt3;
//extern  int32_t*    pLtSwLmt_HP;
//extern  int32_t*    pLtSwLmt_OP;
//extern  int32_t*    pTrSwLmt_HP;
//extern  int32_t*    pTrSwLmt_OP;
extern  int32_t*    pSwLmt_HP[2];
extern  int32_t*    pSwLmt_OP[2];

extern  int32_t    Lift_MaxMm;
extern  int32_t    Lift_MinMm;
extern  int32_t    Trav_MaxMm;
extern  int32_t    Trav_MinMm;

extern  int32_t*    pLift_UpPosMm;
extern  int32_t*    pLift_DnPosMm;
extern  int32_t*    pPosDogChk;
extern	int32_t*	pBayNumOffset;
extern	int32_t*	pLevNumOffset;
extern  int32_t*    pLsudType;

extern  int32_t*    pflg_FkType ;
extern  int32_t*    pGcpCommType;

extern  int32_t    LevNum;
extern  int32_t    BayNum;

extern  uint16_t    flg_LUPos;
extern  uint16_t    flg_LDPos;
extern  uint16_t    flg_TPos;
extern  uint16_t    flg_LStn,flg_Lstn2;
extern  uint16_t    flg_TStn;
extern  uint16_t    flg_LRack;
extern  uint16_t    flg_TRack;
extern  uint16_t    StnNum[18];
extern  uint16_t    flg_TStn_Stop; //RHS190809
extern  uint16_t    flg_LStn_Stop; //RHS190809
extern  uint16_t    Stn_Pos_Num; //RHS190809
extern  uint16_t    flg_LUPos2;
extern  uint16_t    flg_LDPos2;
extern  uint16_t    flg_TPos2;

extern  uint32_t    flgPDT;

//extern  int32_t    LIFT_MM[];
//extern  int32_t    TRAV_MM[];
extern  int32_t     POSI_MM[2][99 + 1];
extern  int32_t*    pPosiNumMax[2];
extern  int32_t*    pChk_HnetFlt;

extern  uint32_t    SC_STATE;

extern  uint32_t    flg_RXCom;
//extern  uint32_t    STN_MAX;
extern int32_t*     pSTN_MAX;
extern int32_t*     pINHRACK_MAX;
extern int32_t*     pSRACK_MAX;
//extern  int32_t     LEV_MIN;
//extern  int32_t     BAY_MIN;
extern  int32_t     PosiNumMin[2];
extern  int32_t     PosiHysteresis[2];
extern  int32_t     PosiTolerance2[2];
extern  uint32_t    ProcStep;
extern  uint32_t    ProcNum;
extern  int32_t*    pflg_ETHERNET;
extern  int32_t*    pTsEnb;
extern  int32_t*    pUseTrav2;
extern  int32_t*    pPosiTolerance[3];
extern  int32_t*    pPosiOffset[2];
extern  int32_t*    pCreepSpd[2];
extern  int32_t*    pCreepDec[2];
extern  int32_t*    pCreepMm[2];
extern  int32_t*    pAddLoadMm[2]; 

extern  int32_t*    pflg_SetupMode;
extern  uint16_t 	CVOK[8];
extern  uint16_t 	CVNO[8];

extern	uint32_t	LtHomeStep;
extern	uint32_t	TrHomeStep;
extern  uint32_t    GcpRxCnt;
extern  uint32_t    ST_FCLR12;
extern  uint32_t    ST_GOX12;

extern uint32_t TestNum;
extern uint16_t flg_ForcedMode;


extern  uint32_t    ConstVelMinMM[2][2];    // 테스트
extern  float       ConstVelt1[2][2];
extern  float       ConstVelt3[2][2];
extern  float       ConstVels1[2][2];
extern  float       ConstVels3[2][2];
extern  float       fLtJerkTime;
extern  float       fTrJerkTime;
extern  uint16_t     uLtJerkTime1;
extern  uint16_t     uLtJerkTime2;
extern  uint16_t     uTrJerkTime;


extern  uint32_t    PosChk[2];
extern  uint32_t    HpChk[2];
extern  uint32_t    HpChkFk;
extern  int32_t*    pCalibCmd[2];
extern  uint32_t 	LtCalibStep;  
extern  uint32_t 	TrCalibStep;
extern  int32_t*    pRpmMpm[2];
extern	int32_t*	pPositionGain[3];//RHS221209

extern	int32_t		flgLDT;
extern  uint32_t    flgInitPosNum;
extern	int32_t		flgOutTestMode;
extern  int32_t     Invdummy;

extern  int32_t NoChkHnetFlt;
extern  uint32_t    flgEthInt;

extern  int32_t*    pIPAddr;
extern  int32_t*    pNMAddr;
extern  int32_t*    pGWAddr;
extern  int32_t*    pEthPort;
extern  int32_t*    pDestIPAddr; 
extern  int32_t*    pDriveIPAddr; 
extern  int32_t*    pTouchIPAddr; 

extern  int32_t     cntProcStep;			//RHS200904
extern  int32_t     InvConStop[5];			//RHS210328
extern  int32_t     InvConStopStart[5];
extern  int32_t     InvLiftLSUD;
extern  int32_t     InvLiftSTN;
extern uint16_t 	flg_Stn_Part,flg_LRack_Part;  	//RHS200220
extern uint16_t    _INV_TRAV1_MTTN_;       	//RHS190829
extern  int32_t*    pChk_AT_FK_DIR ;
extern uint32_t    TEMP_[10];
extern	int32_t*    pLift_UpPosMm_VRT;
extern uint16_t		flg_LRack_level;
//extern uint16_t    _INV_LIFT_MTTN_;       //RHS190829
extern int32_t*    	pSelfTestMode;       	// SELF TEST MODE
extern int32_t*		pSelfTestCnt;			// SELF TEST CNT
extern int32_t*    pLift_StnUpPosMm;		//RHS220329
extern int32_t*    pLift_StnDnPosMm;
extern	uint16_t flgCycleStop;				//RHS221216
extern float invPosiGain[3];
extern uint16_t invPosiTolerance[3];
extern	int32_t*	pflgAbnormalInit;       // 비정상 INIT	//RHS220318

#endif      //_CP_H_
