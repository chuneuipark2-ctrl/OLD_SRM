#ifndef	_STMC_H_
#define	_STMC_H_

#include    "base.h"

#define     AX0     1
#define     AX1     2
#define     AX0_1   3

#define     FK1     1
#define     FK2     2

#define     _FK_SON_OFF_CNT_    500

typedef union
{
    uint8_t    all;
    struct
    {
        uint8_t     FORK1 : 4;
        uint8_t     FORK2 : 4;
    } part;
    struct
    {
        uint8_t     FK1_EM      : 1;
        uint8_t     FK1_SON     : 1;
        uint8_t     FK1_CR      : 1;
        uint8_t     FK1_RES     : 1;
        uint8_t     FK2_EM      : 1;
        uint8_t     FK2_SON     : 1;
        uint8_t     FK2_CR      : 1;
        uint8_t     FK2_RES     : 1;
    } bit;
} STMCDO_TypeDef;

typedef union
{
    uint8_t    all;
    struct
    {
        uint8_t     FK1_STATE : 4;
        uint8_t     FK2_STATE : 4;
    } part;
    struct
    {
        uint8_t     FK1_ALM     : 1;
        uint8_t     FK1_ZSP     : 1;
        uint8_t     FK1_INP     : 1;
        uint8_t     FK1_RD      : 1;
        uint8_t     FK2_ALM     : 1;
        uint8_t     FK2_ZSP     : 1;
        uint8_t     FK2_INP     : 1;
        uint8_t     FK2_RD      : 1;
    } bit;
} STMCDI_TypeDef;



// 포크운전 관련 변수 (테스트)
/*
//#define MAX_FORK_MPM      (50.)         // [mpm]
#define MAX_FORK_MPM        (80.)
//#define MAX_FORK_RPM      (3593.8)      // [rpm]
//#define MAX_FORK_RPM      (3713.615339)
//#define MAX_FORK_RPM      (4312.56) // 60mpm 일때
//#define MAX_FORK_RPM        (5031.32)   // 70mpm
#define MAX_FORK_RPM        (5750.08)   // 80mpm
#define MAX_STMC_PPS      (12500.)      // [pps]
#define FK_MM2PULSE       (MAX_STMC_PPS * 60. / (MAX_FORK_MPM * 1000.)) // [pulse/mm]
#define FK_MPM2PPS        ((MAX_STMC_PPS) / (MAX_FORK_MPM))
#define FK_MPS2toPPS2     ((MAX_STMC_PPS) / (MAX_FORK_MPM / 60.))   // [m/s2] -> [p/s2]
#define FK_PULSE2MM       (1. / FK_MM2PULSE)
*/
// #define FK1STROKE_L (775.) // [mm]
// #define FK1STROKE_R (775.) // [mm]
// #define FK2STROKE_L (775.) // [mm]
// #define FK2STROKE_R (775.) // [mm]

// #define FKUS1   (15.)    // [mpm] 수동 속도
// #define FKLS1   (1.)     // [mpm] Creep 속도
// #define FKACC1  (2.)     // [mps2]
// #define FKDEC1  (2.)     // [mps2]

// #define FKUS2   (40.)    // [mpm] 자동 (화물 유) 속도
// #define FKLS2   (1.)     // [mpm] Creep 속도
// #define FKACC2  (1.5)     // [mps2]
// #define FKDEC2  (1.5)     // [mps2]

// #define FKUS3   (50.)    // [mpm] 자동 (화물 무) 속도
// #define FKLS3   (1.)     // [mpm] Creep 속도
// #define FKACC3  (2.)    // [mps2]
// #define FKDEC3  (2.)    // [mps2]

// #define FKUS4   (5.)    // [mpm] 강제모드/원점복귀 속도
// #define FKLS4   (1.)     // [mpm] Creep 속도
// #define FKACC4  (1.)    // [mps2]
// #define FKDEC4  (1.)    // [mps2]







extern uint32_t flg_InitMKY44;
extern  int32_t FkSonOffCnt;

extern  int16_t FK1STRK_L_P;
extern  int16_t FK1STRK_R_P;
extern  int16_t FK2STRK_L_P;
extern  int16_t FK2STRK_R_P;

extern int16_t Fk1LPC; 
extern int16_t Fk2LPC;
extern int16_t Fk1PPC; 
extern int16_t Fk2PPC;

extern uint16_t    FkHomeStep;
extern uint32_t flg_ResetLPC_PPC;

extern  STMCDO_TypeDef     STMC_DO;
extern  STMCDI_TypeDef     STMC_DI;

extern uint16_t Mky44Discon;

uint32_t write_access_trigger(uint16_t byTMC_NUM, uint16_t byMCW_NUM);
uint32_t read_access_trigger(uint16_t byTMC_NUM, uint16_t byMCW_NUM);
uint16_t InitMKY44_MC02A (void);
uint16_t ResetMKY44_MC02A(void);
uint16_t GO(void);
void ForkStop(void);
#ifdef  __USE_STMC
void Mky44Proc(void);
#endif
uint8_t UpdateSTMC_DI(void);
void UpdateSTMC_DO(uint8_t DO1);
void UpdateSTMC_LPC(void);
void StopFork (uint16_t Type);
uint16_t ResetLPC_PPC (void);



#endif	// _STMC_H_

/*==================================================================================================
	End of file.
===================================================================================================*/
