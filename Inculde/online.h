
#ifndef     _ONLINE_H_
#define     _ONLINE_H_


#include    "base.h"

// 내구성 시험
//#define MAX_TEST_NUM    13      // 2공장 고속 S/C 내구성 시험용
#define MAX_TEST_NUM    3
#define     _AUTOPROCCNTMAX_  10

typedef struct
{
	unsigned    int    FKNUM;
    unsigned    int    STN;
    unsigned    int    ROW;
    unsigned    int    BAY;
    unsigned    int    LEV;
    unsigned    int    LOAD;
	
} Proc_TypeDef;


typedef enum _PROC_STEP_LIST_
{
    IDLE,       PRE_MOVE,       PRE_MOVE2,      MOVE,       MOVE_STOP,
	PRE_FK_OUT, FK_OUT,     PRE_FK_LIFT,    	FK_LIFT,    PRE_FK_IN,
	FK_IN,    	CHK_GOX,    FK_AT_HOME,     	FIN
}	PROC_STEP_LIST;

void    CommandLoad(void);
void    CommandSave(void);
uint32_t    CommandExecute(void);
void    ProcClear (uint16_t FKNUM);
void    AutoProc (void);
void    RxInstructionClear(uint16_t FKNUM);
uint32_t ChkTPR (uint32_t TYPE);
void    SetLiftJerkTime(uint16_t TIME);
uint32_t ChkProcStep(void);
uint32_t ChkInhRack(uint32_t ROW, uint32_t BAY, uint32_t LEV);
uint32_t ChkSRack(uint32_t ROW, uint32_t BAY, uint32_t LEV);
uint32_t ChkSRack2(uint32_t ROW, uint32_t BAY, uint32_t LEV);//RHS190510
uint32_t ChkLiftDelay(void);
uint32_t ChkDSTL (void);
void UpdateFkControl(void);
void UpdateFkDlycnt(void);//hsh171015
extern  Proc_TypeDef    Proc[4];
extern  Proc_TypeDef    RxInstruction[4];

extern  uint32_t    ProcStep;
extern  uint32_t    ProcNum;
extern  uint32_t    flg_ReAutoProc;
extern 	int32_t			FkDlyCntd;		//hsh171015

extern  Proc_TypeDef    TestInstruction[MAX_TEST_NUM][4];
extern  uint32_t    DurabilityTest;

extern  uint32_t    LiftMoveCnt[4];
extern  uint32_t    TravMoveCnt[4];
extern  int32_t    LiftMoveMm[4];
extern  int32_t    TravMoveMm[4];
extern  uint16_t    JerkTime[5];
extern 	uint16_t    _SC_MOVE_CNT_ ;
extern  int32_t 	TrOverrunCnt;
extern  int32_t 	FkAutoHomeCnt;
extern  uint32_t    AutoProcCntData[_AUTOPROCCNTMAX_][6];
extern uint16_t		RxTempA,RxTempB,RxTempC,RxTempD;
extern uint16_t 	Stamp_FState[3];
extern int32_t*    pFk1toFk2Mm;       // FK1-FK2 MM
extern uint16_t	SelfTestCnt;
#endif      //_ONLINE_H_
