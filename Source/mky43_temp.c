#include "base.h"

volatile struct cunet MKY43 __attribute__ ((section("MKY43_SEC")));


int   wait_cnt = 0;             // counter for wait
volatile unsigned char dummy;

short fs = 5;

uint16_t    Mky43Discon;
uint16_t    FkManCmdStop;
uint16_t    Fk1Step = 0x10;
uint16_t    Fk2Step = 0x10;


// 포크운전 관련 변수 (테스트)
#define MAX_FORK_MPM      (50.)         // [mpm]
#define MAX_FORK_RPM      (3593.8)      // [rpm]
#define MAX_STMC_PPS      (12500.)      // [pps]
#define FK_MM2PULSE       (MAX_STMC_PPS * 60. / (MAX_FORK_MPM * 1000.)) // [pulse/mm]
#define FK_MPM2PPS        ((MAX_STMC_PPS) / (MAX_FORK_MPM))
#define FK_MPS2toPPS2     ((MAX_STMC_PPS) / (MAX_FORK_MPM / 60.))   // [m/s2] -> [p/s2]
#define FK_PULSE2MM       (1. / FK_MM2PULSE)

#define FK1STROKE_L (775.) // [mm]
#define FK1STROKE_R (775.) // [mm]
#define FK2STROKE_L (775.) // [mm]
#define FK2STROKE_R (775.) // [mm]

#define FKUS1   (50.)    // [mpm] 수동 속도
#define FKLS1   (1.)     // [mpm] Creep 속도
#define FKACC1  (2.)     // [mps2]
#define FKDEC1  (2.)     // [mps2]

#define FKUS2   (40.)    // [mpm] 자동 (화물 유) 속도
#define FKLS2   (1.)     // [mpm] Creep 속도
#define FKACC2  (1.5)     // [mps2]
#define FKDEC2  (1.5)     // [mps2]

#define FKUS3   (50.)    // [mpm] 자동 (화물 무) 속도
#define FKLS3   (1.)     // [mpm] Creep 속도
#define FKACC3  (2.)    // [mps2]
#define FKDEC3  (2.)    // [mps2]

#define FKUS4   (5.)    // [mpm] 강제모드/원점복귀 속도
#define FKLS4   (1.)     // [mpm] Creep 속도
#define FKACC4  (1.)    // [mps2]
#define FKDEC4  (1.)    // [mps2]

uint32_t    CMX = 1048576; // 2^18 * MAX_FORK_RPM * 4 / MAX_FORK_RPM    // 전자기어비 (분자)
uint32_t    CDV = (MAX_STMC_PPS * 60 * 4 / MAX_FORK_RPM) + 0.5;         // 전자기어비 (분모)

int32_t FK1STRK_L_P;
int32_t FK1STRK_R_P;
int32_t FK2STRK_L_P;
int32_t FK2STRK_R_P;

ST0_LH	ST0LH;
STDI_L  ST7L;       STDI_H	ST7H;
STDI_L	ST8L;		STDO_L	ST8H;
STDI_L	ST9L;		STDI_H	ST9H;

STDI_L	ST7L_MASK;		STDI_H	ST7H_MASK;
STDI_L	ST9L_MASK;		STDI_H	ST9H_MASK;


uint16_t    SA;
uint16_t    OWN;
uint16_t    BPS;
uint16_t    LFS;

uint32_t    testcnt, testcnt2;

volatile unsigned short *ptemp;


uint16_t ST_INT0_cnt;
uint16_t cnt_ST_LNG;
uint16_t flg_ST_LNG;
uint32_t flg_InitMKY44 = 0;
//Uint32 dwTRG[MAX_TMC_SIZE][MAX_MCW_SIZE];
uint32_t dwTRG[2][2] = {{0,0},{0,0}};

uint16_t	st_byAccessReg[2][2] = {0xFF,0xFF,0xFF,0xFF};
uint16_t	st_byEchoBackReg[2][2] = {0xFF,0xFF,0xFF,0xFF};
uint32_t	st_dwCache_Master_Intf[2][2] = {0,0,0,0};
uint32_t	st_dwCache_MC0xA_Intf[2][2] = {0,0,0,0};
uint16_t	st_byBusy[2][2] = {0,0,0,0};
uint32_t	st_dwCache_ME_in_AX0 = 0xFFFFFFFF;
uint32_t	st_dwCache_ME_in_AX1 = 0xFFFFFFFF;

uint16_t	flg_Mky44Execute = 0;
uint16_t	flg_ForkStop = 0;
uint32_t	Fork_Dir = 0x110000;
uint16_t    ForkSel = 0;
uint16_t	Fork1Dir = 0;
uint16_t    Fork2Dir = 0;
uint16_t	button_off = 0;
uint16_t	flgFIN_FkHome;

int32_t     Fk1LPC; 
int32_t     Fk2LPC;
int32_t     Fk1PPC;
int32_t     Fk2PPC;

extern uint32_t CUNET_ERR;
extern uint16_t	BDI;

void InitMKY43(void)
{
	uint32_t   i;
	uint32_t   j;
    
    MKY43_RESET();

	for( i = 0; i < 64; i++ )
	{
        for( j = 0; j < 8; j++ )
        {
            MKY43.GM[i][j] = 0;
        }
    }

    for( i = 0; i < 32; i++ )
    {
        for( j = 0; j < 8; j++ )
        {
            MKY43.MAIL_S[i][j] = 0;
            MKY43.MAIL_R0[i][j] = 0;
            MKY43.MAIL_R1[i][j] = 0;
        }
	}
    
    MKY43.REG.SCR = 0x8000;	// GMM mode
    
    //BCR setting
    SA = 0;			// SA0 
    OWN = 3;	    // SA0, SA1, SA2
    BPS = 3;	    // BPS 12Mbps
    LFS = 0;
    
    MKY43.REG.BCR = SA + (BPS << 6) + (OWN << 8) + (LFS << 15);
	MKY43.REG.LGR[0] = 0x039F; 				// SA0~4, SA7~9 Link Group Register	
  
    //INTxCR setting
    MKY43.REG.INT0CR = 0x39C0;  //ResizeComplete,RunStop,RunStart,LinkGroupNoGood,BreakDetect,ResizeOverlaped
    MKY43.REG.INT0CR = 0x33C0;  //ResizeComplete,RunStop,RunStart,BreakDetect,ResizeOverlaped,MemberChange
//  MKY43.REG.INT0CR = 0x31C0;  //ResizeComplete,RunStop,RunStart,BreakDetect,ResizeOverlaped
//  MKY43.REG.INT1CR = 0x000C;  //MailSendFinish,MailReceive
	
	//INT clear
	MKY43.REG.INT0SR = 0xFFFF;

    InitST();
  
    MKY43.REG.SCR = 0x0100;     // CUnet start
  
    wait_ms(100);
  
    flg_InitMKY44 = InitMKY44_MC02A();
}


void St_int0_isr(void)
{
    ST_INT0_cnt++;

	//ResizeOverlaped
    if (MKY43.REG.INT0SR & 0x2000)
    {
        MKY43.REG.INT0SR = 0x2000;
        MKY43.REG.SSR = 0x0100;
    }

    //BreakDetect
	if (MKY43.REG.INT0SR & 0x1000)
    {
        MKY43.REG.INT0SR = 0x1000;
        MKY43.REG.SSR = 0x0400;
    }

	// LinkGroupNoGood
    if (MKY43.REG.INT0SR & 0x0800)
	{
		cnt_ST_LNG++;
		flg_ST_LNG = 1;
		MKY43.REG.INT0SR = 0x0800;
	}
    
    //Member Change
	if (MKY43.REG.INT0SR & 0x0200)
    {
        if (!(MKY43.REG.LFR[0] & 0x18)) Mky43Discon = 1;
        MKY43.REG.INT0SR = 0x0200;
    }
    
    //RunStart
	if (MKY43.REG.INT0SR & 0x0100)
    {
        MKY43.REG.NFSR = 9;
        MKY43.REG.INT0SR = 0x0100;
    }

    //RunStop
	if (MKY43.REG.INT0SR & 0x0080)
    {
        MKY43.REG.INT0SR = 0x0080;
        MKY43.REG.SCR = 0x0100;      //restart
    }

    //ResizeCompleted
	if (MKY43.REG.INT0SR & 0x0040)
    {
        MKY43.REG.INT0SR = 0x0040;
    }
    
    //DataRenewal
//  if (MKY43.REG.INT0SR & 0x0200)
//  {
//      MKY43.REG.INT0SR = 0x0200;
//  }
}


void int_irq1(void)
{
    //MailSendFinish
    if (MKY43.REG.INT1SR & 0x0800)
    {
        MKY43.REG.INT1SR = 0x0800;
        MKY43.REG.MESR = MKY43.REG.MESR;
    }

	//MailReceived
    if (MKY43.REG.INT1SR & 0x0400)
    {
        MKY43.REG.INT1SR = 0x0400;
    }
}


void InitST(void)
{
	ST0LH.all = 0;
	ST7L.all = 0;		ST7H.all = 0;
	ST8L.all = 0;		ST8H.all = 0;
	ST9L.all = 0;		ST9H.all = 0;
    
    cnt_ST_LNG = 0;
	flg_ST_LNG = 0;
}


void UpdateSTSDI(void)
{
    ST7L.all = MKY43.GM[7][0] | ST7L_MASK.all;
    ST7H.all = MKY43.GM[7][2/*1*/] | ST7H_MASK.all;
    ST8L.all = MKY43.GM[8][0];
    ST9L.all = MKY43.GM[9][0] | ST9L_MASK.all;
}


void UpdateSTSDO(void)
{
    MKY43.GM[0][2/*1*/] = ST0LH.all;
}


void CuWriteWord (volatile unsigned short *Adr, uint16_t Dat)
{
	*Adr = Dat & 0xFFFF;
}


void CuWriteDWord (volatile unsigned short *Adr, uint32_t Dat)
{
	*Adr = Dat & 0xFFFF;
	//*(Adr + 1) = (Dat >> 16) & 0xFFFF;
    *(Adr + 2) = (Dat >> 16) & 0xFFFF;
}


//uint16_t	CuReadByte (volatile unsigned short *Adr)
//{
//	return (*Adr & 0xFF);
//}

uint16_t    CuReadWord (volatile unsigned short *Adr)
{
	return (*Adr & 0xFFFF);
}


uint32_t	CuReadDWord (volatile unsigned short *Adr)
{
	int32_t	temp;
	//temp = (int32_t)(*Adr++) & 0xFFFF;
	//temp += ((int32_t)(*Adr++) & 0xFFFF) << 16;
    temp = (int32_t)(*Adr) & 0xFFFF;
    Adr += 2;
	temp += ((int32_t)(*Adr) & 0xFFFF) << 16;
	return	temp;
}


uint32_t    write_access_trigger (uint16_t byTMC_NUM, uint16_t byMCW_NUM)
{
	return ( dwTRG[byTMC_NUM][byMCW_NUM]==0xC0000000 ? (dwTRG[byTMC_NUM][byMCW_NUM] = 0x40000000) : (dwTRG[byTMC_NUM][byMCW_NUM] += 0x40000000));
}


uint16_t stop_occured(uint16_t AX)	//1:AX0, 2:AX1, 3:AX0/1
{
	switch(AX)
	{
		case 1 :
			if ((st_dwCache_ME_in_AX0 == 0x120000) || (st_dwCache_ME_in_AX0 == 0x1C0000))
			{
				return 1;
			}
			break;
			
		case 2 :
			if ((st_dwCache_ME_in_AX1 == 0x120000) || (st_dwCache_ME_in_AX1 == 0x1C0000))
			{
				return 1;
			}
            break;
			
		case 3 :
			if ((st_dwCache_ME_in_AX0 == 0x120000) || (st_dwCache_ME_in_AX0 == 0x1C0000))
			{
				if ((st_dwCache_ME_in_AX1 == 0x120000) || (st_dwCache_ME_in_AX1 == 0x1C0000))
				{
					return 1;
				}
			}
            break;
	}
	return 0;
}


void	execute_write_access(uint32_t AX)	//1:AX0, 2:AX1, 3:AX0/1
{
	switch (AX)
	{
		case 1	:
			CuWriteWord (&MKY43.REG.WHCR0, 1);
			st_byBusy[0][0] = 0;
			st_byBusy[0][1] = 0;
			st_byAccessReg[0][0] = CuReadWord(&MKY43.REG.WHPB0[2/*1*/]) >> 8;
			st_byAccessReg[0][1] = CuReadWord(&MKY43.REG.WHPB0[6/*3*/]) >> 8;	
			break;
			
		case 2	:
			CuWriteWord (&MKY43.REG.WHCR1, 2);
			st_byBusy[1][0] = 0;
			st_byBusy[1][1] = 0;
			st_byAccessReg[1][0] = CuReadWord(&MKY43.REG.WHPB1[2/*1*/]) >> 8;
			st_byAccessReg[1][1] = CuReadWord(&MKY43.REG.WHPB1[6/*3*/]) >> 8;
			break;
			
		case 3	:
			CuWriteWord (&MKY43.REG.WHCR0, 1);
			CuWriteWord (&MKY43.REG.WHCR1, 2);
			st_byBusy[0][0] = 0;
			st_byBusy[0][1] = 0;
			st_byBusy[1][0] = 0;
			st_byBusy[1][1] = 0;
			st_byAccessReg[0][0] = CuReadWord(&MKY43.REG.WHPB0[2/*1*/]) >> 8;
			st_byAccessReg[0][1] = CuReadWord(&MKY43.REG.WHPB0[6/*3*/]) >> 8;
			st_byAccessReg[1][0] = CuReadWord(&MKY43.REG.WHPB1[2/*1*/]) >> 8;
			st_byAccessReg[1][1] = CuReadWord(&MKY43.REG.WHPB1[6/*3*/]) >> 8;
			break;
	}
}


uint16_t    ResetMKY44_MC02A (void)
{
	uint16_t    timeout = 0;
	uint16_t    byRead_EchoBack = 0xFFFF;
		
	CuWriteDWord (&MKY43.REG.WHPB0[0], 0xEF927A15);
	CuWriteDWord (&MKY43.REG.WHPB0[4/*2*/], 0xAF157A92);
		
	CuWriteWord (&MKY43.REG.WHCR0, 1);
	
	do
	{
        wait_ms(1);
		
		CuWriteWord (&MKY43.REG.RHCR0, 3);
		byRead_EchoBack = CuReadWord(&MKY43.REG.RHPB0[0]);
		
		if (timeout++ > 500)	return 1;
			
	}while(byRead_EchoBack != 0x3F3F);
	
	return 0;	
}


uint16_t	CancleResetWarnigState(void)
{
	uint16_t    timeout = 0;
	uint16_t    byRead_EchoBack = 0xFFFF;
	
    CuWriteWord (&MKY43.REG.RHCR0, 3);
    CuWriteWord (&MKY43.REG.RHCR1, 4);
  
    byRead_EchoBack = CuReadWord(&MKY43.REG.RHPB0[0]);

	if (byRead_EchoBack != 0x3F3F)
	{
		return 0x10;	//NOT_RESET_CODE;
	}
  
    // Reset Warning State
    CuWriteDWord (&MKY43.REG.WHPB0[0], 0x3F3F3F3F);
    CuWriteDWord (&MKY43.REG.WHPB0[4/*2*/], 0x3F3F3F3F);
	CuWriteDWord (&MKY43.REG.WHPB1[0], 0x3F3F3F3F);
    CuWriteDWord (&MKY43.REG.WHPB1[4/*2*/], 0x3F3F3F3F);
    
    CuWriteWord (&MKY43.REG.WHCR0, 1);
    CuWriteWord (&MKY43.REG.WHCR1, 2);
  
    do
	{
        wait_ms(1);
		
		CuWriteWord (&MKY43.REG.RHCR0, 3);
		CuWriteWord (&MKY43.REG.RHCR1, 4);
		byRead_EchoBack = (CuReadWord(&MKY43.REG.RHPB0[0]) & 0xFFF0);           //STMC DI MASK
		byRead_EchoBack |= (CuReadWord(&MKY43.REG.RHPB0[4/*2*/]) & 0xFFF0);     
		byRead_EchoBack |= (CuReadWord(&MKY43.REG.RHPB1[0]) & 0xFFF0);          
		byRead_EchoBack |= (CuReadWord(&MKY43.REG.RHPB1[4/*2*/]) & 0xFFF0);     
		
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
	
	if (AX == 1)
	{		
		CuWriteDWord (&MKY43.REG.WHPB0[0], 0x05000000 | TPC | write_access_trigger(0,0));	    // 목적지(TPC)
		CuWriteDWord (&MKY43.REG.WHPB0[4/*2*/], 0x07000000 | LS  | write_access_trigger(0,1));	// 저속(LS)
		CuWriteDWord (&MKY43.REG.WHPB1[0], 0x08000000 | US | write_access_trigger(1,0));		// 고속(US)
		CuWriteDWord (&MKY43.REG.WHPB1[4/*2*/], 0x09000000 | ACC  | write_access_trigger(1,1));	// 가감속(DR/UR)
	}
	else if (AX == 2)
	{
		CuWriteDWord (&MKY43.REG.WHPB0[0], 0x15000000 | TPC | write_access_trigger(0,0));
		CuWriteDWord (&MKY43.REG.WHPB0[4/*2*/], 0x17000000 | LS  | write_access_trigger(0,1));
		CuWriteDWord (&MKY43.REG.WHPB1[0], 0x18000000 | US | write_access_trigger(1,0));
		CuWriteDWord (&MKY43.REG.WHPB1[4/*2*/], 0x19000000 | ACC  | write_access_trigger(1,1));
	}
	
	CuWriteWord (&MKY43.REG.WHCR0, 1);
	CuWriteWord (&MKY43.REG.WHCR1, 2);
	
    bySend_WriteAccess[0] = CuReadWord(&MKY43.REG.WHPB0[2/*1*/]) & 0xFF00;
	bySend_WriteAccess[1] = CuReadWord(&MKY43.REG.WHPB0[6/*3*/]) & 0xFF00;
	bySend_WriteAccess[2] = CuReadWord(&MKY43.REG.WHPB1[2/*1*/]) & 0xFF00;
	bySend_WriteAccess[3] = CuReadWord(&MKY43.REG.WHPB1[6/*3*/]) & 0xFF00;
	
	do
	{
        wait_ms(1);
		
		CuWriteWord (&MKY43.REG.RHCR0, 3);
		CuWriteWord (&MKY43.REG.RHCR1, 4);
        byRead_EchoBack = (CuReadWord(&MKY43.REG.RHPB0[2/*1*/]) & 0xFF00) - bySend_WriteAccess[0];
		byRead_EchoBack |= (CuReadWord(&MKY43.REG.RHPB0[6/*3*/]) & 0xFF00) - bySend_WriteAccess[1];
		byRead_EchoBack |= (CuReadWord(&MKY43.REG.RHPB1[2/*1*/]) & 0xFF00) - bySend_WriteAccess[2];
        byRead_EchoBack |= (CuReadWord(&MKY43.REG.RHPB1[6/*3*/]) & 0xFF00) - bySend_WriteAccess[3];
		
		if (timeout++ > 100)	return 0x100;
			
	}while(byRead_EchoBack != 0x0000);
	
	return 0;	
}


uint16_t InitMotionParameter (void)
{
	uint16_t    timeout = 0;
	uint16_t    bySend_WriteAccess[4] = {0xFE00 , 0xFE00 , 0xFE00 , 0xFE00};
	uint16_t    byRead_EchoBack = 0xFF;
		
	CuWriteDWord (&MKY43.REG.WHPB0[0], 0x05000000 | 20000 | write_access_trigger(0,0));								    // 목적지(TPC) = 20000
	CuWriteDWord (&MKY43.REG.WHPB0[4/*2*/], 0x07000000 | 160  | write_access_trigger(0,1));								// 저속(LS) = 3000
	CuWriteDWord (&MKY43.REG.WHPB1[0], 0x08000000 | 10000/*12500*/ | write_access_trigger(1,0));				        // 고속(US) = 10000
	CuWriteDWord (&MKY43.REG.WHPB1[4/*2*/], 0x09000000 | 0x070070/*1110 | (219<<13)*/  | write_access_trigger(1,1));	//가감속
	
	CuWriteWord (&MKY43.REG.WHCR0, 1);
	CuWriteWord (&MKY43.REG.WHCR1, 2);
	
    bySend_WriteAccess[0] = CuReadWord(&MKY43.REG.WHPB0[2/*1*/]) & 0xFF00;
	bySend_WriteAccess[1] = CuReadWord(&MKY43.REG.WHPB0[6/*3*/]) & 0xFF00;
	bySend_WriteAccess[2] = CuReadWord(&MKY43.REG.WHPB1[2/*1*/]) & 0xFF00;
	bySend_WriteAccess[3] = CuReadWord(&MKY43.REG.WHPB1[6/*3*/]) & 0xFF00;
	
	do
	{
        wait_ms(1);
        
        CuWriteWord (&MKY43.REG.RHCR0, 3);
		CuWriteWord (&MKY43.REG.RHCR1, 4);
        byRead_EchoBack = (CuReadWord(&MKY43.REG.RHPB0[2/*1*/]) & 0xFF00) - bySend_WriteAccess[0];
		byRead_EchoBack |= (CuReadWord(&MKY43.REG.RHPB0[6/*3*/]) & 0xFF00) - bySend_WriteAccess[1];
		byRead_EchoBack |= (CuReadWord(&MKY43.REG.RHPB1[2/*1*/]) & 0xFF00) - bySend_WriteAccess[2];
        byRead_EchoBack |= (CuReadWord(&MKY43.REG.RHPB1[6/*3*/]) & 0xFF00) - bySend_WriteAccess[3];
		
		if (timeout++ > 100)	return 0x100;
			
	}while(byRead_EchoBack != 0x0000);
	
	return 0;	
}


uint16_t SetPattenMemory (uint16_t AX, uint32_t COM_CODE, uint32_t PN)
{
	uint16_t    timeout = 0;
	uint16_t    bySend_WriteAccess = 0xFE00;
	uint16_t    byRead_EchoBack = 0xFF;
	
	if(AX == 1)
	{
		CuWriteDWord (&MKY43.REG.WHPB0[0], 0x04000000 | (COM_CODE << 16) | (PN << 8) | write_access_trigger(0,0));
	}
	else if(AX == 2)
	{
		CuWriteDWord (&MKY43.REG.WHPB0[0], 0x14000000 | (COM_CODE << 16) | (PN << 8) | write_access_trigger(0,0));
	}
	
	CuWriteWord (&MKY43.REG.WHCR0, 1);
	
	bySend_WriteAccess = CuReadWord(&MKY43.REG.WHPB0[2/*1*/]) & 0xFF00;
	
	do
	{
		wait_ms(1);
        
		CuWriteWord (&MKY43.REG.RHCR0, 3);
        byRead_EchoBack = (CuReadWord(&MKY43.REG.RHPB0[2/*1*/]) & 0xFF00) - bySend_WriteAccess;
		
		if (timeout++ > 100)	return 0x1000;
			
	}while(byRead_EchoBack != 0x0000);
	
	return 0;		
}

void SetWPR (uint32_t DATA,  uint32_t REG)
{
	CuWriteDWord (&MKY43.REG.WHPB0[0], 0x20000000 | DATA | write_access_trigger(0,0));
	CuWriteDWord (&MKY43.REG.WHPB0[4/*2*/], 0x04000000 | (REG << 16) | write_access_trigger(0,1));
	
    execute_write_access(1);
	//CuWriteWord (&MKY43.REG.WHCR0, 1);
}

//void Fork1Stop(void)
//{
//	uint16_t timeout = 0;
//	uint16_t bySend_WriteAccess = 0xFE;
//	uint16_t byRead_EchoBack = 0xFF;
//	
//	CuWriteDWord(MKY43.REG.WHPB0[2], 0x04000000/*REG_DWORD_COM*/ | 0x060000/*COM_Deceleration stop*/ | write_access_trigger(0,0));
//	CuWriteWord (MKY43.REG.WHCR0, 1);
//	
//	bySend_WriteAccess = CuReadByte(&MKY43.REG.WHPB0[3][1]);
//	
//	do
//	{
//		DELAY_US(1000L);
//		
//		CuWriteWord (MKY43.REG.RHCR0, 3);
//		CuWriteWord (MKY43.REG.RHCR1, 4);
//  	byRead_EchoBack = CuReadByte(&MKY43.REG.RHPB0[1][1]) - bySend_WriteAccess[0];
//		byRead_EchoBack |= CuReadByte(&MKY43.REG.RHPB0[3][1]) - bySend_WriteAccess[1];
//		byRead_EchoBack |= CuReadByte(&MKY43.REG.RHPB1[1][1]) - bySend_WriteAccess[2];
//  	byRead_EchoBack |= CuReadByte(&MKY43.REG.RHPB1[3][1]) - bySend_WriteAccess[3];
//		
//		if (timeout++ > 100)	return 0x100;
//			
//	}while(byRead_EchoBack != 0x0000);
//	
//	return 0;	
//	
//	
//	// 모니터링으로 변경하는 부분까지 작성
//}


uint16_t	InitMKY44_MC02A (void)
{
	uint16_t    result = 0;
    
    uint16_t    FKUS1_PPS,    FKLS1_PPS,    FKACC1_PPS2,    FKDEC1_PPS2;      // 자동 화물 無
    uint16_t    FKUS2_PPS,    FKLS2_PPS,    FKACC2_PPS2,    FKDEC2_PPS2;      // 자동 화물 有
    uint16_t    FKUS3_PPS,    FKLS3_PPS,    FKACC3_PPS2,    FKDEC3_PPS2;      // 수동
    uint16_t    FKUS4_PPS,    FKLS4_PPS,    FKACC4_PPS2,    FKDEC4_PPS2;      // 수동 원점확인/강제모드
    
    // 자동 화물 無
    FKUS1_PPS   = BOUND ((uint16_t) (FKUS1 * FK_MPM2PPS), 12500, 10);
    FKLS1_PPS   = BOUND ((uint16_t) (FKLS1 * FK_MPM2PPS), 12500, 10);
    FKACC1_PPS2 = BOUND ((uint16_t) (FKACC1 * FK_MPS2toPPS2 / 100), 1542, 1);   // MKY43-MC02A User's Manual page1-5
    FKDEC1_PPS2 = BOUND ((uint16_t) (FKDEC1 * FK_MPS2toPPS2 / 100), 1542, 1);   // [pps/10ms]
    
    // 자동 화물 有
    FKUS2_PPS   = BOUND ((uint16_t) (FKUS2 * FK_MPM2PPS), 12500, 10);
    FKLS2_PPS   = BOUND ((uint16_t) (FKLS2 * FK_MPM2PPS), 12500, 10);
    FKACC2_PPS2 = BOUND ((uint16_t) (FKACC2 * FK_MPS2toPPS2 / 100), 1542, 1);
    FKDEC2_PPS2 = BOUND ((uint16_t) (FKDEC2 * FK_MPS2toPPS2 / 100), 1542, 1);

    // 수동
    FKUS3_PPS   = BOUND ((uint16_t) (FKUS3 * FK_MPM2PPS), 12500, 10);
    FKLS3_PPS   = BOUND ((uint16_t) (FKLS3 * FK_MPM2PPS), 12500, 10);
    FKACC3_PPS2 = BOUND ((uint16_t) (FKACC3 * FK_MPS2toPPS2 / 100), 1542, 1);
    FKDEC3_PPS2 = BOUND ((uint16_t) (FKDEC3 * FK_MPS2toPPS2 / 100), 1542, 1);
    
    // 수동 원점확인/강제모드
    FKUS4_PPS   = BOUND ((uint16_t) (FKUS4 * FK_MPM2PPS), 12500, 10);
    FKLS4_PPS   = BOUND ((uint16_t) (FKLS4 * FK_MPM2PPS), 12500, 10);
    FKACC4_PPS2 = BOUND ((uint16_t) (FKACC4 * FK_MPS2toPPS2 / 100), 1542, 1);
    FKDEC4_PPS2 = BOUND ((uint16_t) (FKDEC4 * FK_MPS2toPPS2 / 100), 1542, 1);
    
    FK1STRK_L_P = (int32_t) (FK1STROKE_L * FK_MM2PULSE);
    FK1STRK_R_P = (int32_t) (FK1STROKE_R * FK_MM2PULSE);
    FK2STRK_L_P = (int32_t) (FK2STROKE_L * FK_MM2PULSE);
    FK2STRK_R_P = (int32_t) (FK2STROKE_R * FK_MM2PULSE);
    
            
    // Init MKY44-MC02A
	result = ResetMKY44_MC02A();
	result += CancleResetWarnigState();
	
	// AX0 - FK1 //
	result += SetMotionParameter(1, 0, FKLS1_PPS, FKUS1_PPS, (FKACC1_PPS2| FKDEC1_PPS2 << 12));
	result += SetPattenMemory(1, 0x1E, 0x1);		//Write PattenMemory AX0-1	    //수동 중앙
	result += SetMotionParameter(1, FK1STRK_L_P, FKLS1_PPS, FKUS1_PPS, (FKACC1_PPS2 | FKDEC1_PPS2 << 12));
	result += SetPattenMemory(1, 0x1E, 0x2);		//Write PattenMemory AX0-2	    //수동 좌
	result += SetMotionParameter(1, -FK1STRK_R_P, FKLS1_PPS, FKUS1_PPS, (FKACC1_PPS2 | FKDEC1_PPS2 << 12));
	result += SetPattenMemory(1, 0x1E, 0x3);		//Write PattenMemory AX0-3	    //수동 우

	result += SetMotionParameter(1, 0, FKLS2_PPS, FKUS2_PPS, (FKACC2_PPS2| FKDEC2_PPS2 << 12));
	result += SetPattenMemory(1, 0x1E, 0x4);		//Write PattenMemory AX0-4	    //자동 화물有 중앙
	result += SetMotionParameter(1, FK1STRK_L_P, FKLS2_PPS, FKUS2_PPS, (FKACC2_PPS2 | FKDEC2_PPS2 << 12));
	result += SetPattenMemory(1, 0x1E, 0x5);		//Write PattenMemory AX0-5	    //자동 화물有 좌
	result += SetMotionParameter(1, -FK1STRK_R_P, FKLS2_PPS, FKUS2_PPS, (FKACC2_PPS2 | FKDEC2_PPS2 << 12));
	result += SetPattenMemory(1, 0x1E, 0x6);		//Write PattenMemory AX0-6	    //자동 화물有 우

	result += SetMotionParameter(1, 0, FKLS3_PPS, FKUS3_PPS, (FKACC3_PPS2| FKDEC3_PPS2 << 12));
	result += SetPattenMemory(1, 0x1E, 0x7);	    //Write PattenMemory AX0-7		//수동 중앙
	result += SetMotionParameter(1, FK1STRK_L_P, FKLS3_PPS, FKUS3_PPS, (FKACC3_PPS2 | FKDEC3_PPS2 << 12));
	result += SetPattenMemory(1, 0x1E, 0x8);	    //Write PattenMemory AX0-8		//수동 좌
	result += SetMotionParameter(1, -FK1STRK_R_P, FKLS3_PPS, FKUS3_PPS, (FKACC3_PPS2 | FKDEC3_PPS2 << 12));
	result += SetPattenMemory(1, 0x1E, 0x9);	    //Write PattenMemory AX0-9		//수동 우
    
    result += SetMotionParameter(1, 0, FKLS4_PPS, FKUS4_PPS, (FKACC4_PPS2| FKDEC4_PPS2 << 12));
	result += SetPattenMemory(1, 0x1E, 0xA);	    //Write PattenMemory AX0-A		//수동 원점확인/강제모드 중앙
	result += SetMotionParameter(1, FK1STRK_L_P, FKLS4_PPS, FKUS4_PPS, (FKACC4_PPS2 | FKDEC4_PPS2 << 12));
	result += SetPattenMemory(1, 0x1E, 0xB); 	    //Write PattenMemory AX0-B	    //수동 원점확인/강제모드 좌
	result += SetMotionParameter(1, -FK1STRK_R_P, FKLS4_PPS, FKUS4_PPS, (FKACC4_PPS2 | FKDEC4_PPS2 << 12));
	result += SetPattenMemory(1, 0x1E, 0xC); 	    //Write PattenMemory AX0-C	    //수동 원점확인/강제모드 우
	
	// AX1 - FK2 //
	result += SetMotionParameter(2, 0, FKLS1_PPS, FKUS1_PPS, (FKACC1_PPS2| FKDEC1_PPS2 << 12));
	result += SetPattenMemory(2, 0x1E, 0x1);		//Write PattenMemory AX1-1	    //자동 화물無 중앙
	result += SetMotionParameter(2, FK2STRK_L_P, FKLS1_PPS, FKUS1_PPS, (FKACC1_PPS2 | FKDEC1_PPS2 << 12));
	result += SetPattenMemory(2, 0x1E, 0x2);		//Write PattenMemory AX1-2	    //자동 화물無 좌
	result += SetMotionParameter(2, -FK2STRK_R_P, FKLS1_PPS, FKUS1_PPS, (FKACC1_PPS2 | FKDEC1_PPS2 << 12));
	result += SetPattenMemory(2, 0x1E, 0x3);		//Write PattenMemory AX1-3	    //자동 화물無 우

	result += SetMotionParameter(2, 0, FKLS2_PPS, FKUS2_PPS, (FKACC2_PPS2| FKDEC2_PPS2 << 12));
	result += SetPattenMemory(2, 0x1E, 0x4);		//Write PattenMemory AX1-4	    //자동 화물有 중앙
	result += SetMotionParameter(2, FK2STRK_L_P, FKLS2_PPS, FKUS2_PPS, (FKACC2_PPS2 | FKDEC2_PPS2 << 12));
	result += SetPattenMemory(2, 0x1E, 0x5);		//Write PattenMemory AX1-5	    //자동 화물有 좌
	result += SetMotionParameter(2, -FK2STRK_R_P, FKLS2_PPS, FKUS2_PPS, (FKACC2_PPS2 | FKDEC2_PPS2 << 12));
	result += SetPattenMemory(2, 0x1E, 0x6);		//Write PattenMemory AX1-6	    //자동 화물有 우

	result += SetMotionParameter(2, 0, FKLS3_PPS, FKUS3_PPS, (FKACC3_PPS2| FKDEC3_PPS2 << 12));
	result += SetPattenMemory(2, 0x1E, 0x7);	    //Write PattenMemory AX1-7		//수동 중앙
	result += SetMotionParameter(2, FK2STRK_L_P, FKLS3_PPS, FKUS3_PPS, (FKACC3_PPS2 | FKDEC3_PPS2 << 12));
	result += SetPattenMemory(2, 0x1E, 0x8);	    //Write PattenMemory AX1-8		//수동 좌
	result += SetMotionParameter(2, -FK2STRK_R_P, FKLS3_PPS, FKUS3_PPS, (FKACC3_PPS2 | FKDEC3_PPS2 << 12));
	result += SetPattenMemory(2, 0x1E, 0x9);	    //Write PattenMemory AX1-9		//수동 우
    
    result += SetMotionParameter(2, 0, FKLS4_PPS, FKUS4_PPS, (FKACC4_PPS2| FKDEC4_PPS2 << 12));
	result += SetPattenMemory(2, 0x1E, 0xA);	    //Write PattenMemory AX1-A		//수동 원점확인/강제모드 중앙
	result += SetMotionParameter(2, FK2STRK_L_P, FKLS4_PPS, FKUS4_PPS, (FKACC4_PPS2 | FKDEC4_PPS2 << 12));
	result += SetPattenMemory(2, 0x1E, 0xB); 	    //Write PattenMemory AX1-B 	    //수동 원점확인/강제모드 좌
	result += SetMotionParameter(2, -FK2STRK_R_P, FKLS4_PPS, FKUS4_PPS, (FKACC4_PPS2 | FKDEC4_PPS2 << 12));
	result += SetPattenMemory(2, 0x1E, 0xC); 	    //Write PattenMemory AX1-C 	    //수동 원점확인/강제모드 우
    
	//result += InitMotionParameter();
	
	//SetWPR(0x009000, 0x1B);	        //PG1 초기값 0x009000 -> 사용안함. 추후 사용시 함수 개선/수정 필요
	//SetWPR(0xC08502, 0x1C);	        //PG2 초기값 0xC08500 -> 사용안함. 추후 사용시 함수 개선/수정 필요
    
    CuWriteDWord(&MKY43.REG.WHPB0[0], 0x00000000);		        //AXS
	//CuWriteDWord(&MKY43.REG.WHPB0[4/*2*/], 0x02000000);	    //PPC
    CuWriteDWord(&MKY43.REG.WHPB0[4/*2*/], 0x01000000);		    //LPC
    CuWriteDWord(&MKY43.REG.WHPB1[0], 0x10000000);		        //AXS
	//CuWriteDWord(&MKY43.REG.WHPB1[4/*2*/], 0x12000000);	    //PPC
    CuWriteDWord(&MKY43.REG.WHPB1[4/*2*/], 0x11000000);		    //LPC
    
    execute_write_access(3);
    
    Old_STMC_DO = 0;
		
	return	result;
}


//uint16_t	Fork1_PreManual(uint16_t sel, uint16_t dir)
//{
//	static uint16_t Result = 0;
//	static uint16_t st_bySequence = 0;
//	static uint16_t st_byDir = 0;
//	
//	switch( st_bySequence )
//	{	
//		case 0:
//			//AX0
//			//st_byBusy �̰� Ȱ��
//			CuWriteDWord(MKY43.REG.WHPB0[0], 0x04000000 | /*��������*/ | write_access_trigger(0,0));
//			CuWriteDWord(MKY43.REG.WHPB0[2], 0x04000000 | /*��������*/ | write_access_trigger(0,1));
//
//			st_bySequence=1;
//			Result = 1;
//			break;
//			
//		case 1:
//			CuWriteDWord(MKY43.REG.WHPB0[0], 0x00000000 | write_access_trigger(0,0));
//			CuWriteDWord(MKY43.REG.WHPB0[2], 0x02000000 | write_access_trigger(0,1));
//
//			st_bySequence=2;
//			Result = 2;
//
//		case 2:
//			if (/*��ưOFF*/)
//			{
//				CuWriteDWord(MKY43.REG.WHPB0[0], 0x00000000 | write_access_trigger(0,0));
//				CuWriteDWord(MKY43.REG.WHPB0[2], 0x04000000 | /*��������*/ | write_access_trigger(0,1));
//
//				st_bySequence=3;
//				Result = 3;
//			}
//			else
//			{
//				return 0xFF;		
//			}
//			
//		case 3:
//			CuWriteDWord(MKY43.REG.WHPB0[0], 0x00000000 | write_access_trigger(0,0));
//			CuWriteDWord(MKY43.REG.WHPB0[2], 0x02000000 | write_access_trigger(0,1));
//
//			st_bySequence=4;
//			Result = 4;
//
//		case 4:
//			if( has_stop_occured()==0 )
//			{		
//				return 2;	//CONTINUATION;
//			}
//
//			setExecuteFlag(0);
//			st_bySequence = 0;
//			Result = 1;
//			break;
//	}
//	execute_write_access();
//
//	return Result;
//}


uint8_t    UpdateSTMC_DI(void)
{
    uint8_t temp = 0;
    if ((MKY43.GM[3][2/*1*/] & 0x1F00) == 0x0000)  //0x04 0x0A
    {
        temp = MKY43.GM[3][0] & 0x0F;
    }
    if ((MKY43.GM[4][2/*1*/] & 0x1F00) == 0x1000)  //0x14 0x1A
    {
        temp |= ((MKY43.GM[4][0] & 0x0F) << 4);
    }
    return temp;
}


void UpdateSTMC_LPC(void)
{
    int32_t temp;
    
    if ((MKY43.GM[3][6/*3*/] & 0x1F00) == 0x0100)  //LPC
    //if ((MKY43.GM[3][6/*3*/] & 0x1F00) == 0x0200)  //PPC
    {
        temp = (int32_t)(MKY43.GM[3][4/*2*/] & 0xFFFF) | ((int32_t)(MKY43.GM[3][6/*3*/] & 0xFF) << 16);
        if (temp > 0x7FFFFF)    Fk1LPC = temp - 0x1000000;
        else    Fk1LPC = temp;
        //if (temp > 0x7FFFFF)    Fk1LPC = (int32_t)((float)(temp - 0x1000000) * FK_PULSE2MM);
        //else    Fk1LPC = (int32_t)((float)temp * FK_PULSE2MM);
    }
    
    if ((MKY43.GM[4][6/*3*/] & 0x1F00) == 0x1100)  //LPC
    //if ((MKY43.GM[4][6/*3*/] & 0x1F00) == 0x1200)  //PPC
    {
        temp = (int32_t)(MKY43.GM[4][4/*2*/] & 0xFFFF) | ((int32_t)(MKY43.GM[4][6/*3*/] & 0xFF) << 16);
        if (temp > 0x7FFFFF)    Fk2LPC = temp - 0x1000000;
        else    Fk2LPC = temp;
        //if (temp > 0x7FFFFF)    Fk2LPC = (int32_t)((float)(temp - 0x1000000) * FK_PULSE2MM);
        //else    Fk2LPC = (int32_t)((float)temp * FK_PULSE2MM);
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
		switch( st_bySequence )
		{	
			case 0:
				if((st_byBusy[0][0] != 1) || (st_byBusy[0][1] != 1) || (st_byBusy[1][0] != 1) || (st_byBusy[1][1] != 1))	return;
				// AX0
                CuWriteDWord(&MKY43.REG.WHPB0[0], 0x00000000);		//AXS
				CuWriteDWord(&MKY43.REG.WHPB0[4/*2*/], 0x04120000 | ((New_DO1 & 0xF) << 4) | write_access_trigger(0,1)); //COM
                // AX1
                CuWriteDWord(&MKY43.REG.WHPB1[0], 0x10000000);		//AXS
				CuWriteDWord(&MKY43.REG.WHPB1[4/*2*/], 0x14120000 | (New_DO1 & 0xF0) | write_access_trigger(1,1)); //COM
				
                st_bySequence=1;
				break;
			
			case 1:
				if((st_byBusy[0][0] != 1) || (st_byBusy[0][1] != 1) || (st_byBusy[1][0] != 1) || (st_byBusy[1][1] != 1))	return;
				// AX0
                CuWriteDWord(&MKY43.REG.WHPB0[0], 0x00000000);		    //AXS
				//CuWriteDWord(&MKY43.REG.WHPB0[4/*2*/], 0x02000000);	//PPC
                CuWriteDWord(&MKY43.REG.WHPB0[4/*2*/], 0x01000000);		//LPC
				// AX1
                CuWriteDWord(&MKY43.REG.WHPB1[0], 0x10000000);		    //AXS
				//CuWriteDWord(&MKY43.REG.WHPB1[4/*2*/], 0x12000000);	//PPC            
                CuWriteDWord(&MKY43.REG.WHPB1[4/*2*/], 0x11000000);		//LPC            
                st_bySequence=0;
				Old_STMC_DO = New_DO1;
				flgBusy = 0;
				break;

		}
		execute_write_access(3);	//AX0, AX1
	}
}


void    Fork_Auto(uint16_t AX, uint16_t AX0DIR, uint16_t AX1DIR)
{
	static uint16_t st_bySequence = 0;
	
	switch( st_bySequence )
	{	
		case 0:
			if (AX & 0x1)   // FK1
            {
                if((st_byBusy[0][0] != 1) || (st_byBusy[0][1] != 1))	return;
                switch (AX0DIR)
                {
                    case 0	:CuWriteDWord(&MKY43.REG.WHPB0[0], 0x04000000 | 0x1D0700/*패턴1변경*/ | write_access_trigger(0,0));	break;
                    case 1	:CuWriteDWord(&MKY43.REG.WHPB0[0], 0x04000000 | 0x1D0800/*패턴2변경*/ | write_access_trigger(0,0));	break;
                    case 2	:CuWriteDWord(&MKY43.REG.WHPB0[0], 0x04000000 | 0x1D0900/*패턴3변경*/ | write_access_trigger(0,0));	break;
                }
                CuWriteDWord(&MKY43.REG.WHPB0[4/*2*/], 0x04000000 | 0x0A0000/*구동 지령*/ | write_access_trigger(0,1));

                if (AX == 1)   st_bySequence = 1;
			}
            if (AX & 0x2)   // FK2
            {
                if((st_byBusy[1][0] != 1) || (st_byBusy[1][1] != 1))	return;
                switch (AX1DIR)
                {
                    case 0	:CuWriteDWord(&MKY43.REG.WHPB1[0], 0x14000000 | 0x1D0700/*패턴1변경*/ | write_access_trigger(1,0));	break;
                    case 1	:CuWriteDWord(&MKY43.REG.WHPB1[0], 0x14000000 | 0x1D0800/*패턴2변경*/ | write_access_trigger(1,0));	break;
                    case 2	:CuWriteDWord(&MKY43.REG.WHPB1[0], 0x14000000 | 0x1D0900/*패턴3변경*/ | write_access_trigger(1,0));	break;
                }
                CuWriteDWord(&MKY43.REG.WHPB1[4/*2*/], 0x14000000 | 0x0A0000/*구동 지령*/ | write_access_trigger(1,1));

                st_bySequence = 1;    
            }
                
            break;
			
		case 1:
            if (AX & 0x1)
            {
                if((st_byBusy[0][0] != 1) || (st_byBusy[0][1] != 1))	return;
                CuWriteDWord(&MKY43.REG.WHPB0[0], 0x00000000);		    //AXS
                //CuWriteDWord(&MKY43.REG.WHPB0[4/*2*/], 0x02000000);	//PPC
                CuWriteDWord(&MKY43.REG.WHPB0[4/*2*/], 0x01000000);		//LPC

                if (AX == 1)    st_bySequence=2;
			}
            if (AX & 0x2)
            {
                if((st_byBusy[1][0] != 1) || (st_byBusy[1][1] != 1))	return;
                CuWriteDWord(&MKY43.REG.WHPB1[0], 0x10000000);		    //AXS
                //CuWriteDWord(&MKY43.REG.WHPB1[4/*2*/], 0x12000000);	//PPC
                CuWriteDWord(&MKY43.REG.WHPB1[4/*2*/], 0x11000000);		//LPC

                st_bySequence=2; 
            }
			break;

		case 2:
			if (AX & 0x1)
            {
                if(stop_occured(1) == 0)    return;
                if((st_byBusy[0][0] != 1) || (st_byBusy[0][1] != 1))	return;
                CuWriteDWord(&MKY43.REG.WHPB0[0], 0x00000000 | write_access_trigger(0,0));	//AXS
                //CuWriteDWord(&MKY43.REG.WHPB0[4/*2*/], 0x02000000);		                //PPC
                CuWriteDWord(&MKY43.REG.WHPB0[4/*2*/], 0x01000000);		                    //LPC

                if (AX == 1)
                {
                    flg_Mky44Execute = 0;
                    st_bySequence = 0;
                }
            }
            if (AX & 0x2)
            {
                if(stop_occured(2) == 0)    return;
                if((st_byBusy[1][0] != 1) || (st_byBusy[1][1] != 1))	return;
                CuWriteDWord(&MKY43.REG.WHPB1[0], 0x10000000 | write_access_trigger(1,0));	//AXS
                //CuWriteDWord(&MKY43.REG.WHPB1[4/*2*/], 0x12000000);		                //PPC
                CuWriteDWord(&MKY43.REG.WHPB1[4/*2*/], 0x11000000);		                    //LPC

                flg_Mky44Execute = 0;
                st_bySequence = 0; 
            }
			break;
	}
	execute_write_access(AX);
}


void Fork_Manual(uint16_t FKNUM, uint16_t DIR)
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
            fStep = &Fk1Step;
            fWHPB00 = &MKY43.REG.WHPB0[0];
            fWHPB01 = &MKY43.REG.WHPB0[4/*2*/];
            AXCom = 0;
            break;
        
        case 2 :
            fStep = &Fk2Step;
            fWHPB00 = &MKY43.REG.WHPB1[0];
            fWHPB01 = &MKY43.REG.WHPB1[4/*2*/];
            AXCom = 0x10000000;
            break; 
            
        default :
            return;
    }
	
	switch(*fStep)
	{	
		case 0:
			if((st_byBusy[AX][0] != 1) || (st_byBusy[AX][1] != 1))	return;
			switch (DIR)
			{
				case 0	:CuWriteDWord(fWHPB00, 0x04000000 | AXCom | 0x1D0100/*패턴1변경*/ | write_access_trigger(AX,0));	break;
				case 1	:CuWriteDWord(fWHPB00, 0x04000000 | AXCom | 0x1D0200/*패턴2변경*/ | write_access_trigger(AX,0));	break;
				case 2	:CuWriteDWord(fWHPB00, 0x04000000 | AXCom | 0x1D0300/*패턴3변경*/ | write_access_trigger(AX,0));	break;
			}
			CuWriteDWord(fWHPB01, 0x04000000 | AXCom | 0x0A0000/*구동 지령*/ | write_access_trigger(AX,1));
			*fStep = 1;
            FkManCmdStop = 0;
			break;
			
		case 1:
			if((st_byBusy[AX][0] != 1) || (st_byBusy[AX][1] != 1))	return;
			CuWriteDWord(fWHPB00, 0x00000000 | AXCom);		// AXS
			//CuWriteDWord(fWHPB01, 0x02000000 | AXCom);	// PPC
            CuWriteDWord(fWHPB01, 0x01000000 | AXCom);		// LPC
			*fStep = 2;
			break;

		case 2:
			if(stop_occured(FKNUM) == 0)
			{		
				if (FkManCmdStop)
				{
					if((st_byBusy[AX][0] != 1) || (st_byBusy[AX][1] != 1))	return;
					CuWriteDWord(fWHPB00, 0x00000000 | AXCom);		                            //AXS
					CuWriteDWord(fWHPB01, 0x04060000 | AXCom | write_access_trigger(AX,1));		//COM
					*fStep = 1;
					FkManCmdStop = 0;
					break;	
				}
				return;
			}
			if((st_byBusy[AX][0] != 1) || (st_byBusy[AX][1] != 1))	return;					
			CuWriteDWord(fWHPB00, 0x00000000 | AXCom | write_access_trigger(AX,0));		//AXS
			//CuWriteDWord(fWHPB01, 0x02000000 | AXCom);		                        // PPC
            CuWriteDWord(fWHPB01, 0x01000000 | AXCom);		                            // LPC
			flg_Mky44Execute = 0;
			*fStep = 0;
			break;
	}
	execute_write_access(FKNUM);	//AX0
}


void	Fork_Home(uint16_t  FKNUM)
{
//	static uint16_t Fk1Step = 0x10;
//  static uint16_t Fk2Step = 0x10;
   
	uint16_t    sensor;
    uint16_t    AX = FKNUM - 1; 
    uint32_t    AXCom;

    uint16_t*   fStep;
    STDI_L*     fST_SEN;
    volatile uint16_t*   fWHPB00;
    volatile uint16_t*   fWHPB01;
    
    switch (FKNUM)
    {
        case 1 :    // FK1
            fStep = &Fk1Step;
            fST_SEN = &ST7L;
            fWHPB00 = &MKY43.REG.WHPB0[0];
            fWHPB01 = &MKY43.REG.WHPB0[4/*2*/];
            AXCom = 0;
            break;
        
        case 2 :    // FK2
            fStep = &Fk2Step;
            fST_SEN = &ST9L;
            fWHPB00 = &MKY43.REG.WHPB1[0];
            fWHPB01 = &MKY43.REG.WHPB1[4/*2*/];
            AXCom = 0x10000000;
            break; 
            
        default :
            return;
    }
	
	switch(*fStep)
	{
		case 0x10 :
			if((st_byBusy[AX][0] != 1) || (st_byBusy[AX][1] != 1))	return;
            CuWriteDWord(fWHPB00, 0x00000000 | AXCom);		//AXS
			CuWriteDWord(fWHPB01, 0x04000000 | AXCom | 0x1D0A00/*패턴A변경*/ | write_access_trigger(AX,1));
			sensor = fST_FCL | (fST_FCR << 1) | (fST_GWL << 2) | (fST_GWR << 3);	
			*fStep = sensor & 0x0F;
			break;
			
		case 0 : // 0000
		case 1 : // 0001 (FCL : ON)	
		case 2 : // 0010 (FCR : ON)	
		case 3 : // 0011 (FCL, FCR : ON)
        case 9 : // 1001 (GWR, FCL : ON)
        case 7 : // 0111 (GWL, FCL, FCR : ON)
		case 8 : // 1000 (GWR : ON)
        case 11: // 1000 (GWR, FCL, FCR : ON)
			// 좌측 이동
			if((st_byBusy[AX][0] != 1) || (st_byBusy[AX][1] != 1))	return;
            CuWriteDWord(fWHPB00, 0x04100000 | AXCom | write_access_trigger(AX,0));		//COM CW
			CuWriteDWord(fWHPB01, 0x04040000 | AXCom | write_access_trigger(AX,1));		//COM
			*fStep = 0x11;
			break;
        
		case 6 : // 0110 (GWL, FCR : ON)	
		case 4 : // 0100 (GWL : ON)
			// 우측 이동
			if((st_byBusy[AX][0] != 1) || (st_byBusy[AX][1] != 1))	return;
            CuWriteDWord(fWHPB00, 0x04110000 | AXCom | write_access_trigger(AX,0));		
			CuWriteDWord(fWHPB01, 0x04040000 | AXCom | write_access_trigger(AX,1));		//COM
			*fStep = 0x12;
			break;
        
        case 0x14 : // 정지확인
            if(stop_occured(FKNUM) != 0) *fStep = 4;	// 우측 이동
            break;
			
		case 0x11 :
			// GWL 센서 감지 후 감속정지
			if(!fST_GWL || fST_FCL)	return;
			if((st_byBusy[AX][0] != 1) || (st_byBusy[AX][1] != 1))	return;
			CuWriteDWord(fWHPB00, 0x00000000 | AXCom);		                            //AXS
			CuWriteDWord(fWHPB01, 0x04060000 | AXCom | write_access_trigger(AX,1));		//COM
            *fStep = 0x14;
			break;
						
		case 0x12 :	
			// 중앙 센서 감지 후 감속정지
			if(!(fST_FCL && fST_FCR))	return;
			if((st_byBusy[AX][0] != 1) || (st_byBusy[AX][1] != 1))	return;
			CuWriteDWord(fWHPB00, 0x00000000 | AXCom);		                            //AXS
			CuWriteDWord(fWHPB01, 0x04060000 | AXCom | write_access_trigger(AX,1));		//COM		
			*fStep = 0x13;
			break;
			
		case 0x13 :
			//정지 확인후 완료
			if(stop_occured(FKNUM) == 0)	return;
			if((st_byBusy[AX][0] != 1) || (st_byBusy[AX][1] != 1))	return;
			CuWriteDWord(fWHPB00, 0x00000000 | AXCom | write_access_trigger(AX,0));		//AXS
			//CuWriteDWord(fWHPB01, 0x02000000 | AXCom);		                        //PPC
            CuWriteDWord(fWHPB01, 0x01000000 | AXCom);		                            //LPC
			if ((Fk1Step == 0x13) && (Fk2Step == 0x13))
            {                
                flgFIN_FkHome = 1;
                //flg_Mky44Execute = 0;
                Fk1Step = 0x10;
                Fk2Step = 0x10;
            }          
            break;
			
		default :
			//센서 이상
			*fStep = 0x10;
			return;
	}
	execute_write_access(FKNUM);
}


void ReadAndRecord_MC0xA_EchoBackData(void)
{
	uint16_t    byFMC, byMAW;
	uint16_t    byRead_EchoBack[2][2];
	uint32_t    dwRead_EchoBack[2][2];
	
    CuWriteWord (&MKY43.REG.RHCR0, 3);
    CuWriteWord (&MKY43.REG.RHCR1, 4);
  
    byRead_EchoBack[0][0] = CuReadWord(&MKY43.REG.RHPB0[2/*1*/]) >> 8;
    byRead_EchoBack[0][1] = CuReadWord(&MKY43.REG.RHPB0[6/*3*/]) >> 8;
	byRead_EchoBack[1][0] = CuReadWord(&MKY43.REG.RHPB1[2/*1*/]) >> 8;
    byRead_EchoBack[1][1] = CuReadWord(&MKY43.REG.RHPB1[6/*3*/]) >> 8;
  	
	dwRead_EchoBack[0][0] = CuReadDWord(&MKY43.REG.RHPB0[0]);
	dwRead_EchoBack[0][1] = CuReadDWord(&MKY43.REG.RHPB0[4/*2*/]);
	dwRead_EchoBack[1][0] = CuReadDWord(&MKY43.REG.RHPB1[0]);
	dwRead_EchoBack[1][1] = CuReadDWord(&MKY43.REG.RHPB1[4/*2*/]);
	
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
                    break;
				case 0x10:	//REG_AX1_AXS :
					st_dwCache_ME_in_AX1 = dwRead_EchoBack[byFMC][byMAW] & 0x1F0000;
					break;
			}
		}
	}
}


void ResetLPC_PPC (void)
{
	static uint16_t step = 0;  
    
    if((st_byBusy[0][0] != 1) || (st_byBusy[0][1] != 1) || (st_byBusy[1][0] != 1) || (st_byBusy[1][1] != 1))	return;

    switch (step)
    {
        case 0 :
            CuWriteDWord (&MKY43.REG.WHPB0[0], 0x20000000 | write_access_trigger(0,0));
            CuWriteDWord (&MKY43.REG.WHPB0[4/*2*/], 0x04160000 | write_access_trigger(0,1));  //FK1 LPC 초기값
            CuWriteDWord (&MKY43.REG.WHPB1[0], 0x20000000 | write_access_trigger(1,0));
            CuWriteDWord (&MKY43.REG.WHPB1[4/*2*/], 0x14160000 | write_access_trigger(1,1));  //FK2 LPC 초기값
            step++;
            break;
            
        case 1 :
            CuWriteDWord (&MKY43.REG.WHPB0[0], 0x20000000 | write_access_trigger(0,0));
            CuWriteDWord (&MKY43.REG.WHPB0[4/*2*/], 0x04140000 | write_access_trigger(0,1));  //FK1 PPC 초기값
            CuWriteDWord (&MKY43.REG.WHPB1[0], 0x20000000 | write_access_trigger(1,0));
            CuWriteDWord (&MKY43.REG.WHPB1[4/*2*/], 0x14140000 | write_access_trigger(1,1));  //FK2 PPC 초기값
            step++;
            break;
            
        case 2 :
            CuWriteDWord(&MKY43.REG.WHPB0[0], 0x00000000);		    //AXS
            //CuWriteDWord(&MKY43.REG.WHPB0[4/*2*/], 0x02000000);	//PPC
            CuWriteDWord(&MKY43.REG.WHPB0[4/*2*/], 0x01000000);		//LPC
            CuWriteDWord(&MKY43.REG.WHPB1[0], 0x10000000);		    //AXS
            //CuWriteDWord(&MKY43.REG.WHPB1[4/*2*/], 0x12000000); 	//PPC
            CuWriteDWord(&MKY43.REG.WHPB1[4/*2*/], 0x11000000);		//LPC
            step = 0;
            flg_Mky44Execute = 0;
            break;
    }
    execute_write_access(3);
}

void StopFork (uint16_t Type) // Type 1 : Deceleration Stop, 2 : Quick Stop
{
    if (Type == 1)
    {
        CuWriteDWord(&MKY43.REG.WHPB0[0], 0x00000000);		                                //AXS
        CuWriteDWord(&MKY43.REG.WHPB0[4/*2*/], 0x04060000 | write_access_trigger(0,1));		//COM
        CuWriteDWord(&MKY43.REG.WHPB1[0], 0x10000000);		                                //AXS
        CuWriteDWord(&MKY43.REG.WHPB1[4/*2*/], 0x14060000 | write_access_trigger(1,1));		//COM
    }
    else if (Type == 2)
    {
        CuWriteDWord(&MKY43.REG.WHPB0[0], 0x00000000);		                                //AXS
        CuWriteDWord(&MKY43.REG.WHPB0[4/*2*/], 0x04010000 | write_access_trigger(0,1));		//COM
        CuWriteDWord(&MKY43.REG.WHPB1[0], 0x10000000);		                                //AXS
        CuWriteDWord(&MKY43.REG.WHPB1[4/*2*/], 0x14010000 | write_access_trigger(1,1));		//COM
    }
    CuWriteWord (&MKY43.REG.WHCR0, 1);
	CuWriteWord (&MKY43.REG.WHCR1, 2);
}


void Mky44Proc(void)
{    
    ReadAndRecord_MC0xA_EchoBackData();

    switch (flg_Mky44Execute)
    {
        // 0 : FK 대기상태
        case    FK_IDLE :       
            STMC_DO.bit.FK1_SON = 0;
            STMC_DO.bit.FK2_SON = 0;
            break;
        
        // 1 : FK 원점확인
        case    FK_HOME :  
            STMC_DO.bit.FK1_SON = 1;
            STMC_DO.bit.FK2_SON = 1;
            
            if ((STMC_DI.bit.FK1_RD || !(ForkSel & 0x1)) && (STMC_DI.bit.FK2_RD || !(ForkSel & 0x2)) && !flgFIN_FkHome)   // 서보앰프 Ready 신호 확인
            {        
                Fork_Home(1);   // FK1 HOME 동작
                Fork_Home(2);   // FK2 HOME 동작
            }
            
            if (flgFIN_FkHome)
            {
                ResetLPC_PPC();
            }
            break;
        
        // 2 : FK 수동
        case    FK_MANUAL :
            switch (ForkSel)
            {
                case 1 : STMC_DO.bit.FK1_SON = 1;   break;
                case 2 : STMC_DO.bit.FK2_SON = 1;   break;
            }
            
            if ((STMC_DI.bit.FK1_RD || !(ForkSel & 0x1)) && (STMC_DI.bit.FK2_RD || !(ForkSel & 0x2)))   // 서보앰프 Ready 신호 확인
            {        
                Fork_Manual(ForkSel, Fork1Dir);   // FK1 HOME 동작 
            }            

            break;
        
        // 3 : FK 자동
        case    FK_AUTO :       
            switch (ForkSel)
            {
                case 1 : STMC_DO.bit.FK1_SON = 1;   break;
                case 2 : STMC_DO.bit.FK2_SON = 1;   break;
                case 3 : STMC_DO.bit.FK1_SON = 1;
                         STMC_DO.bit.FK2_SON = 1;   break;
            }
            
            if ((STMC_DI.bit.FK1_RD || !(ForkSel & 0x1)) && (STMC_DI.bit.FK2_RD || !(ForkSel & 0x2)))   // 서보앰프 Ready 신호 확인
            {
                Fork_Auto(ForkSel, Fork1Dir, Fork2Dir);
            }
            break;
    }
}

