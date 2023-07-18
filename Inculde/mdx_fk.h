#ifndef	_MDX_FK_H_
#define	_MDX_FK_H_

#include    "base.h"


#ifdef __USE_MDX_FK
void ForkProc_Mdx (void);
void MdxFkProc(void);
void Fork_Drive_Mdx (void);
void ForkAxisReference (void);				//RHS221227
uint32_t    ChkFkSpdDir (uint32_t FKNUM);
uint32_t    ChkFkSpdDirDD (uint32_t   FKNUM);
uint32_t    ChkFkSpdDirDDAuto (uint32_t   FKNUM);
void UpdateFkStopPos (void);
void   UpdateFkEnc(void);
int32_t ChkFkPosFlt (uint32_t FK_START_POS, uint32_t FK_STRK_SPD_STOPSEN, uint32_t  FK_DIR);

extern  control3_ST MdxFkControl[2];
extern  int32_t     FkEncData;
extern  float       FkEncMm;
extern  int32_t *pFK_ENC_CTRL;
extern  int32_t     Fk1EncData;
extern  float       Fk1EncMm;
extern  int32_t     Fk1EncPos,Fk2EncPos;
extern uint16_t FkManuStep;
#endif

#endif	// _MDX_FK_H_

/*==================================================================================================
	End of file.
===================================================================================================*/
