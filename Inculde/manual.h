
#ifndef     _MANUAL_H_
#define     _MANUAL_H_

#include "base.h"


typedef union
{
	uint32_t	all;
	struct
	{
		uint32_t	MOVEKEY	:	16;
		uint32_t	FUNCKEY	:	16;
	}part;
	struct
	{
		uint32_t	FWDLS		:	1;
		uint32_t	FWDMS		:	1;
		uint32_t	REVLS		:	1;
		uint32_t	REVMS		:	1;
		uint32_t	DNLS		:	1;
		uint32_t	DNMS		:	1;
		uint32_t	UPLS		:	1;
		uint32_t	UPMS		:	1;
		uint32_t	FK1L		:	1;
		uint32_t	FK1R		:	1;
		uint32_t	FK2L		:	1;
		uint32_t	FK2R		:	1;
		uint32_t	rsvd1		:	4;
		
		uint32_t	FORCED	:	1;
		uint32_t	START		:	1;
		uint32_t	RESET		:	1;
		uint32_t	GOHOME	:	1;
		uint32_t	rsvd		:	12;
	}bit;
}MANCMD_TypeDef;



void ManualHandler (void);
void LtManualOperation (void);
void TrManualOperation (void);
void LtManualOperation2 (void);
void TrManualOperation2 (void);
void LtManualOperation3 (void);
void TrManualOperation3 (void);
void FkManualOperation(void);
void SetFkOutPosMm (void);
void ManualOperation_SetupMode (void);
void LtManualOperation_MdxDog1 (void);
void LtManualOperation_MdxDog2 (void);
void LtManualOperation_MdxDog3 (void);


extern  MANCMD_TypeDef      OnManCmd;
extern  MANCMD_TypeDef      OffManCmd;
extern  MANCMD_TypeDef      NewManCmd;
extern  MANCMD_TypeDef      ManCmd;

extern  int32_t GcpManuCmd;
extern uint32_t Temp_FK_MODE,	_Temp_FK_MODE_, IniFkMode;
extern uint16_t cannotMoveFk;
#endif      //_MANUAL_H_
