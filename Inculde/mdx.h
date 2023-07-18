#ifndef     _MDX_H_
#define     _MDX_H_


#include    "base.h"

#define ENC_PPR     1024

#define _CNT_MCCHGT_    40
#define _CNT_MCRDYT_    50
#define _CNT_MCFLTT_    500

typedef enum _MDX_DATA_LIST_
{
    MDX_ITEM_DUMMY,                 // 0
    MDX_ITEM_JERKTIME,
    MDX_ITEM_RAMP_T11_DOWN_CW,
    MDX_ITEM_RAMP_T11_DOWN_CCW,
    MDX_ITEM_STOP_RAMP_T13,
    MDX_ITEM_EMG_RAMP_T14,
    MDX_ITEM_SW_LIMIT_CCW,
    MDX_ITEM_SW_LIMIT_CW,
    MDX_ITEM_POS_WINDOW,
    MDX_ITEM_POS_OFFSET,				// KSH230102 미사용 처리  9
    MDX_ITEM_BIN_DI04,              // 10
    MDX_ITEM_BIN_DI05,
    MDX_ITEM_LAG_ERR,
    MDX_ITEM_JERKTIME2,
    MDX_ITEM_RAMP_T21_UP_CW,
    MDX_ITEM_RAMP_T21_DOWN_CW,
    MDX_ITEM_RAMP_T21_UP_CCW,
    MDX_ITEM_RAMP_T21_DOWN_CCW,
    MDX_ITEM_RAMP_T22_UPDOWN,
    MDX_ITEM_STOP_RAMP_T23,
    MDX_ITEM_EMG_RAMP_T24,          // 20
    MDX_ITEM_SETPOINT_N11,
    MDX_ITEM_SETPOINT_N12,
    MDX_ITEM_SETPOINT_N13,
    MDX_ITEM_SETPOINT_N21,
    MDX_ITEM_SETPOINT_N22,
    MDX_ITEM_SETPOINT_N23,
    MDX_ITEM_REFERENCE_OFFSET,		// KSH230102 미사용 처리 27   
    MDX_ITEM_OPERATION_MODE     //RHS190509
}	MDX_DATA_LIST;

typedef struct {
    int32_t		Min;
    int32_t		Max;
    int32_t		Value;
    int32_t	    Point;
    int32_t     DataLength;
    uint32_t    Index;
} MdxItemType;

void InitMdxData (void);
uint32_t ChkMdxData (void);
uint32_t ChkMdxModbusData (void);
void CalibOperation_Mdx (void);
void LtMdxDogProc (void);

#ifdef  __USE_MDX_FK
void UpdateMC (void);
#endif

int32_t inc2mm (int32_t INV_TYPE, int32_t INC);
int32_t mm2inc (int32_t INV_TYPE, int32_t MM);

extern  MdxItemType MDX_DATA_List[5][29];   //RHS190509
extern  float fMpm3000[3];
extern  float fRpmMpm[3];

#ifdef  __USE_MDX_FK
extern  uint32_t    McSel[2];
extern  uint32_t    McRdy[2];
#endif

extern  int32_t LtMdxDogProcStart;
extern	int32_t	cntLtCrpStop;
extern  int32_t LtCrpStartMm;
extern  int32_t LtCrpEndMm;
extern  int32_t MdxDogPosiOffset[2];
#endif



