#ifndef	_FORK_H_
#define	_FORK_H_

#include    "base.h"

#define     AX0     1
#define     AX1     2
#define     AX0_1   3


typedef enum
{
    FK_IDLE,    FK_HOME,    FK_MANUAL,  FK_AUTO    
} FK_STAT;

typedef enum
{
    dummy_fktype,      SS_FK_AT_H,     SS_FK_AT_M,     SS_FK_MA,   SS_FK_FCD,  SS_FK_HOME
} SpeedSet_Fork_TypeDef;


extern  int32_t *pFKUS_AH, *pFKLS_AH, *pFKACC_AH, *pFKDEC_AH, *pFKJT_AH;
extern  int32_t *pFKUS_AM, *pFKLS_AM, *pFKACC_AM, *pFKDEC_AM, *pFKJT_AM;
extern  int32_t *pFKUS_MA, *pFKLS_MA, *pFKACC_MA, *pFKDEC_MA, *pFKJT_MA;
extern  int32_t *pFKUS_FCD, *pFKLS_FCD, *pFKACC_FCD, *pFKDEC_FCD, *pFKJT_FCD;
extern  int32_t *pFKUS_HOME, *pFKLS_HOME, *pFKACC_HOME, *pFKDEC_HOME, *pFKJT_HOME;
extern  int32_t *pFK_STROKE_AT_H, *pFK_STROKE_AT_M;
extern  int32_t *pRATE_FK_MPM, *pRATE_FK_RPM;
extern  int32_t *pFK_STROKE_AT_H_DD, *pFK_STROKE_AT_M_DD;


extern uint16_t	FK_STATE;
extern uint32_t flg_InitMKY44;



extern uint16_t    FkHomeStep;
extern uint16_t    FkAutoStep;
extern uint32_t flg_ResetLPC_PPC;

extern uint16_t Mky44Discon;

uint32_t write_access_trigger(uint16_t byTMC_NUM, uint16_t byMCW_NUM);
uint32_t read_access_trigger(uint16_t byTMC_NUM, uint16_t byMCW_NUM);
uint16_t GO(void);
#ifndef  __USE_STMC
void ForkProc(void);
#endif


#endif	// _FORK_H_

/*==================================================================================================
	End of file.
===================================================================================================*/
