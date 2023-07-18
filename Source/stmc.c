#include "base.h"

#ifdef  __USE_STMC
uint16_t    FkHomeStep;

STMCDO_TypeDef     STMC_DO;
STMCDI_TypeDef     STMC_DI;

uint16_t Fk1Step = 0x10;
uint16_t Fk2Step = 0x10;
int32_t  Fk1cnt = 0;
int32_t  Fk2cnt = 0;

float MAX_FORK_MPM;
float MAX_FORK_RPM;      // 80mpm

uint16_t FkAutoStep;
int32_t FkSonOffCnt;

int32_t *pFKUS1 = &MENU_30X_List[ITEM_310].Value;           // [mpm] 수동 속도
int32_t *pFKLS1 = &MENU_30X_List[ITEM_311].Value;          // [mpm] Creep 속도
int32_t *pFKACC1 = &MENU_30X_List[ITEM_312].Value;          // [mps2]
int32_t *pFKDEC1 = &MENU_30X_List[ITEM_313].Value;

int32_t *pFKUS2 = &MENU_30X_List[ITEM_305].Value;           // [mpm] 자동 화물 有
int32_t *pFKLS2 = &MENU_30X_List[ITEM_306].Value;          // [mpm] Creep 속도
int32_t *pFKACC2 = &MENU_30X_List[ITEM_307].Value;          // [mps2]
int32_t *pFKDEC2 = &MENU_30X_List[ITEM_308].Value;

int32_t *pFKUS3 = &MENU_30X_List[ITEM_300].Value;           // [mpm] 자동 화물 無
int32_t *pFKLS3 = &MENU_30X_List[ITEM_301].Value;          // [mpm] Creep 속도
int32_t *pFKACC3 = &MENU_30X_List[ITEM_302].Value;          // [mps2]
int32_t *pFKDEC3 = &MENU_30X_List[ITEM_303].Value;

int32_t *pFKUS4 = &MENU_30X_List[ITEM_315].Value;           // [mpm] 자동 강제모드
int32_t *pFKLS4 = &MENU_30X_List[ITEM_316].Value;          // [mpm] Creep 속도
int32_t *pFKACC4 = &MENU_30X_List[ITEM_317].Value;          // [mps2]
int32_t *pFKDEC4 = &MENU_30X_List[ITEM_318].Value;

int32_t *pFKUS5 = &MENU_30X_List[ITEM_320].Value;           // [mpm] 자동 원점확인
int32_t *pFKLS5 = &MENU_30X_List[ITEM_321].Value;          // [mpm] Creep 속도
int32_t *pFKACC5 = &MENU_30X_List[ITEM_322].Value;          // [mps2]
int32_t *pFKDEC5 = &MENU_30X_List[ITEM_323].Value;

int32_t *pFK_STROKE_AT_H = &MENU_30X_List[ITEM_325].Value;
int32_t *pFK_STROKE_AT_M = &MENU_30X_List[ITEM_326].Value;

int32_t *pMAX_FORK_MPM = &MENU_30X_List[ITEM_327].Value;
int32_t *pMAX_FORK_RPM = &MENU_30X_List[ITEM_328].Value;


uint32_t flg_InitMKY44 = 0;
uint32_t dwTRG[2][2] = {{0,0},{0,0}};

uint32_t flg_ResetLPC_PPC;

uint16_t	st_byAccessReg[2][2] = {0xFF,0xFF,0xFF,0xFF};
uint16_t	st_byEchoBackReg[2][2] = {0xFF,0xFF,0xFF,0xFF};
uint32_t	st_dwCache_Master_Intf[2][2] = {0,0,0,0};
uint32_t	st_dwCache_MC0xA_Intf[2][2] = {0,0,0,0};
uint16_t	st_byBusy[2][2] = {0,0,0,0};
uint32_t	st_dwCache_ME_in_AX0 = 0xFFFFFFFF;
uint32_t	st_dwCache_ME_in_AX1 = 0xFFFFFFFF;
uint32_t    st_Cache_DI_in_AX0;
uint32_t    st_Cache_DI_in_AX1;

uint16_t	flg_ForkStop = 0;
uint32_t	Fork_Dir = 0x110000;


uint16_t	flgFIN_FkHome;

int16_t FK1STRK_L_P;
int16_t FK1STRK_R_P;
int16_t FK2STRK_L_P;
int16_t FK2STRK_R_P;

int16_t     Fk1LPC; 
int16_t     Fk2LPC;
int16_t     Fk1PPC;
int16_t     Fk2PPC;

uint16_t    Mky44Discon;

uint32_t write_access_trigger (uint16_t byTMC_NUM, uint16_t byMCW_NUM)
{
	return ( dwTRG[byTMC_NUM][byMCW_NUM]==0xC0000000 ? (dwTRG[byTMC_NUM][byMCW_NUM] = 0x40000000) : (dwTRG[byTMC_NUM][byMCW_NUM] += 0x40000000));
}


uint16_t ChkFkStopStmc (uint16_t AX)	    //1:AX0, 2:AX1, 3:AX0/1
{
	switch(AX)
	{
		case AX0 :
			if ((st_dwCache_ME_in_AX0 == 0x120000) || (st_dwCache_ME_in_AX0 == 0x1C0000))   return 1;
			break;
			
		case AX1 :
			if ((st_dwCache_ME_in_AX1 == 0x120000) || (st_dwCache_ME_in_AX1 == 0x1C0000))	return 1;
            break;
			
		case AX0_1 :
			if ((st_dwCache_ME_in_AX0 == 0x120000) || (st_dwCache_ME_in_AX0 == 0x1C0000))
			{
				if ((st_dwCache_ME_in_AX1 == 0x120000) || (st_dwCache_ME_in_AX1 == 0x1C0000))   return 1;
			}
            break;
	}
	return 0;
}


void	execute_write_access(uint32_t AX)	//1:AX0, 2:AX1, 3:AX0/1
{
	switch (AX)
	{
		case AX0	:
			CuWriteBit16 (&MKY43.REG.WHCR0, SA_STMC_WA);
			st_byBusy[0][0] = 0;
			st_byBusy[0][1] = 0;
			st_byAccessReg[0][0] = CuReadBit16(&MKY43.REG.WHPB0[1]) >> 8;
			st_byAccessReg[0][1] = CuReadBit16(&MKY43.REG.WHPB0[3]) >> 8;	
			break;
			
		case AX1	:
			CuWriteBit16 (&MKY43.REG.WHCR1, SA_STMC_WA + 1);
			st_byBusy[1][0] = 0;
			st_byBusy[1][1] = 0;
			st_byAccessReg[1][0] = CuReadBit16(&MKY43.REG.WHPB1[1]) >> 8;
			st_byAccessReg[1][1] = CuReadBit16(&MKY43.REG.WHPB1[3]) >> 8;
			break;
			
		case AX0_1	:
			CuWriteBit16 (&MKY43.REG.WHCR0, SA_STMC_WA);
			CuWriteBit16 (&MKY43.REG.WHCR1, SA_STMC_WA + 1);
			st_byBusy[0][0] = 0;
			st_byBusy[0][1] = 0;
			st_byBusy[1][0] = 0;
			st_byBusy[1][1] = 0;
			st_byAccessReg[0][0] = CuReadBit16(&MKY43.REG.WHPB0[1]) >> 8;
			st_byAccessReg[0][1] = CuReadBit16(&MKY43.REG.WHPB0[3]) >> 8;
			st_byAccessReg[1][0] = CuReadBit16(&MKY43.REG.WHPB1[1]) >> 8;
			st_byAccessReg[1][1] = CuReadBit16(&MKY43.REG.WHPB1[3]) >> 8;
			break;
	}
}


uint16_t    ResetMKY44_MC02A (void)
{
	uint16_t    timeout = 0;
	uint16_t    byRead_EchoBack = 0xFFFF;
		
	CuWriteBit32 (&MKY43.REG.WHPB0[0], 0xEF927A15);
	CuWriteBit32 (&MKY43.REG.WHPB0[2], 0xAF157A92);
		
	CuWriteBit16 (&MKY43.REG.WHCR0, SA_STMC_WA);
	
	do
	{
        wait_ms(1);
		
		CuWriteBit16 (&MKY43.REG.RHCR0, SA_STMC);
		byRead_EchoBack = CuReadBit16(&MKY43.REG.RHPB0[0]);
		
		if (timeout++ > 500)	return 1;
			
	}while(byRead_EchoBack != 0x3F3F);
	
	return 0;	
}


uint16_t	CancleResetWarnigState(void)
{
	uint16_t    timeout = 0;
	uint16_t    byRead_EchoBack = 0xFFFF;
	
    CuWriteBit16 (&MKY43.REG.RHCR0, SA_STMC);
    CuWriteBit16 (&MKY43.REG.RHCR1, SA_STMC + 1);
  
    byRead_EchoBack = CuReadBit16(&MKY43.REG.RHPB0[0]);

	if (byRead_EchoBack != 0x3F3F)
	{
		return 0x10;	//NOT_RESET_CODE;
	}
  
    // Reset Warning State
    CuWriteBit32 (&MKY43.REG.WHPB0[0], 0x3F3F3F3F);
    CuWriteBit32 (&MKY43.REG.WHPB0[2], 0x3F3F3F3F);
	CuWriteBit32 (&MKY43.REG.WHPB1[0], 0x3F3F3F3F);
    CuWriteBit32 (&MKY43.REG.WHPB1[2], 0x3F3F3F3F);
    
    CuWriteBit16 (&MKY43.REG.WHCR0, SA_STMC_WA);
    CuWriteBit16 (&MKY43.REG.WHCR1, SA_STMC_WA + 1);
  
    do
	{
        wait_ms(1);
		
		CuWriteBit16 (&MKY43.REG.RHCR0, SA_STMC);
		CuWriteBit16 (&MKY43.REG.RHCR1, SA_STMC + 1);
		byRead_EchoBack  = (CuReadBit16(&MKY43.REG.RHPB0[0]) & 0xFFF0);           //STMC DI MASK
		byRead_EchoBack |= (CuReadBit16(&MKY43.REG.RHPB0[2]) & 0xFFF0);     
		byRead_EchoBack |= (CuReadBit16(&MKY43.REG.RHPB1[0]) & 0xFFF0);          
		byRead_EchoBack |= (CuReadBit16(&MKY43.REG.RHPB1[2]) & 0xFFF0);     
		
		if (timeout++ > 100)	return 0x20;
			
    }while(byRead_EchoBack != 0x0000);
	
    return 0;
}


uint16_t SetMotionParameter(uint16_t AX, int32_t TPC, uint16_t LS, uint16_t US, uint32_t ACC)
{
    uint16_t timeout = 0;
    uint16_t bySend_WriteAccess[4] = {0xFE00 , 0xFE00 , 0xFE00 , 0xFE00};
    uint16_t byRead_EchoBack = 0xFF;

	if (TPC < 0)	TPC = (TPC + 0x1000000) & 0xFFFFFF;
	
	if (AX == AX0)
	{		
		CuWriteBit32 (&MKY43.REG.WHPB0[0], 0x05000000 | TPC | write_access_trigger(0,0));	    // 목적지(TPC)
		CuWriteBit32 (&MKY43.REG.WHPB0[2], 0x07000000 | LS  | write_access_trigger(0,1));	    // 저속(LS)
		CuWriteBit32 (&MKY43.REG.WHPB1[0], 0x08000000 | US | write_access_trigger(1,0));		// 고속(US)
		CuWriteBit32 (&MKY43.REG.WHPB1[2], 0x09000000 | ACC  | write_access_trigger(1,1));	    // 가감속(DR/UR)
	}
	else if (AX == AX1)
	{
		CuWriteBit32 (&MKY43.REG.WHPB0[0], 0x15000000 | TPC | write_access_trigger(0,0));
		CuWriteBit32 (&MKY43.REG.WHPB0[2], 0x17000000 | LS  | write_access_trigger(0,1));
		CuWriteBit32 (&MKY43.REG.WHPB1[0], 0x18000000 | US | write_access_trigger(1,0));
		CuWriteBit32 (&MKY43.REG.WHPB1[2], 0x19000000 | ACC  | write_access_trigger(1,1));
	}
	
	CuWriteBit16 (&MKY43.REG.WHCR0, SA_STMC_WA);
	CuWriteBit16 (&MKY43.REG.WHCR1, SA_STMC_WA + 1);
	
    bySend_WriteAccess[0] = CuReadBit16(&MKY43.REG.WHPB0[1]) & 0xFF00;
	bySend_WriteAccess[1] = CuReadBit16(&MKY43.REG.WHPB0[3]) & 0xFF00;
	bySend_WriteAccess[2] = CuReadBit16(&MKY43.REG.WHPB1[1]) & 0xFF00;
	bySend_WriteAccess[3] = CuReadBit16(&MKY43.REG.WHPB1[3]) & 0xFF00;
	
	do
	{
        wait_ms(1);
		
		CuWriteBit16 (&MKY43.REG.RHCR0, SA_STMC);
		CuWriteBit16 (&MKY43.REG.RHCR1, SA_STMC + 1);
        byRead_EchoBack  = (CuReadBit16(&MKY43.REG.RHPB0[1]) & 0xFF00) - bySend_WriteAccess[0];
		byRead_EchoBack |= (CuReadBit16(&MKY43.REG.RHPB0[3]) & 0xFF00) - bySend_WriteAccess[1];
		byRead_EchoBack |= (CuReadBit16(&MKY43.REG.RHPB1[1]) & 0xFF00) - bySend_WriteAccess[2];
        byRead_EchoBack |= (CuReadBit16(&MKY43.REG.RHPB1[3]) & 0xFF00) - bySend_WriteAccess[3];
		
		if (timeout++ > 100)	return 0x100;
			
	}while(byRead_EchoBack != 0x0000);
	
	return 0;	
}


uint16_t InitMotionParameter (void)
{
	uint16_t    timeout = 0;
	uint16_t    bySend_WriteAccess[4] = {0xFE00 , 0xFE00 , 0xFE00 , 0xFE00};
	uint16_t    byRead_EchoBack = 0xFF;
		
	CuWriteBit32 (&MKY43.REG.WHPB0[0], 0x05000000 | 20000 | write_access_trigger(0,0));								    // 목적지(TPC) = 20000
	CuWriteBit32 (&MKY43.REG.WHPB0[2], 0x07000000 | 160  | write_access_trigger(0,1));								// 저속(LS) = 3000
	CuWriteBit32 (&MKY43.REG.WHPB1[0], 0x08000000 | 10000/*12500*/ | write_access_trigger(1,0));				        // 고속(US) = 10000
	CuWriteBit32 (&MKY43.REG.WHPB1[2], 0x09000000 | 0x070070/*1110 | (219<<13)*/  | write_access_trigger(1,1));	//가감속
	
	CuWriteBit16 (&MKY43.REG.WHCR0, SA_STMC_WA);
	CuWriteBit16 (&MKY43.REG.WHCR1, SA_STMC_WA + 1);
	
    bySend_WriteAccess[0] = CuReadBit16(&MKY43.REG.WHPB0[1]) & 0xFF00;
	bySend_WriteAccess[1] = CuReadBit16(&MKY43.REG.WHPB0[3]) & 0xFF00;
	bySend_WriteAccess[2] = CuReadBit16(&MKY43.REG.WHPB1[1]) & 0xFF00;
	bySend_WriteAccess[3] = CuReadBit16(&MKY43.REG.WHPB1[3]) & 0xFF00;
	
	do
	{
        wait_ms(1);
        
        CuWriteBit16 (&MKY43.REG.RHCR0, SA_STMC);
		CuWriteBit16 (&MKY43.REG.RHCR1, SA_STMC + 1);
        byRead_EchoBack  = (CuReadBit16(&MKY43.REG.RHPB0[1]) & 0xFF00) - bySend_WriteAccess[0];
		byRead_EchoBack |= (CuReadBit16(&MKY43.REG.RHPB0[3]) & 0xFF00) - bySend_WriteAccess[1];
		byRead_EchoBack |= (CuReadBit16(&MKY43.REG.RHPB1[1]) & 0xFF00) - bySend_WriteAccess[2];
        byRead_EchoBack |= (CuReadBit16(&MKY43.REG.RHPB1[3]) & 0xFF00) - bySend_WriteAccess[3];
		
		if (timeout++ > 100)	return 0x100;
			
	}while(byRead_EchoBack != 0x0000);
	
	return 0;	
}


uint16_t SetPattenMemory (uint16_t AX, uint32_t COM_CODE, uint32_t PN)
{
	uint16_t    timeout = 0;
	uint16_t    bySend_WriteAccess = 0xFE00;
	uint16_t    byRead_EchoBack = 0xFF;
	
	if(AX == AX0)
	{
		CuWriteBit32 (&MKY43.REG.WHPB0[0], 0x04000000 | (COM_CODE << 16) | (PN << 8) | write_access_trigger(0,0));
	}
	else if(AX == AX1)
	{
		CuWriteBit32 (&MKY43.REG.WHPB0[0], 0x14000000 | (COM_CODE << 16) | (PN << 8) | write_access_trigger(0,0));
	}
	
	CuWriteBit16 (&MKY43.REG.WHCR0, SA_STMC_WA);
	
	bySend_WriteAccess = CuReadBit16(&MKY43.REG.WHPB0[1]) & 0xFF00;
	
	do
	{
		wait_ms(1);
        
		CuWriteBit16 (&MKY43.REG.RHCR0, SA_STMC);
        byRead_EchoBack = (CuReadBit16(&MKY43.REG.RHPB0[1]) & 0xFF00) - bySend_WriteAccess;
		
		if (timeout++ > 100)	return 0x1000;
			
	}while(byRead_EchoBack != 0x0000);
	
	return 0;		
}

void SetWPR (uint32_t DATA,  uint32_t REG)
{
	CuWriteBit32 (&MKY43.REG.WHPB0[0], 0x20000000 | DATA | write_access_trigger(0,0));
	CuWriteBit32 (&MKY43.REG.WHPB0[2], 0x04000000 | (REG << 16) | write_access_trigger(0,1));
	
    execute_write_access(AX0);
}


uint16_t	InitMKY44_MC02A (void)
{
	uint16_t    result = 0;
    
    uint16_t    FKUS1_PPS,    FKLS1_PPS,    FKACC1_PPS2,    FKDEC1_PPS2;      // 수동 
    uint16_t    FKUS2_PPS,    FKLS2_PPS,    FKACC2_PPS2,    FKDEC2_PPS2;      // 자동 화물 有
    uint16_t    FKUS3_PPS,    FKLS3_PPS,    FKACC3_PPS2,    FKDEC3_PPS2;      // 자동 화물 無
    uint16_t    FKUS4_PPS,    FKLS4_PPS,    FKACC4_PPS2,    FKDEC4_PPS2;      // 수동 강제모드
    uint16_t    FKUS5_PPS,    FKLS5_PPS,    FKACC5_PPS2,    FKDEC5_PPS2;      // 수동 원점확인
    
    int32_t    CMX;    // 전자기어비 (분자)
    int32_t    CDV;    // 전자기어비 (분모)
    
    float FKUS1 =  (float)*pFKUS1;          // [mpm] 수동 속도
    float FKLS1  = (float)*pFKLS1;          // [mpm] Creep 속도
    float FKACC1 = (float)*pFKACC1 / 10;    // [mps2]
    float FKDEC1 = (float)*pFKDEC1 / 10;    // [mps2]

    float FKUS2 =  (float)*pFKUS2;          // [mpm] 자동 (화물 유) 속도
    float FKLS2  = (float)*pFKLS2;          // [mpm] Creep 속도
    float FKACC2 = (float)*pFKACC2 / 10;    // [mps2]
    float FKDEC2 = (float)*pFKDEC2 / 10;    // [mps2]
    
    float FKUS3 =  (float)*pFKUS3;          // [mpm] 자동 (화물 무) 속도
    float FKLS3  = (float)*pFKLS3;          // [mpm] Creep 속도
    float FKACC3 = (float)*pFKACC3 / 10;    // [mps2]
    float FKDEC3 = (float)*pFKDEC3 / 10;    // [mps2]
    
    float FKUS4 =  (float)*pFKUS4;          // [mpm] 강제모드 속도
    float FKLS4  = (float)*pFKLS4;          // [mpm] Creep 속도
    float FKACC4 = (float)*pFKACC4 / 10;    // [mps2]
    float FKDEC4 = (float)*pFKDEC4 / 10;    // [mps2]

    float FKUS5 =  (float)*pFKUS5;          // [mpm] 원점복귀 속도
    float FKLS5  = (float)*pFKLS5;          // [mpm] Creep 속도
    float FKACC5 = (float)*pFKACC5 / 10;    // [mps2]
    float FKDEC5 = (float)*pFKDEC5 / 10;    // [mps2]
    
    float MAX_STMC_PPS = 12500.f;      // [pps]
    float FK_MM2PULSE;
    float FK_MPM2PPS;
    float FK_MPS2toPPS2;
    //float FK_PULSE2MM;    // 사용안함
    
    MAX_FORK_MPM = (float) *pMAX_FORK_MPM;
    MAX_FORK_RPM = (float) *pMAX_FORK_RPM / 100.f;
    FK_MM2PULSE  = (MAX_STMC_PPS * 60.f) / (MAX_FORK_MPM * 1000.f); // [pulse/mm]
    FK_MPM2PPS   = MAX_STMC_PPS / MAX_FORK_MPM;
    FK_MPS2toPPS2 = MAX_STMC_PPS / (MAX_FORK_MPM / 60.f);   // [m/s2] -> [p/s2]
    //FK_PULSE2MM   = 1.f / FK_MM2PULSE;    // 사용안함

    CMX = 1048576; // 2^18 * MAX_FORK_RPM * 4 / MAX_FORK_RPM    // 전자기어비 (분자)
    CDV = (MAX_STMC_PPS * 60 * 4 / MAX_FORK_RPM) + 0.5f;         // 전자기어비 (분모)
    
    MENU_30X_List[ITEM_329].Value = CMX;
    MENU_30X_List[ITEM_330].Value = CDV;
    
    
    // 수동
    FKUS1_PPS   = BOUND ((uint16_t) (FKUS1 * FK_MPM2PPS), 12500, 10);
    FKLS1_PPS   = BOUND ((uint16_t) (FKLS1 * FK_MPM2PPS), 12500, 10);
    FKACC1_PPS2 = BOUND ((uint16_t) (FKACC1 * FK_MPS2toPPS2 / 100), 1542, 1);   // MKY43-MC02A User's Manual page1-5
    FKDEC1_PPS2 = BOUND ((uint16_t) (FKDEC1 * FK_MPS2toPPS2 / 100), 1542, 1);   // [pps/10ms]
    
    // 자동 화물 有
    FKUS2_PPS   = BOUND ((uint16_t) (FKUS2 * FK_MPM2PPS), 12500, 10);
    FKLS2_PPS   = BOUND ((uint16_t) (FKLS2 * FK_MPM2PPS), 12500, 10);
    FKACC2_PPS2 = BOUND ((uint16_t) (FKACC2 * FK_MPS2toPPS2 / 100), 1542, 1);
    FKDEC2_PPS2 = BOUND ((uint16_t) (FKDEC2 * FK_MPS2toPPS2 / 100), 1542, 1);

    // 자동 화물 無
    FKUS3_PPS   = BOUND ((uint16_t) (FKUS3 * FK_MPM2PPS), 12500, 10);
    FKLS3_PPS   = BOUND ((uint16_t) (FKLS3 * FK_MPM2PPS), 12500, 10);
    FKACC3_PPS2 = BOUND ((uint16_t) (FKACC3 * FK_MPS2toPPS2 / 100), 1542, 1);
    FKDEC3_PPS2 = BOUND ((uint16_t) (FKDEC3 * FK_MPS2toPPS2 / 100), 1542, 1);
    
    // 수동 강제모드
    FKUS4_PPS   = BOUND ((uint16_t) (FKUS4 * FK_MPM2PPS), 12500, 10);
    FKLS4_PPS   = BOUND ((uint16_t) (FKLS4 * FK_MPM2PPS), 12500, 10);
    FKACC4_PPS2 = BOUND ((uint16_t) (FKACC4 * FK_MPS2toPPS2 / 100), 1542, 1);
    FKDEC4_PPS2 = BOUND ((uint16_t) (FKDEC4 * FK_MPS2toPPS2 / 100), 1542, 1);
    
    // 수동 원점확인
    FKUS5_PPS   = BOUND ((uint16_t) (FKUS5 * FK_MPM2PPS), 12500, 10);
    FKLS5_PPS   = BOUND ((uint16_t) (FKLS5 * FK_MPM2PPS), 12500, 10);
    FKACC5_PPS2 = BOUND ((uint16_t) (FKACC5 * FK_MPS2toPPS2 / 100), 1542, 1);
    FKDEC5_PPS2 = BOUND ((uint16_t) (FKDEC5 * FK_MPS2toPPS2 / 100), 1542, 1);
    
    FK1STRK_L_P = (int32_t) ((float)*pFK_STROKE_AT_H * FK_MM2PULSE);
    FK1STRK_R_P = (int32_t) ((float)*pFK_STROKE_AT_H * FK_MM2PULSE);
    FK2STRK_L_P = (int32_t) ((float)*pFK_STROKE_AT_H * FK_MM2PULSE);
    FK2STRK_R_P = (int32_t) ((float)*pFK_STROKE_AT_H * FK_MM2PULSE);
    
            
    // Init MKY44-MC02A   
    
    NoChkHnetFlt = 1;   // H-NET 에러 발생 방지
    
	result = ResetMKY44_MC02A();
	result += CancleResetWarnigState();
    
    
	
	// AX0 - FK1 //
	result += SetMotionParameter(1, 0, FKLS1_PPS, FKUS1_PPS, (FKACC1_PPS2| FKDEC1_PPS2 << 12));
	result += SetPattenMemory(1, 0x1E, 0x1);		//Write PattenMemory AX0-1	    // 수동 중앙
	result += SetMotionParameter(1, FK1STRK_L_P, FKLS1_PPS, FKUS1_PPS, (FKACC1_PPS2 | FKDEC1_PPS2 << 12));
	result += SetPattenMemory(1, 0x1E, 0x2);		//Write PattenMemory AX0-2	    // 수동 좌
	result += SetMotionParameter(1, -FK1STRK_R_P, FKLS1_PPS, FKUS1_PPS, (FKACC1_PPS2 | FKDEC1_PPS2 << 12));
	result += SetPattenMemory(1, 0x1E, 0x3);		//Write PattenMemory AX0-3	    // 수동 우

	result += SetMotionParameter(1, 0, FKLS2_PPS, FKUS2_PPS, (FKACC2_PPS2| FKDEC2_PPS2 << 12));
	result += SetPattenMemory(1, 0x1E, 0x4);		//Write PattenMemory AX0-4	    // 자동 화물有 중앙
	result += SetMotionParameter(1, FK1STRK_L_P, FKLS2_PPS, FKUS2_PPS, (FKACC2_PPS2 | FKDEC2_PPS2 << 12));
	result += SetPattenMemory(1, 0x1E, 0x5);		//Write PattenMemory AX0-5	    // 자동 화물有 좌
	result += SetMotionParameter(1, -FK1STRK_R_P, FKLS2_PPS, FKUS2_PPS, (FKACC2_PPS2 | FKDEC2_PPS2 << 12));
	result += SetPattenMemory(1, 0x1E, 0x6);		//Write PattenMemory AX0-6	    // 자동 화물有 우

	result += SetMotionParameter(1, 0, FKLS3_PPS, FKUS3_PPS, (FKACC3_PPS2| FKDEC3_PPS2 << 12));
	result += SetPattenMemory(1, 0x1E, 0x7);	    //Write PattenMemory AX0-7		// 자동 화물無 중앙
	result += SetMotionParameter(1, FK1STRK_L_P, FKLS3_PPS, FKUS3_PPS, (FKACC3_PPS2 | FKDEC3_PPS2 << 12));
	result += SetPattenMemory(1, 0x1E, 0x8);	    //Write PattenMemory AX0-8		// 자동 화물無 좌
	result += SetMotionParameter(1, -FK1STRK_R_P, FKLS3_PPS, FKUS3_PPS, (FKACC3_PPS2 | FKDEC3_PPS2 << 12));
	result += SetPattenMemory(1, 0x1E, 0x9);	    //Write PattenMemory AX0-9		// 자동 화물無 우
    
    result += SetMotionParameter(1, 0, FKLS4_PPS, FKUS4_PPS, (FKACC4_PPS2| FKDEC4_PPS2 << 12));
	result += SetPattenMemory(1, 0x1E, 0xA);	    //Write PattenMemory AX0-A		// 수동 강제모드 중앙
	result += SetMotionParameter(1, FK1STRK_L_P, FKLS4_PPS, FKUS4_PPS, (FKACC4_PPS2 | FKDEC4_PPS2 << 12));
	result += SetPattenMemory(1, 0x1E, 0xB); 	    //Write PattenMemory AX0-B	    // 수동 강제모드 좌
	result += SetMotionParameter(1, -FK1STRK_R_P, FKLS4_PPS, FKUS4_PPS, (FKACC4_PPS2 | FKDEC4_PPS2 << 12));
	result += SetPattenMemory(1, 0x1E, 0xC); 	    //Write PattenMemory AX0-C	    // 수동 강제모드 우
    
    result += SetMotionParameter(1, 0, FKLS5_PPS, FKUS5_PPS, (FKACC5_PPS2| FKDEC5_PPS2 << 12));
	result += SetPattenMemory(1, 0x1E, 0xD);	    //Write PattenMemory AX0-D		// 수동 원점확인 중앙
	result += SetMotionParameter(1, FK1STRK_L_P, FKLS5_PPS, FKUS5_PPS, (FKACC5_PPS2 | FKDEC5_PPS2 << 12));
	result += SetPattenMemory(1, 0x1E, 0xE); 	    //Write PattenMemory AX0-E	    // 수동 원점확인 좌
	result += SetMotionParameter(1, -FK1STRK_R_P, FKLS5_PPS, FKUS5_PPS, (FKACC5_PPS2 | FKDEC5_PPS2 << 12));
	result += SetPattenMemory(1, 0x1E, 0xF); 	    //Write PattenMemory AX0-F	    // 수동 원점확인 우
	
	// AX1 - FK2 //
	result += SetMotionParameter(2, 0, FKLS1_PPS, FKUS1_PPS, (FKACC1_PPS2| FKDEC1_PPS2 << 12));
	result += SetPattenMemory(2, 0x1E, 0x1);		//Write PattenMemory AX1-1	    // 수동 중앙
	result += SetMotionParameter(2, FK2STRK_L_P, FKLS1_PPS, FKUS1_PPS, (FKACC1_PPS2 | FKDEC1_PPS2 << 12));
	result += SetPattenMemory(2, 0x1E, 0x2);		//Write PattenMemory AX1-2	    // 수동 좌
	result += SetMotionParameter(2, -FK2STRK_R_P, FKLS1_PPS, FKUS1_PPS, (FKACC1_PPS2 | FKDEC1_PPS2 << 12));
	result += SetPattenMemory(2, 0x1E, 0x3);		//Write PattenMemory AX1-3	    // 수동 우

	result += SetMotionParameter(2, 0, FKLS2_PPS, FKUS2_PPS, (FKACC2_PPS2| FKDEC2_PPS2 << 12));
	result += SetPattenMemory(2, 0x1E, 0x4);		//Write PattenMemory AX1-4	    // 자동 화물有 중앙
	result += SetMotionParameter(2, FK2STRK_L_P, FKLS2_PPS, FKUS2_PPS, (FKACC2_PPS2 | FKDEC2_PPS2 << 12));
	result += SetPattenMemory(2, 0x1E, 0x5);		//Write PattenMemory AX1-5	    // 자동 화물有 좌
	result += SetMotionParameter(2, -FK2STRK_R_P, FKLS2_PPS, FKUS2_PPS, (FKACC2_PPS2 | FKDEC2_PPS2 << 12));
	result += SetPattenMemory(2, 0x1E, 0x6);		//Write PattenMemory AX1-6	    // 자동 화물有 우

	result += SetMotionParameter(2, 0, FKLS3_PPS, FKUS3_PPS, (FKACC3_PPS2| FKDEC3_PPS2 << 12));
	result += SetPattenMemory(2, 0x1E, 0x7);	    //Write PattenMemory AX1-7		// 자동 화물無 중앙
	result += SetMotionParameter(2, FK2STRK_L_P, FKLS3_PPS, FKUS3_PPS, (FKACC3_PPS2 | FKDEC3_PPS2 << 12));
	result += SetPattenMemory(2, 0x1E, 0x8);	    //Write PattenMemory AX1-8		// 자동 화물無 좌
	result += SetMotionParameter(2, -FK2STRK_R_P, FKLS3_PPS, FKUS3_PPS, (FKACC3_PPS2 | FKDEC3_PPS2 << 12));
	result += SetPattenMemory(2, 0x1E, 0x9);	    //Write PattenMemory AX1-9		// 자동 화물無 우
    
    result += SetMotionParameter(2, 0, FKLS4_PPS, FKUS4_PPS, (FKACC4_PPS2| FKDEC4_PPS2 << 12));
	result += SetPattenMemory(2, 0x1E, 0xA);	    //Write PattenMemory AX1-A		// 수동 강제모드 중앙
	result += SetMotionParameter(2, FK2STRK_L_P, FKLS4_PPS, FKUS4_PPS, (FKACC4_PPS2 | FKDEC4_PPS2 << 12));
	result += SetPattenMemory(2, 0x1E, 0xB); 	    //Write PattenMemory AX1-B 	    // 수동 강제모드 좌
	result += SetMotionParameter(2, -FK2STRK_R_P, FKLS4_PPS, FKUS4_PPS, (FKACC4_PPS2 | FKDEC4_PPS2 << 12));
	result += SetPattenMemory(2, 0x1E, 0xC); 	    //Write PattenMemory AX1-C 	    // 수동 강제모드 우
    
    result += SetMotionParameter(2, 0, FKLS5_PPS, FKUS5_PPS, (FKACC5_PPS2| FKDEC5_PPS2 << 12));
	result += SetPattenMemory(2, 0x1E, 0xD);	    //Write PattenMemory AX1-D		// 수동 원점확인 중앙
	result += SetMotionParameter(2, FK2STRK_L_P, FKLS5_PPS, FKUS5_PPS, (FKACC5_PPS2 | FKDEC5_PPS2 << 12));
	result += SetPattenMemory(2, 0x1E, 0xE); 	    //Write PattenMemory AX1-E 	    // 수동 원점확인 좌
	result += SetMotionParameter(2, -FK2STRK_R_P, FKLS5_PPS, FKUS5_PPS, (FKACC5_PPS2 | FKDEC5_PPS2 << 12));
	result += SetPattenMemory(2, 0x1E, 0xF); 	    //Write PattenMemory AX1-F 	    // 수동 원점확인 우
    
	//result += InitMotionParameter();
	
	//SetWPR(0x009000, 0x1B);	        //PG1 초기값 0x009000 -> 사용안함. 추후 사용시 함수 개선/수정 필요
	//SetWPR(0xC08502, 0x1C);	        //PG2 초기값 0xC08500 -> 사용안함. 추후 사용시 함수 개선/수정 필요
    
    CuWriteBit32(&MKY43.REG.WHPB0[0], 0x00000000);		    //AXS
	//CuWriteBit32(&MKY43.REG.WHPB0[2], 0x02000000);	    //PPC
    CuWriteBit32(&MKY43.REG.WHPB0[2], 0x01000000);		    //LPC
    CuWriteBit32(&MKY43.REG.WHPB1[0], 0x10000000);		    //AXS
	//CuWriteBit32(&MKY43.REG.WHPB1[2], 0x12000000);	    //PPC
    CuWriteBit32(&MKY43.REG.WHPB1[2], 0x11000000);		    //LPC
    
    execute_write_access(AX0_1);
    
    Old_STMC_DO = 0;
		
	return	result;
}


uint8_t    UpdateSTMC_DI(void)
{
    uint8_t temp = 0;

    temp = st_Cache_DI_in_AX0;
    temp |= st_Cache_DI_in_AX1 << 4;
    
    return temp;
}


void UpdateSTMC_LPC(void)
{
    int32_t temp;
    
    if ((MKY43.GM[SA_STMC][3] & 0x1F00) == 0x0100)  //LPC
    //if ((MKY43.GM[SA_STMC][3] & 0x1F00) == 0x0200)  //PPC
    {
        temp = (int32_t)(MKY43.GM[SA_STMC][2] & 0xFFFF) | ((int32_t)(MKY43.GM[3][3] & 0xFF) << 16);
        if (temp > 0x7FFFFF)    Fk1LPC = temp - 0x1000000;
        else    Fk1LPC = temp;
    }
    
    if ((MKY43.GM[SA_STMC + 1][3] & 0x1F00) == 0x1100)  //LPC
    //if ((MKY43.GM[SA_STMC + 1][3] & 0x1F00) == 0x1200)  //PPC
    {
        temp = (int32_t)(MKY43.GM[SA_STMC + 1][2] & 0xFFFF) | ((int32_t)(MKY43.GM[4][3] & 0xFF) << 16);
        if (temp > 0x7FFFFF)    Fk2LPC = temp - 0x1000000;
        else    Fk2LPC = temp;
    }
}
 

void	UpdateSTMC_DO(uint8_t DO1)
{
	static uint16_t st_bySequence = 0;
	
	static uint16_t New_DO1 = 0;
	static uint16_t flgBusy = 0;
	
	if ((DO1 != Old_STMC_DO) && (flgBusy == 0))
	{
		flgBusy = 1;
		New_DO1 = DO1;
	}
	
	if (flgBusy)
	{
		switch (st_bySequence)
		{	
			case 0:
				if((st_byBusy[0][0] != 1) || (st_byBusy[0][1] != 1) || (st_byBusy[1][0] != 1) || (st_byBusy[1][1] != 1))	return;
				// AX0
                CuWriteBit32(&MKY43.REG.WHPB0[0], 0x00000000);		//AXS
				CuWriteBit32(&MKY43.REG.WHPB0[2], 0x04120000 | ((New_DO1 & 0xF) << 4) | write_access_trigger(0,1)); //COM
                // AX1
                CuWriteBit32(&MKY43.REG.WHPB1[0], 0x10000000);		//AXS
				CuWriteBit32(&MKY43.REG.WHPB1[2], 0x14120000 | (New_DO1 & 0xF0) | write_access_trigger(1,1)); //COM
				
                st_bySequence=1;
				break;
			
			case 1:
				if((st_byBusy[0][0] != 1) || (st_byBusy[0][1] != 1) || (st_byBusy[1][0] != 1) || (st_byBusy[1][1] != 1))	return;
				// AX0
                CuWriteBit32(&MKY43.REG.WHPB0[0], 0x00000000);		    //AXS
				//CuWriteBit32(&MKY43.REG.WHPB0[2], 0x02000000);	    //PPC
                CuWriteBit32(&MKY43.REG.WHPB0[2], 0x01000000);		    //LPC
				// AX1
                CuWriteBit32(&MKY43.REG.WHPB1[0], 0x10000000);		    //AXS
				//CuWriteBit32(&MKY43.REG.WHPB1[2], 0x12000000);	    //PPC            
                CuWriteBit32(&MKY43.REG.WHPB1[2], 0x11000000);		    //LPC            
                st_bySequence=0;
				Old_STMC_DO = New_DO1;
				flgBusy = 0;
				break;

		}
		execute_write_access(AX0_1);	//AX0, AX1
	}
}


void    Fork_Auto_Stmc(uint16_t AX, uint16_t AX0DIR, uint16_t AX1DIR, uint16_t SPEED)
{
	//static uint16_t st_bySequence = 0;
    uint32_t Patten = 0x700;
    
    switch (AX)
    {
        case 1 :
            STMC_DO.bit.FK1_SON = 1;
            if (!STMC_DI.bit.FK1_RD)    return;
            break;
        
        case 2 :
            STMC_DO.bit.FK2_SON = 1;
            if (!STMC_DI.bit.FK2_RD)    return;
            break; 
        
        case 3 :
            STMC_DO.bit.FK1_SON = 1;
            STMC_DO.bit.FK2_SON = 1;
            if (!(STMC_DI.bit.FK1_RD && STMC_DI.bit.FK2_RD))    return;
            break;
       
        default :
            return;
    }
    
    if (SPEED == 1) Patten = 0x700;     // 고속
    else            Patten = 0x400;     // 저속
    
	switch (FkAutoStep)
	{	
		case 0:
			if (AX & 0x1)   // FK1
            {
                if((st_byBusy[0][0] != 1) || (st_byBusy[0][1] != 1))	return;
                switch (AX0DIR)
                {
                    case 0	:CuWriteBit32(&MKY43.REG.WHPB0[0], 0x04000000 | 0x1D0000 | Patten         | write_access_trigger(0,0));	break;
                    case 1	:CuWriteBit32(&MKY43.REG.WHPB0[0], 0x04000000 | 0x1D0000 | Patten + 0x100 | write_access_trigger(0,0));	break;
                    case 2	:CuWriteBit32(&MKY43.REG.WHPB0[0], 0x04000000 | 0x1D0000 | Patten + 0x200 | write_access_trigger(0,0));	break;
                }
                CuWriteBit32(&MKY43.REG.WHPB0[2], 0x04000000 | 0x0A0000/*구동 지령*/ | write_access_trigger(0,1));

                if (AX == 1)   FkAutoStep = 1;
			}
            if (AX & 0x2)   // FK2
            {
                if((st_byBusy[1][0] != 1) || (st_byBusy[1][1] != 1))	return;
                switch (AX1DIR)
                {
                    case 0	:CuWriteBit32(&MKY43.REG.WHPB1[0], 0x14000000 | 0x1D0000 | Patten         | write_access_trigger(1,0));	break;
                    case 1	:CuWriteBit32(&MKY43.REG.WHPB1[0], 0x14000000 | 0x1D0000 | Patten + 0x100 | write_access_trigger(1,0));	break;
                    case 2	:CuWriteBit32(&MKY43.REG.WHPB1[0], 0x14000000 | 0x1D0000 | Patten + 0x200 | write_access_trigger(1,0));	break;
                }
                CuWriteBit32(&MKY43.REG.WHPB1[2], 0x14000000 | 0x0A0000/*구동 지령*/ | write_access_trigger(1,1));

                FkAutoStep = 1;    
            }
                
            break;
			
		case 1:
            if (AX & 0x1)
            {
                if((st_byBusy[0][0] != 1) || (st_byBusy[0][1] != 1))	return;
                CuWriteBit32(&MKY43.REG.WHPB0[0], 0x00000000);		    //AXS
                //CuWriteBit32(&MKY43.REG.WHPB0[2], 0x02000000);	//PPC
                CuWriteBit32(&MKY43.REG.WHPB0[2], 0x01000000);		//LPC

                if (AX == 1)    FkAutoStep=2;
			}
            if (AX & 0x2)
            {
                if((st_byBusy[1][0] != 1) || (st_byBusy[1][1] != 1))	return;
                CuWriteBit32(&MKY43.REG.WHPB1[0], 0x10000000);		    //AXS
                //CuWriteBit32(&MKY43.REG.WHPB1[2], 0x12000000);	//PPC
                CuWriteBit32(&MKY43.REG.WHPB1[2], 0x11000000);		//LPC

                FkAutoStep=2; 
            }
			break;

		case 2:
			if (AX & 0x1)
            {
                if(ChkFkStopStmc(FK1) == 0)    return;
                if((st_byBusy[0][0] != 1) || (st_byBusy[0][1] != 1))	return;
                CuWriteBit32(&MKY43.REG.WHPB0[0], 0x00000000 | write_access_trigger(0,0));	//AXS
                //CuWriteBit32(&MKY43.REG.WHPB0[2], 0x02000000);		                //PPC
                CuWriteBit32(&MKY43.REG.WHPB0[2], 0x01000000);		                    //LPC

                if (AX == 1)
                {
                    FK_STATE = FK_IDLE;
                    FkAutoStep = 0;
                }
            }
            if (AX & 0x2)
            {
                if(ChkFkStopStmc(FK2) == 0)    return;
                if((st_byBusy[1][0] != 1) || (st_byBusy[1][1] != 1))	return;
                CuWriteBit32(&MKY43.REG.WHPB1[0], 0x10000000 | write_access_trigger(1,0));	//AXS
                //CuWriteBit32(&MKY43.REG.WHPB1[2], 0x12000000);		                //PPC
                CuWriteBit32(&MKY43.REG.WHPB1[2], 0x11000000);		                    //LPC

                FK_STATE = FK_IDLE;
                FkAutoStep = 0; 
            }
			break;
	}
	execute_write_access(AX);
}


void Fork_Manual_Stmc(uint16_t FKNUM, uint16_t DIR)
{
    static uint16_t Fk1Step = 0;
    static uint16_t Fk2Step = 0;
   
    uint16_t    AX = FKNUM - 1; 
    uint32_t    AXCom;

    uint16_t*   fStep;
    volatile uint16_t*   fWHPB00;
    volatile uint16_t*   fWHPB01;
    
    switch (FKNUM)
    {
        case 1 :
            STMC_DO.bit.FK1_SON = 1;
            if (!STMC_DI.bit.FK1_RD)    return;
            fStep = &Fk1Step;
            fWHPB00 = &MKY43.REG.WHPB0[0];
            fWHPB01 = &MKY43.REG.WHPB0[2];
            AXCom = 0;
            break;
        
        case 2 :
            STMC_DO.bit.FK2_SON = 1;
            if (!STMC_DI.bit.FK2_RD)    return;
            fStep = &Fk2Step;
            fWHPB00 = &MKY43.REG.WHPB1[0];
            fWHPB01 = &MKY43.REG.WHPB1[2];
            AXCom = 0x10000000;
            break; 
            
        default :
            return;
    }
	
	switch(*fStep)
	{	
		case 0:
			if((st_byBusy[AX][0] != 1) || (st_byBusy[AX][1] != 1))	return;

            if (!flg_ForcedMode)        // 일반모드
            {
                switch (DIR)
                {
                    case 0	:CuWriteBit32(fWHPB00, 0x04000000 | AXCom | 0x1D0100/*패턴1변경*/ | write_access_trigger(AX,0));	break;
                    case 1	:CuWriteBit32(fWHPB00, 0x04000000 | AXCom | 0x1D0200/*패턴2변경*/ | write_access_trigger(AX,0));	break;
                    case 2	:CuWriteBit32(fWHPB00, 0x04000000 | AXCom | 0x1D0300/*패턴3변경*/ | write_access_trigger(AX,0));	break;
                }
            }
            else                        // 강제모드
            {
                switch (DIR)
                {
                    case 0	:CuWriteBit32(fWHPB00, 0x04000000 | AXCom | 0x1D0A00/*패턴A변경*/ | write_access_trigger(AX,0));	break;
                    case 1	:CuWriteBit32(fWHPB00, 0x04000000 | AXCom | 0x1D0B00/*패턴B변경*/ | write_access_trigger(AX,0));	break;
                    case 2	:CuWriteBit32(fWHPB00, 0x04000000 | AXCom | 0x1D0C00/*패턴C변경*/ | write_access_trigger(AX,0));	break;
                }
			}
			CuWriteBit32(fWHPB01, 0x04000000 | AXCom | 0x0A0000/*구동 지령*/ | write_access_trigger(AX,1));
			*fStep = 1;
            FkManCmdStop = 0;
			break;
			
		case 1:
			if((st_byBusy[AX][0] != 1) || (st_byBusy[AX][1] != 1))	return;
			CuWriteBit32(fWHPB00, 0x00000000 | AXCom);		// AXS
			//CuWriteBit32(fWHPB01, 0x02000000 | AXCom);	// PPC
            CuWriteBit32(fWHPB01, 0x01000000 | AXCom);		// LPC
			*fStep = 2;
			break;

		case 2:
			if(ChkFkStopStmc(FKNUM) == 0)
			{		
				if (FkManCmdStop)
				{
					if((st_byBusy[AX][0] != 1) || (st_byBusy[AX][1] != 1))	return;
					CuWriteBit32(fWHPB00, 0x00000000 | AXCom);		                            //AXS
					CuWriteBit32(fWHPB01, 0x04060000 | AXCom | write_access_trigger(AX,1));		//COM
					*fStep = 1;
					FkManCmdStop = 0;
					break;	
				}
				return;
			}
			if((st_byBusy[AX][0] != 1) || (st_byBusy[AX][1] != 1))	return;					
			CuWriteBit32(fWHPB00, 0x00000000 | AXCom | write_access_trigger(AX,0));		//AXS
			//CuWriteBit32(fWHPB01, 0x02000000 | AXCom);		                        // PPC
            CuWriteBit32(fWHPB01, 0x01000000 | AXCom);		                            // LPC
			FK_STATE = FK_IDLE;
			*fStep = 0;
			break;
	}
	execute_write_access(FKNUM);	//AX0
}


uint16_t Fork_Home_Stmc(uint16_t  FKNUM)
{
	//static uint16_t Fk1Step = 0x10;
    //static uint16_t Fk2Step = 0x10;
    //static int32_t  Fk1cnt = 0;
    //static int32_t  Fk2cnt = 0;
   
	uint16_t    sensor;
    uint16_t    AX = FKNUM - 1; 
    uint32_t    AXCom;

    uint16_t*   fStep;
    int32_t*    fFkcnt;
    int32_t     FkHomeStopCnt;
    STSDI*      fST_SEN;
    volatile uint16_t*   fWHPB00;
    volatile uint16_t*   fWHPB01;
    
    uint16_t    FIN = 0;
    
    switch (FKNUM)
    {
        case 1 :    // FK1
            STMC_DO.bit.FK1_SON = 1;
            if (!STMC_DI.bit.FK1_RD)    return  FIN;
            fStep = &Fk1Step;
            fFkcnt = &Fk1cnt;
            FkHomeStopCnt = *pFk1HomeStopCnt;
            fST_SEN = &ST18;
            fWHPB00 = &MKY43.REG.WHPB0[0];
            fWHPB01 = &MKY43.REG.WHPB0[2];
            AXCom = 0;
            break;
        
        case 2 :    // FK2
            STMC_DO.bit.FK2_SON = 1;
            if (!STMC_DI.bit.FK2_RD)    return  FIN;
            fStep = &Fk2Step;
            fFkcnt = &Fk2cnt;
            FkHomeStopCnt = *pFk2HomeStopCnt;
            fST_SEN = &ST20;
            fWHPB00 = &MKY43.REG.WHPB1[0];
            fWHPB01 = &MKY43.REG.WHPB1[2];
            AXCom = 0x10000000;
            break;
    }
	
	switch(*fStep)
	{
		case 0x10 :
			if((st_byBusy[AX][0] != 1) || (st_byBusy[AX][1] != 1))	return 0;
            CuWriteBit32(fWHPB00, 0x00000000 | AXCom);		//AXS
			CuWriteBit32(fWHPB01, 0x04000000 | AXCom | 0x1D0D00/*패턴D변경*/ | write_access_trigger(AX,1));
            if (*pFoklrType)
            {
                sensor = fST_FCL | (fST_FCR << 1) | (fST_GWL << 2) | (fST_GWR << 3);
            }
            else
            {
                sensor = fST_FCL | (fST_FCR << 1) | (fST_FOKL << 2) | (fST_FOKR << 3);
            }
			*fStep = sensor & 0x0F;
			break;
			
		case 0 : // 0000
		case 1 : // 0001 (FCL : ON)	
		case 2 : // 0010 (FCR : ON)	
		case 3 : // 0011 (FCL, FCR : ON)
        case 5 : // 0101 (GWL, FCL : ON)
        case 6 : // 0110 (GWL, FCR : ON)
        case 7 : // 0111 (GWL, FCL, FCR : ON)
		case 8 : // 1000 (GWR : ON)
        case 9 : // 1001 (GWR, FCL : ON)
        case 10: // 1010 (GWR, FCR : ON)
        case 11: // 1011 (GWR, FCL, FCR : ON)
			// 좌측 이동
			if((st_byBusy[AX][0] != 1) || (st_byBusy[AX][1] != 1))	return 0;
            CuWriteBit32(fWHPB00, 0x04100000 | AXCom | write_access_trigger(AX,0));		//COM CW
			CuWriteBit32(fWHPB01, 0x04040000 | AXCom | write_access_trigger(AX,1));		//COM
			*fStep = 0x11;
			break;
        
		case 4 : // 0100 (GWL : ON)
			// 우측 이동
			if((st_byBusy[AX][0] != 1) || (st_byBusy[AX][1] != 1))	return 0;
            CuWriteBit32(fWHPB00, 0x04110000 | AXCom | write_access_trigger(AX,0));	    //COM CCW	
			CuWriteBit32(fWHPB01, 0x04040000 | AXCom | write_access_trigger(AX,1));		//COM
			*fStep = 0x12;
			break;
        
        case 0x14 : // 정지확인
            if(ChkFkStopStmc(FKNUM) != 0) *fStep = 4;	// 우측 이동
            break;
			
		case 0x11 :
			// GWL 센서 감지 후 감속정지
            if (*pFoklrType)
            {
                if((!fST_GWL || fST_FCL) && !fST_FEL) 	return 0;
            }
            else
            {
                if((!fST_FOKL || fST_FCL)&& !fST_FEL)	return 0;
            }
			if((st_byBusy[AX][0] != 1) || (st_byBusy[AX][1] != 1))	return 0;
			CuWriteBit32(fWHPB00, 0x00000000 | AXCom);		                            //AXS
			CuWriteBit32(fWHPB01, 0x04060000 | AXCom | write_access_trigger(AX,1));		//COM
            *fStep = 0x14;
			break;
						
		case 0x12 :	
			// 중앙 센서 감지 확인
			//if(!(fST_FCL && fST_FCR))	return 0;
            if (!fST_FCL)   return 0;
            *fFkcnt = 0;
			*fStep = 0x15;
			break;
            
        case 0x15 :
            // 포크 정지 딜레이 카운트 후 감속정지
            //if (!fST_FCL)   //에러발생
            (*fFkcnt)++;
            if (*fFkcnt < FkHomeStopCnt)     return 0;
			if((st_byBusy[AX][0] != 1) || (st_byBusy[AX][1] != 1))	return 0;
			CuWriteBit32(fWHPB00, 0x00000000 | AXCom);		                            //AXS
			CuWriteBit32(fWHPB01, 0x04060000 | AXCom | write_access_trigger(AX,1));		//COM
            *fStep = 0x13;
            break;
			
		case 0x13 :
			//정지 확인후 완료
			if(ChkFkStopStmc(FKNUM) == 0)	return 0;
			if((st_byBusy[AX][0] != 1) || (st_byBusy[AX][1] != 1))	return 0;
			CuWriteBit32(fWHPB00, 0x00000000 | AXCom | write_access_trigger(AX,0));		//AXS
			//CuWriteBit32(fWHPB01, 0x02000000 | AXCom);		                        //PPC
            CuWriteBit32(fWHPB01, 0x01000000 | AXCom);		                            //LPC
        
            if (!(fST_FCL && fST_FCR))  FaultRaise (52, FKNUM);    // FLT52-1, FLT52-2
			
            //if ((Fk1Step == 0x13) && (Fk2Step == 0x13))
            //{                
                //flgFIN_FkHome = 1;
                //FkHomeStep = 3;
                //Fk1Step = 0x10;
                //Fk2Step = 0x10;
        
                *fStep = 0x10;
                FIN = FKNUM;
            //}          
            break;
			
		default :
			//센서 이상
			*fStep = 0x10;
            FaultRaise (52, FKNUM + 2);        // FLT52-3, FLT52-4
			return 0;
	}
	execute_write_access(FKNUM);
    return FIN;
}


void Fork_Home_Proc (int32_t FKNUM)
{            
    switch (FkHomeStep)
    {
        case 1 :                        // 서보ON
            flgFIN_FkHome = 0;
            HpChkFk = 0;
            FkHomeStep = 2;
            break;
    
        case 2 :                        // 서보 Ready 신호 확인 후 원점 확인 동작 
            if (FKNUM & 0x1)
            {

                if (!(flgFIN_FkHome & 0x1))
                {
                    flgFIN_FkHome |= Fork_Home_Stmc(FK1);   // 원점 확인 완료 확인
                }
                else
                {
                    STMC_DO.bit.FK1_SON = 0;       
                }
            }
            
            if (FKNUM & 0x2)
            {
                if (!(flgFIN_FkHome & 0x2))
                {                    
                    flgFIN_FkHome |= Fork_Home_Stmc(FK2);
                }
                else
                {
                    STMC_DO.bit.FK2_SON = 0;
                }
            }
            else
            {
                flgFIN_FkHome |= 2;
            }
            
            if (flgFIN_FkHome == 3)
            {
                STMC_DO.bit.FK1_SON = 0;
                STMC_DO.bit.FK2_SON = 0;
                FkHomeStep = 3;
            }
            break;
            
        case 3 :                        // LPC 값 초기화
            if (ResetLPC_PPC())
            {
                FkHomeStep = 4;
            }
            break;
        
        case 4 :
            FK_STATE = FK_IDLE;
            //TsData.STAT1.bit.HP = 1;    // 포크 원점 확인
            HpChkFk = 1;
            FkAutoHomeCnt = 0;
            FkHomeStep = 0;
            break; 
    }
}


void ReadAndRecord_MC0xA_EchoBackData(void)
{
	uint16_t    byFMC, byMAW;
	uint16_t    byRead_EchoBack[2][2];
	uint32_t    dwRead_EchoBack[2][2];
	
    CuWriteBit16 (&MKY43.REG.RHCR0, SA_STMC);
    CuWriteBit16 (&MKY43.REG.RHCR1, (SA_STMC + 1));
  
    byRead_EchoBack[0][0] = CuReadBit16(&MKY43.REG.RHPB0[1]) >> 8;
    byRead_EchoBack[0][1] = CuReadBit16(&MKY43.REG.RHPB0[3]) >> 8;
	byRead_EchoBack[1][0] = CuReadBit16(&MKY43.REG.RHPB1[1]) >> 8;
    byRead_EchoBack[1][1] = CuReadBit16(&MKY43.REG.RHPB1[3]) >> 8;
  	
	dwRead_EchoBack[0][0] = CuReadBit32(&MKY43.REG.RHPB0[0]);
	dwRead_EchoBack[0][1] = CuReadBit32(&MKY43.REG.RHPB0[2]);
	dwRead_EchoBack[1][0] = CuReadBit32(&MKY43.REG.RHPB1[0]);
	dwRead_EchoBack[1][1] = CuReadBit32(&MKY43.REG.RHPB1[2]);
	
	for(byFMC=0; byFMC<2; byFMC++)
	{
		for(byMAW=0; byMAW<2; byMAW++)
		{
			switch(byRead_EchoBack[byFMC][byMAW])
			{
				case 0x3C:	//WARN_BYTE_MEC:
				case 0x3D:	//WARN_BYTE_COMMAND:
				case 0x3E:	//WARN_BYTE_STAND_ALONE:
				case 0x3F:	//WARN_BYTE_RESET:
					//return FAULT;
                    break;
			}

			//쓰기 완료 확인
			if(st_byAccessReg[byFMC][byMAW] == st_byEchoBackReg[byFMC][byMAW])
			{
				st_byBusy[byFMC][byMAW] = 1; //IDLE
			}
		}
	}

	for(byFMC=0; byFMC<2; byFMC++)
	{
		for(byMAW=0; byMAW<2; byMAW++)
		{
			st_byEchoBackReg[byFMC][byMAW] = byRead_EchoBack[byFMC][byMAW];
			st_dwCache_MC0xA_Intf[byFMC][byMAW] = dwRead_EchoBack[byFMC][byMAW];

			switch(byRead_EchoBack[byFMC][byMAW] & 0x1F /*MASK_BYTE_REG*/)
			{
				case 0x00:	//REG_AX0_AXS :
					st_dwCache_ME_in_AX0 = dwRead_EchoBack[byFMC][byMAW] & 0x1F0000;
                    st_Cache_DI_in_AX0 = dwRead_EchoBack[byFMC][byMAW] & 0x0F;
                    break;
				case 0x10:	//REG_AX1_AXS :
					st_dwCache_ME_in_AX1 = dwRead_EchoBack[byFMC][byMAW] & 0x1F0000;
                    st_Cache_DI_in_AX1 = dwRead_EchoBack[byFMC][byMAW] & 0x0F;
					break;
			}
		}
	}
}


uint16_t ResetLPC_PPC (void)
{
	static uint16_t step = 0;
    uint16_t    FIN = 0;
    
    if((st_byBusy[0][0] != 1) || (st_byBusy[0][1] != 1) || (st_byBusy[1][0] != 1) || (st_byBusy[1][1] != 1))	return 0;

    switch (step)
    {
        case 0 :
            flg_ResetLPC_PPC = 1;
            CuWriteBit32 (&MKY43.REG.WHPB0[0], 0x20000000 | write_access_trigger(0,0));
            CuWriteBit32 (&MKY43.REG.WHPB0[2], 0x04160000 | write_access_trigger(0,1));  //FK1 LPC 초기값
            CuWriteBit32 (&MKY43.REG.WHPB1[0], 0x20000000 | write_access_trigger(1,0));
            CuWriteBit32 (&MKY43.REG.WHPB1[2], 0x14160000 | write_access_trigger(1,1));  //FK2 LPC 초기값
            step++;
            break;
            
        case 1 :
            CuWriteBit32 (&MKY43.REG.WHPB0[0], 0x20000000 | write_access_trigger(0,0));
            CuWriteBit32 (&MKY43.REG.WHPB0[2], 0x04140000 | write_access_trigger(0,1));  //FK1 PPC 초기값
            CuWriteBit32 (&MKY43.REG.WHPB1[0], 0x20000000 | write_access_trigger(1,0));
            CuWriteBit32 (&MKY43.REG.WHPB1[2], 0x14140000 | write_access_trigger(1,1));  //FK2 PPC 초기값
            step++;
            break;
            
        case 2 :
            CuWriteBit32(&MKY43.REG.WHPB0[0], 0x00000000);		    //AXS
            //CuWriteBit32(&MKY43.REG.WHPB0[2], 0x02000000);	//PPC
            CuWriteBit32(&MKY43.REG.WHPB0[2], 0x01000000);		//LPC
            CuWriteBit32(&MKY43.REG.WHPB1[0], 0x10000000);		    //AXS
            //CuWriteBit32(&MKY43.REG.WHPB1[2], 0x12000000); 	//PPC
            CuWriteBit32(&MKY43.REG.WHPB1[2], 0x11000000);		//LPC
            step++;
            break;
        
        case 3 :
            step = 0;
            flg_ResetLPC_PPC = 0;
            FIN = 1;           
            break;
    }
    execute_write_access(AX0_1);
    return FIN;
}

void StopFork (uint16_t Type) // Type 1 : Deceleration Stop, 2 : Quick Stop
{
    if (Type == 1)
    {
        CuWriteBit32(&MKY43.REG.WHPB0[0], 0x00000000);		                            //AXS
        CuWriteBit32(&MKY43.REG.WHPB0[2], 0x04060000 | write_access_trigger(0,1));		//COM
        CuWriteBit32(&MKY43.REG.WHPB1[0], 0x10000000);		                            //AXS
        CuWriteBit32(&MKY43.REG.WHPB1[2], 0x14060000 | write_access_trigger(1,1));		//COM
    }
    else if (Type == 2)
    {
        CuWriteBit32(&MKY43.REG.WHPB0[0], 0x00000000);		                            //AXS
        CuWriteBit32(&MKY43.REG.WHPB0[2], 0x04010000 | write_access_trigger(0,1));		//COM
        CuWriteBit32(&MKY43.REG.WHPB1[0], 0x10000000);		                            //AXS
        CuWriteBit32(&MKY43.REG.WHPB1[2], 0x14010000 | write_access_trigger(1,1));		//COM
    }
    CuWriteBit16 (&MKY43.REG.WHCR0, SA_STMC_WA);
	CuWriteBit16 (&MKY43.REG.WHCR1, SA_STMC_WA + 1);
}


void Mky44Proc(void)
{    
    if (Mky44Discon && (MKY43.REG.MFR[0] & 0x18))   
    {
        InitMKY44_MC02A();      //MKY44 연결해제시 초기화
        Mky44Discon = 0;
    }
    else
    {
        ReadAndRecord_MC0xA_EchoBackData();

        switch (FK_STATE)
        {
            // 0 : FK 대기상태
            case    FK_IDLE :
                if (SC_STATE & (MANUAL | SETUP_MODE))   // 수동
                {
                    STMC_DO.bit.FK1_SON = 0;
                    STMC_DO.bit.FK2_SON = 0;
                }
                if (SC_STATE & FAULT)   // 에러
                {
                    if (FkSonOffCnt++ >= _FK_SON_OFF_CNT_)
                    {
                        STMC_DO.bit.FK1_SON = 0;
                        STMC_DO.bit.FK2_SON = 0;
                        FkSonOffCnt = _FK_SON_OFF_CNT_;
                    }
                }
                break;
            
            // 1 : FK 원점확인
            case    FK_HOME :                            
                if (*pflg_FkType & 0x1)                  
                    Fork_Home_Proc(FK1 | FK2);
                else
                    Fork_Home_Proc(FK1);                    
                break;
            
            // 2 : FK 수동
            case    FK_MANUAL :
                Fork_Manual_Stmc(ForkSel, Fork1Dir);
                break;
            
            // 3 : FK 자동
            case    FK_AUTO :       
                Fork_Auto_Stmc(ForkSel, Fork1Dir, Fork2Dir, ForkSpd);
                break;
        }
    }
}
#endif
