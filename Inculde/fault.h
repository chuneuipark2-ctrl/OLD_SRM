
#ifndef     _FAULT_H_
#define     _FAULT_H_

#include "base.h"


void FaultRaise(uint16_t Code, uint16_t SubCode);
void FaultReset(void);
int32_t MdxFltRst (uint16_t INV);
void HimcFltRst (void);
void INCLFltRst(void);//RHS190829
extern  uint32_t    flg_FAULT;
extern  uint32_t    FltCode;
extern  uint32_t    FltSubCode;
extern  uint16_t    FltRstStep;
extern  int32_t     LtIntFltRstStep;        //hsh180704
extern  int32_t     TrIntFltRstStep;        //hsh180704
extern  uint32_t    FaultState[10+1][30];

#endif      //_FAULT_H_
