#include "base.h"

volatile struct cunet MKY43 __attribute__ ((section("MKY43_SEC")));

STM     ST0L;
STM     ST0H;
STM     ST1L;
STM     ST1H;
STSDI   ST18;
STSDIO	ST19;
STSDI	ST20;
#ifdef __USE_MDX_FK
STSDIO  ST21;
#endif

STSDI	ST18_MASK;
STSDI	ST20_MASK;

#ifdef __USE_HIMC
struct invdata_ST HIMC[2];
#endif

uint16_t    SA;
uint16_t    OWN;
uint16_t    BPS;
uint16_t    LFS;

uint16_t    ST_INT0_cnt;
uint16_t    cnt_ST_LNG;
uint16_t    flg_ST_LNG;

uint16_t    MailChksum[2];
uint16_t    MailPosChksum[2];
uint32_t MailPosStep[2] = {0, 0};

void InitMKY43(void)
{
	uint32_t   i;
	uint32_t   j;
    
    MKY43_RESET();

	for( i = 0; i < 64; i++ )
	{
        for( j = 0; j < 4; j++ )
        {
            MKY43.GM[i][j] = 0;
        }
    }

    for( i = 0; i < 32; i++ )
    {
        for( j = 0; j < 4; j++ )
        {
            MKY43.MAIL_S[i][j] = 0;
            MKY43.MAIL_R0[i][j] = 0;
            MKY43.MAIL_R1[i][j] = 0;
        }
	}
    
    MKY43.REG.SCR = 0x8000;	// GMM mode
    
    //BCR setting
    SA = 0;			// SA0 
    OWN = 10;	    // SA0 ~ SA9
    BPS = (uint16_t) MENU_10X_List[ITEM_103].Value;     // 기본값 3 (12Mbps)
    LFS = 0;
    
    MKY43.REG.BCR = SA + (BPS << 6) + (OWN << 8) + (LFS << 15);

#ifdef  __USE_MDX
    MKY43.REG.LGR[0] = 0x03FF;              // SA0 ~ SA9
    MKY43.REG.LGR[1] = 0x000C;              // SA18 ~ SA19
#ifdef  __USE_MDX_FK
//   MKY43.REG.LGR[1] |= 0x0020;             // SA21
#endif
   
#elif   __USE_HIMC  
    MKY43.REG.LGR[0] = 0xFFFF;              // SA0 ~ SA15
    MKY43.REG.LGR[1] = 0x000F;              // SA16 ~ SA19
#endif

#ifdef  __USE_STMC
    MKY43.REG.LGR[1] |= 0x0060;             // SA21, SA22
#endif
    if (*pflg_FkType)       // SD TWIN(0b01), DD SINGLE(0b10), DD TWIN(0b11), DD 3POS SINGLE(0b100), DD 3POS TWIN(0b101)
        MKY43.REG.LGR[1] |= 0x0010;         // SA20
	//RHS220819 SA21 보드 가변 설정
	if (MENU_9XX_List[ITEM_910].Value || (MENU_10X_List[ITEM_141].Value && MENU_10X_List[ITEM_140].Value))
		MKY43.REG.LGR[1] |= 0x0020;             // SA21
    
  
    //INTxCR setting
    MKY43.REG.INT0CR = 0x39C0;  //ResizeComplete,RunStop,RunStart,LinkGroupNoGood,BreakDetect,ResizeOverlaped
//  MKY43.REG.INT0CR = 0x33C0;  //ResizeComplete,RunStop,RunStart,BreakDetect,ResizeOverlaped,MemberChange
//  MKY43.REG.INT0CR = 0x31C0;  //ResizeComplete,RunStop,RunStart,BreakDetect,ResizeOverlaped
//  MKY43.REG.INT1CR = 0x000C;  //MailSendFinish,MailReceive
	
	//INT clear
	MKY43.REG.INT0SR = 0xFFFF;

    InitST();
  
    MKY43.REG.SCR = 0x0100;     // CUnet start
  
    wait_ms(100);

#ifdef __USE_STMC  
    flg_InitMKY44 = InitMKY44_MC02A();
#endif
    MKY43.REG.MR0CR = 0x0080;   // MAIL0 RCV Clear
    MKY43.REG.MR1CR = 0x0080;   // MAIL0 RCV Clear    
    MKY43.REG.MR0CR |= 0x0040;   // MAIL0 RDY
    MKY43.REG.MR1CR |= 0x0040;   // MAIL1 RDY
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
#ifdef  __USE_STMC        
        if (!(MKY43.REG.LFR[0] & 0x18)) Mky44Discon = 1;        // 수정필요
#endif
        MKY43.REG.INT0SR = 0x0200;
    }
    
    //RunStart
	if (MKY43.REG.INT0SR & 0x0100)
    {

#ifdef  __USE_STMC
        MKY43.REG.NFSR = 22;            // SA21, SA22
#elif  __USE_MDX_FK 
        MKY43.REG.NFSR = 21;            // SA21
#else
        MKY43.REG.NFSR = 20;                
#endif        
        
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


// void int_irq1(void)
// {
//     //MailSendFinish
//     if (MKY43.REG.INT1SR & 0x0800)
//     {
//         MKY43.REG.INT1SR = 0x0800;
//         MKY43.REG.MESR = MKY43.REG.MESR;
//     }

// 	//MailReceived
//     if (MKY43.REG.INT1SR & 0x0400)
//     {
//         MKY43.REG.INT1SR = 0x0400;
//     }
// }


void InitST(void)
{
	ST0L.all = 0;
    ST0H.all = 0;
    ST1L.all = 0;
    ST1H.all = 0;
#ifdef __USE_HIMC
    HIMC[LIFT].CONTROL1.all = 0;
    HIMC[LIFT].CONTROL2.all = 0;
    HIMC[LIFT].CONTROL3.all = 0;
    HIMC[LIFT].STATE1.all = 0;
    HIMC[LIFT].STATE2.all = 0;
    HIMC[LIFT].STATE3.all = 0;
    HIMC[LIFT].STATE4.all = 0;
    HIMC[TRAV1].CONTROL1.all = 0;
    HIMC[TRAV1].CONTROL2.all = 0;
    HIMC[TRAV1].CONTROL3.all = 0;
    HIMC[TRAV1].STATE1.all = 0;
    HIMC[TRAV1].STATE2.all = 0;
    HIMC[TRAV1].STATE3.all = 0;
    HIMC[TRAV1].STATE4.all = 0;
#endif    
	ST18.all = 0;
	ST19.all = 0;
	ST20.all = 0;
#ifdef  __USE_MDX_FK
    ST21.all = 0;
#endif
    
    cnt_ST_LNG = 0;
	flg_ST_LNG = 0;
    
    MailChksum[LIFT] = 0xFFFF;
    MailChksum[TRAV1] = 0xFFFF;
    MailPosChksum[LIFT] = 0xFFFF;
    MailPosChksum[TRAV1] = 0xFFFF;
}


void UpdateSTSDI(void)
{
    ST18.part.X00_X15 = MKY43.GM[SA_STS1][0] | ST18_MASK.part.X00_X15;
    ST18.part.X16_X31 = MKY43.GM[SA_STS1][1] | ST18_MASK.part.X16_X31;
    ST19.part.X00_X15 = MKY43.GM[SA_STS2][0];
    ST20.part.X00_X15 = MKY43.GM[SA_STS3][0] | ST20_MASK.part.X00_X15;
    ST20.part.X16_X31 = MKY43.GM[SA_STS3][1] | ST20_MASK.part.X16_X31;
#ifdef  __USE_MDX_FK
    ST21.part.X00_X15 = MKY43.GM[SA_STS4][0];
#endif
    
    if (*pLsudType) // B TYPE
    {        
        ST_LSU = !ST_LSU;
        ST_LSD = !ST_LSD;
    }
}


void UpdateSTSDO(void)
{
    MKY43.GM[0][0] = ST0L.data16[0];
    MKY43.GM[0][1] = ST0L.data16[1];
    MKY43.GM[0][2] = ST0H.data16[0];
    MKY43.GM[0][3] = ST0H.data16[1];
    MKY43.GM[1][0] = ST1L.data16[0];
    MKY43.GM[1][1] = ST1L.data16[1];
    MKY43.GM[1][2] = ST1H.data16[0];
    MKY43.GM[1][3] = ST1H.data16[1];  
}

#ifdef __USE_HIMC
void UpdateSTM(void)
{
    // Read
    CuWriteBit16 (&MKY43.REG.RHCR0, SA_LTINV);                              // 승강INV (1/4)
    CuWriteBit16 (&MKY43.REG.RHCR1, (SA_LTINV + 1));                        // 승강INV (2/4)
    HIMC[LIFT].STATE1.data[0] = CuReadBit32 (&MKY43.REG.RHPB0[0]);
    HIMC[LIFT].STATE1.data[1] = CuReadBit32 (&MKY43.REG.RHPB0[2]);
    HIMC[LIFT].STATE2.data[0] = CuReadBit32 (&MKY43.REG.RHPB1[0]);
    HIMC[LIFT].STATE2.data[1] = CuReadBit32 (&MKY43.REG.RHPB1[2]);
    CuWriteBit16 (&MKY43.REG.RHCR0, (SA_LTINV + 2));                        // 승강INV (3/4)
    CuWriteBit16 (&MKY43.REG.RHCR1, (SA_LTINV + 3));                        // 승강INV (4/4)
    HIMC[LIFT].STATE3.data[0] = CuReadBit32 (&MKY43.REG.RHPB0[0]);
    HIMC[LIFT].STATE3.data[1] = CuReadBit32 (&MKY43.REG.RHPB0[2]);
    HIMC[LIFT].STATE4.data[0] = CuReadBit32 (&MKY43.REG.RHPB1[0]);
    HIMC[LIFT].STATE4.data[1] = CuReadBit32 (&MKY43.REG.RHPB1[2]);
    CuWriteBit16 (&MKY43.REG.RHCR0, SA_TRINV1);                             // 주행INV (1/4)
    CuWriteBit16 (&MKY43.REG.RHCR1, (SA_TRINV1 + 1));                       // 주행INV (2/4)
    HIMC[TRAV1].STATE1.data[0] = CuReadBit32 (&MKY43.REG.RHPB0[0]);
    HIMC[TRAV1].STATE1.data[1] = CuReadBit32 (&MKY43.REG.RHPB0[2]);
    HIMC[TRAV1].STATE2.data[0] = CuReadBit32 (&MKY43.REG.RHPB1[0]);
    HIMC[TRAV1].STATE2.data[1] = CuReadBit32 (&MKY43.REG.RHPB1[2]);
    CuWriteBit16 (&MKY43.REG.RHCR0, (SA_TRINV1 + 2));                       // 주행INV (3/4)
    CuWriteBit16 (&MKY43.REG.RHCR1, (SA_TRINV1 + 3));                       // 주행INV (4/4)
    HIMC[TRAV1].STATE3.data[0] = CuReadBit32 (&MKY43.REG.RHPB0[0]);
    HIMC[TRAV1].STATE3.data[1] = CuReadBit32 (&MKY43.REG.RHPB0[2]);
    HIMC[TRAV1].STATE4.data[0] = CuReadBit32 (&MKY43.REG.RHPB1[0]);
    HIMC[TRAV1].STATE4.data[1] = CuReadBit32 (&MKY43.REG.RHPB1[2]);
    
    POS_STATE[LIFT] = HIMC[LIFT].STATE3.part.POS_M1 - *pPosiOffset[LIFT];    // -OFFSET
    POS_STATE[TRAV1] = HIMC[TRAV1].STATE3.part.POS_M1 - *pPosiOffset[TRAV1];    // -OFFSET

    
    // 테스트 임시
#ifdef  __BD_TEST_
    HIMC[LIFT].STATE3.bit.INV_RD = 1;
    HIMC[TRAV1].STATE3.bit.INV_RD = 1;
#endif

    ChkSwLmt();

    //Write
    HIMC[LIFT].CONTROL1.part.POS_M1 = POS_CONTROL[LIFT];
    HIMC[LIFT].CONTROL1.part.SPD_M1 = SpdData[LIFT].SPEED;
    HIMC[LIFT].CONTROL2.part.ACC_M1 = SpdData[LIFT].ACC;
    HIMC[LIFT].CONTROL2.part.DEC_M1 = SpdData[LIFT].DEC;
    HIMC[LIFT].CONTROL2.part.JT_ACC_M1 = SpdData[LIFT].JTACC;
    HIMC[LIFT].CONTROL2.part.JT_DEC_M1 = SpdData[LIFT].JTDEC;
    
    HIMC[TRAV1].CONTROL1.part.POS_M1 = POS_CONTROL[TRAV1];
    HIMC[TRAV1].CONTROL1.part.SPD_M1 = SpdData[TRAV1].SPEED;
    HIMC[TRAV1].CONTROL2.part.ACC_M1 = SpdData[TRAV1].ACC;
    HIMC[TRAV1].CONTROL2.part.DEC_M1 = SpdData[TRAV1].DEC;
    HIMC[TRAV1].CONTROL2.part.JT_ACC_M1 = SpdData[TRAV1].JTACC;
    HIMC[TRAV1].CONTROL2.part.JT_DEC_M1 = SpdData[TRAV1].JTDEC;
    
    CuWriteBit32 (&MKY43.REG.WHPB0[0], HIMC[LIFT].CONTROL1.data[0]);
    CuWriteBit32 (&MKY43.REG.WHPB0[2], HIMC[LIFT].CONTROL1.data[1]);
    CuWriteBit32 (&MKY43.REG.WHPB1[0], HIMC[LIFT].CONTROL2.data[0]);
    CuWriteBit32 (&MKY43.REG.WHPB1[2], HIMC[LIFT].CONTROL2.data[1]);
    CuWriteBit16 (&MKY43.REG.WHCR0, SA_LTINV_WA);
    CuWriteBit16 (&MKY43.REG.WHCR1, SA_LTINV_WA + 1);
    CuWriteBit32 (&MKY43.REG.WHPB0[0], HIMC[LIFT].CONTROL3.data[0]);
    CuWriteBit32 (&MKY43.REG.WHPB0[2], HIMC[LIFT].CONTROL3.data[1]);
    CuWriteBit32 (&MKY43.REG.WHPB1[0], HIMC[TRAV1].CONTROL1.data[0]);
    CuWriteBit32 (&MKY43.REG.WHPB1[2], HIMC[TRAV1].CONTROL1.data[1]);
    CuWriteBit16 (&MKY43.REG.WHCR0, SA_LTINV_WA + 2);
    CuWriteBit16 (&MKY43.REG.WHCR1, SA_TRINV1_WA);
    CuWriteBit32 (&MKY43.REG.WHPB0[0], HIMC[TRAV1].CONTROL2.data[0]);
    CuWriteBit32 (&MKY43.REG.WHPB0[2], HIMC[TRAV1].CONTROL2.data[1]);
    CuWriteBit32 (&MKY43.REG.WHPB1[0], HIMC[TRAV1].CONTROL3.data[0]);
    CuWriteBit32 (&MKY43.REG.WHPB1[2], HIMC[TRAV1].CONTROL3.data[1]);
    CuWriteBit16 (&MKY43.REG.WHCR0, SA_TRINV1_WA + 1);
    CuWriteBit16 (&MKY43.REG.WHCR1, SA_TRINV1_WA + 2);
}


void TxMailInvData (uint16_t INV)
{
	uint16_t    error = 0;
    uint32_t    cnt_timeover = 0;
    int32_t SwLmt_HP;
    int32_t SwLmt_OP;
    
    MKY43.REG.MESR = 0;     // 에러초기화
       
    if ((MKY43.REG.MSCR & 0x4000) == 0)     // SEND bit
    {
        if (INV == LIFT)    CuWriteBit32 (&MKY43.MAIL_S[0][0], 0x01100);      // LIFT INV MAIL ID
        else                CuWriteBit32 (&MKY43.MAIL_S[0][0], 0x02100);      // TRAV INV MAIL ID
        CuWriteBit32 (&MKY43.MAIL_S[0][2], 0);
        CuWriteBit32 (&MKY43.MAIL_S[1][0], 0);
        CuWriteBit32 (&MKY43.MAIL_S[1][2], 0);
        CuWriteBit32 (&MKY43.MAIL_S[2][0], 0);
        CuWriteBit32 (&MKY43.MAIL_S[2][2], 0);
        CuWriteBit32 (&MKY43.MAIL_S[3][0], 0);
        CuWriteBit32 (&MKY43.MAIL_S[3][2], 0);
        
        // INV DATA
        CuWriteBit32 (&MKY43.MAIL_S[4][0], SpdSet[INV][SS_EMG].DEC);
        CuWriteBit32 (&MKY43.MAIL_S[4][2], SpdSet[INV][SS_EMG].JTDEC);
        if (*pSwLmt_HP[INV] == 0)   SwLmt_HP = 0;
        else                        SwLmt_HP = *pSwLmt_HP[INV] + *pPosiOffset[INV];
        if (*pSwLmt_OP[INV] == 0)   SwLmt_OP = 0;
        else                        SwLmt_OP = *pSwLmt_OP[INV] + *pPosiOffset[INV];
        CuWriteBit32 (&MKY43.MAIL_S[5][0], SwLmt_HP);
        CuWriteBit32 (&MKY43.MAIL_S[5][2], SwLmt_OP);
        CuWriteBit32 (&MKY43.MAIL_S[6][0], *pPosiTolerance[INV]);
        CuWriteBit32 (&MKY43.MAIL_S[6][2], *pCreepSpd[INV]);
        CuWriteBit32 (&MKY43.MAIL_S[7][0], *pCreepDec[INV]);
        CuWriteBit32 (&MKY43.MAIL_S[7][2], *pCreepMm[INV]);
        CuWriteBit32 (&MKY43.MAIL_S[8][0], *pAddLoadMm[INV]);
        
        if ((INV == LIFT) && (*pCtrlType[LIFT] == 0))  // 도그 타입
        {
            CuWriteBit32 (&MKY43.MAIL_S[8][2], *pLift_UpPosMm);
            CuWriteBit32 (&MKY43.MAIL_S[9][0], labs(*pLift_DnPosMm));        
        }
        else
        {
            CuWriteBit32 (&MKY43.MAIL_S[8][2], 0);
            CuWriteBit32 (&MKY43.MAIL_S[9][0], 0);        
        }      
        CuWriteBit32 (&MKY43.MAIL_S[9][2], 0);        
        CuWriteBit32 (&MKY43.MAIL_S[10][0], 0);        
        CuWriteBit32 (&MKY43.MAIL_S[10][2], 0);  
        CuWriteBit32 (&MKY43.MAIL_S[11][0], 0);        
        CuWriteBit32 (&MKY43.MAIL_S[11][2], 0);  
        
        // FORK DATA
        CuWriteBit32 (&MKY43.MAIL_S[12][0], *pFKUS_AH);
        CuWriteBit32 (&MKY43.MAIL_S[12][2], *pFKLS_AH);
        CuWriteBit32 (&MKY43.MAIL_S[13][0], *pFKACC_AH);
        CuWriteBit32 (&MKY43.MAIL_S[13][2], *pFKDEC_AH);
        CuWriteBit32 (&MKY43.MAIL_S[14][0], *pFKJT_AH);
        CuWriteBit32 (&MKY43.MAIL_S[14][2], 0);
        CuWriteBit32 (&MKY43.MAIL_S[15][0], *pFKUS_AM);
        CuWriteBit32 (&MKY43.MAIL_S[15][2], *pFKLS_AM);
        CuWriteBit32 (&MKY43.MAIL_S[16][0], *pFKACC_AM);
        CuWriteBit32 (&MKY43.MAIL_S[16][2], *pFKDEC_AM);
        CuWriteBit32 (&MKY43.MAIL_S[17][0], *pFKJT_AM);
        CuWriteBit32 (&MKY43.MAIL_S[17][2], 0);
        CuWriteBit32 (&MKY43.MAIL_S[18][0], *pFKUS_MA);
        CuWriteBit32 (&MKY43.MAIL_S[18][2], *pFKLS_MA);
        CuWriteBit32 (&MKY43.MAIL_S[19][0], *pFKACC_MA);
        CuWriteBit32 (&MKY43.MAIL_S[19][2], *pFKDEC_MA);
        CuWriteBit32 (&MKY43.MAIL_S[20][0], *pFKJT_MA);
        CuWriteBit32 (&MKY43.MAIL_S[20][2], 0);
        CuWriteBit32 (&MKY43.MAIL_S[21][0], *pFKUS_FCD);
        CuWriteBit32 (&MKY43.MAIL_S[21][2], *pFKLS_FCD);
        CuWriteBit32 (&MKY43.MAIL_S[22][0], *pFKACC_FCD);
        CuWriteBit32 (&MKY43.MAIL_S[22][2], *pFKDEC_FCD);
        CuWriteBit32 (&MKY43.MAIL_S[23][0], *pFKJT_FCD);
        CuWriteBit32 (&MKY43.MAIL_S[23][2], 0);
        CuWriteBit32 (&MKY43.MAIL_S[24][0], *pFKUS_HOME);
        CuWriteBit32 (&MKY43.MAIL_S[24][2], *pFKLS_HOME);
        CuWriteBit32 (&MKY43.MAIL_S[25][0], *pFKACC_HOME);
        CuWriteBit32 (&MKY43.MAIL_S[25][2], *pFKDEC_HOME);
        CuWriteBit32 (&MKY43.MAIL_S[26][0], *pFKJT_HOME);
        CuWriteBit32 (&MKY43.MAIL_S[26][2], 0);
        CuWriteBit32 (&MKY43.MAIL_S[27][0], *pFK_STROKE_AT_H);
        CuWriteBit32 (&MKY43.MAIL_S[27][2], *pFK_STROKE_AT_M);
        CuWriteBit32 (&MKY43.MAIL_S[28][0], 0);
        CuWriteBit32 (&MKY43.MAIL_S[28][2], 0);
        CuWriteBit32 (&MKY43.MAIL_S[29][0], 0);
        CuWriteBit32 (&MKY43.MAIL_S[29][2], 0);
        CuWriteBit32 (&MKY43.MAIL_S[30][0], 0);
        CuWriteBit32 (&MKY43.MAIL_S[30][2], 0);
        CuWriteBit32 (&MKY43.MAIL_S[31][0], 0);
        CuWriteBit32 (&MKY43.MAIL_S[31][2], 0);
        
        MailChksum[INV] = 0;
        for (uint32_t i = 4 ; i < 31 ; i++)
        {
            MailChksum[INV] += CuReadBit32 (&MKY43.MAIL_S[i][0]);
            MailChksum[INV] += CuReadBit32 (&MKY43.MAIL_S[i][2]);
        }
        
        CuWriteBit32 (&MKY43.MAIL_S[31][0], MailChksum[INV] & 0xFFFF);
        
        if ((MKY43.REG.MSCR & 0x8000) == 1)     // ERR bit
        {
            error = 0x0200;
        }
        
        if (INV == TRAV1)   MKY43.REG.MSCR = (32 | (SA_TRINV1 << 8));    // destination SA = Trav INV
        else                MKY43.REG.MSCR = (32 | (SA_LTINV << 8));     // destination SA = Lift INV
        
        MKY43.REG.MSCR |=  0x4000;                  // SEND
        
        while ((MKY43.REG.MSCR & 0x4000) == 0x4000)     // SEND bit 0 -> 1
        {
            cnt_timeover++;
            if (cnt_timeover > 0xFFFFF)
            {                
                error = 0x0400;
                break;
            }
        }
        
        if (MKY43.REG.MESR & 0x00FF)
        {
            error = (MKY43.REG.MESR & 0x00FF);
        }
        
    }
    else
    {
        error = 0x0100;
    }
    
    if (error) FaultRaise (95, 7);     // FLT95-7
}


void TxMailPosiData (uint16_t INV)
{
	uint16_t    error = 0;
    uint32_t    cnt_timeover = 0;
    int32_t     i, j, k;

    for (i = 0; i < 2; i++)
    {
        MKY43.REG.MESR = 0;     // 에러초기화
        
        if ((MKY43.REG.MSCR & 0x4000) == 0)     // SEND bit
        {
            // MAIL DATA
            if (INV == LIFT)    CuWriteBit32 (&MKY43.MAIL_S[0][0], 0x01000 + i);      // LIFT INV MAIL ID
            else                CuWriteBit32 (&MKY43.MAIL_S[0][0], 0x02000 + i);      // TRAV INV MAIL ID
            CuWriteBit32 (&MKY43.MAIL_S[0][2], 0);
            CuWriteBit32 (&MKY43.MAIL_S[1][0], 0);
            CuWriteBit32 (&MKY43.MAIL_S[1][2], 0);
            CuWriteBit32 (&MKY43.MAIL_S[2][0], 0);
            CuWriteBit32 (&MKY43.MAIL_S[2][2], 0);
            CuWriteBit32 (&MKY43.MAIL_S[3][0], 0);
            CuWriteBit32 (&MKY43.MAIL_S[3][2], 0);
            
            // POSI DATA
            if (i)  j = 50;
            else    j = 0;
            
            CuWriteBit32 (&MKY43.MAIL_S[4][0], *pPosiNumMax[INV]);
            CuWriteBit32 (&MKY43.MAIL_S[4][2], POSI_MM[INV][1+j]);
            CuWriteBit32 (&MKY43.MAIL_S[5][0], POSI_MM[INV][2+j]);
            CuWriteBit32 (&MKY43.MAIL_S[5][2], POSI_MM[INV][3+j]);
            CuWriteBit32 (&MKY43.MAIL_S[6][0], POSI_MM[INV][4+j]);
            CuWriteBit32 (&MKY43.MAIL_S[6][2], POSI_MM[INV][5+j]);
            CuWriteBit32 (&MKY43.MAIL_S[7][0], POSI_MM[INV][6+j]);
            CuWriteBit32 (&MKY43.MAIL_S[7][2], POSI_MM[INV][7+j]);
            CuWriteBit32 (&MKY43.MAIL_S[8][0], POSI_MM[INV][8+j]);
            CuWriteBit32 (&MKY43.MAIL_S[8][2], POSI_MM[INV][9+j]);
            CuWriteBit32 (&MKY43.MAIL_S[9][0], POSI_MM[INV][10+j]);        
            CuWriteBit32 (&MKY43.MAIL_S[9][2], POSI_MM[INV][11+j]);        
            CuWriteBit32 (&MKY43.MAIL_S[10][0], POSI_MM[INV][12+j]);        
            CuWriteBit32 (&MKY43.MAIL_S[10][2], POSI_MM[INV][13+j]);  
            CuWriteBit32 (&MKY43.MAIL_S[11][0], POSI_MM[INV][14+j]);        
            CuWriteBit32 (&MKY43.MAIL_S[11][2], POSI_MM[INV][15+j]);  
            CuWriteBit32 (&MKY43.MAIL_S[12][0], POSI_MM[INV][16+j]);
            CuWriteBit32 (&MKY43.MAIL_S[12][2], POSI_MM[INV][17+j]);
            CuWriteBit32 (&MKY43.MAIL_S[13][0], POSI_MM[INV][18+j]);
            CuWriteBit32 (&MKY43.MAIL_S[13][2], POSI_MM[INV][19+j]);
            CuWriteBit32 (&MKY43.MAIL_S[14][0], POSI_MM[INV][20+j]);
            CuWriteBit32 (&MKY43.MAIL_S[14][2], POSI_MM[INV][21+j]);
            CuWriteBit32 (&MKY43.MAIL_S[15][0], POSI_MM[INV][22+j]);
            CuWriteBit32 (&MKY43.MAIL_S[15][2], POSI_MM[INV][23+j]);
            CuWriteBit32 (&MKY43.MAIL_S[16][0], POSI_MM[INV][24+j]);
            CuWriteBit32 (&MKY43.MAIL_S[16][2], POSI_MM[INV][25+j]);
            CuWriteBit32 (&MKY43.MAIL_S[17][0], POSI_MM[INV][26+j]);
            CuWriteBit32 (&MKY43.MAIL_S[17][2], POSI_MM[INV][27+j]);
            CuWriteBit32 (&MKY43.MAIL_S[18][0], POSI_MM[INV][28+j]);
            CuWriteBit32 (&MKY43.MAIL_S[18][2], POSI_MM[INV][29+j]);
            CuWriteBit32 (&MKY43.MAIL_S[19][0], POSI_MM[INV][30+j]);
            CuWriteBit32 (&MKY43.MAIL_S[19][2], POSI_MM[INV][31+j]);
            CuWriteBit32 (&MKY43.MAIL_S[20][0], POSI_MM[INV][32+j]);
            CuWriteBit32 (&MKY43.MAIL_S[20][2], POSI_MM[INV][33+j]);
            CuWriteBit32 (&MKY43.MAIL_S[21][0], POSI_MM[INV][34+j]);
            CuWriteBit32 (&MKY43.MAIL_S[21][2], POSI_MM[INV][35+j]);
            CuWriteBit32 (&MKY43.MAIL_S[22][0], POSI_MM[INV][36+j]);
            CuWriteBit32 (&MKY43.MAIL_S[22][2], POSI_MM[INV][37+j]);
            CuWriteBit32 (&MKY43.MAIL_S[23][0], POSI_MM[INV][38+j]);
            CuWriteBit32 (&MKY43.MAIL_S[23][2], POSI_MM[INV][39+j]);
            CuWriteBit32 (&MKY43.MAIL_S[24][0], POSI_MM[INV][40+j]);
            CuWriteBit32 (&MKY43.MAIL_S[24][2], POSI_MM[INV][41+j]);
            CuWriteBit32 (&MKY43.MAIL_S[25][0], POSI_MM[INV][42+j]);
            CuWriteBit32 (&MKY43.MAIL_S[25][2], POSI_MM[INV][43+j]);
            CuWriteBit32 (&MKY43.MAIL_S[26][0], POSI_MM[INV][44+j]);
            CuWriteBit32 (&MKY43.MAIL_S[26][2], POSI_MM[INV][45+j]);
            CuWriteBit32 (&MKY43.MAIL_S[27][0], POSI_MM[INV][46+j]);
            CuWriteBit32 (&MKY43.MAIL_S[27][2], POSI_MM[INV][47+j]);
            CuWriteBit32 (&MKY43.MAIL_S[28][0], POSI_MM[INV][48+j]);
            CuWriteBit32 (&MKY43.MAIL_S[28][2], POSI_MM[INV][49+j]);
            if (i)  CuWriteBit32 (&MKY43.MAIL_S[29][0], 0);
            else    CuWriteBit32 (&MKY43.MAIL_S[29][0], POSI_MM[INV][50]);
            CuWriteBit32 (&MKY43.MAIL_S[29][2], 0);
            CuWriteBit32 (&MKY43.MAIL_S[30][0], 0);
            CuWriteBit32 (&MKY43.MAIL_S[30][2], 0);
            CuWriteBit32 (&MKY43.MAIL_S[31][0], 0);
            CuWriteBit32 (&MKY43.MAIL_S[31][2], 0);
            
            MailPosChksum[INV] = 0;
            for (k = 4 ; k < 31 ; k++)
            {
                MailPosChksum[INV] += CuReadBit32 (&MKY43.MAIL_S[k][0]);
                MailPosChksum[INV] += CuReadBit32 (&MKY43.MAIL_S[k][2]);
            }
            
            CuWriteBit32 (&MKY43.MAIL_S[31][0], MailPosChksum[INV] & 0xFFFF);
            
           
            if (INV == TRAV1)   MKY43.REG.MSCR = (32 | (SA_TRINV1 << 8));    // destination SA = Trav INV
            else                MKY43.REG.MSCR = (32 | (SA_LTINV << 8));     // destination SA = Lift INV
            
            MKY43.REG.MSCR |=  0x4000;                  // SEND
            
            
            while ((MKY43.REG.MSCR & 0x4000) == 0x4000)     // SEND bit 0 -> 1
            {
                cnt_timeover++;
                if (cnt_timeover > 0xFFFFF)
                {                
                    error = 0x0400;
                    break;
                }
            }
            
            if ((MKY43.REG.MSCR & 0x8000) == 0x8000)     // ERR bit
            {
                error = (MKY43.REG.MESR & 0x00FF);
            } 
        }
        else
        {
            error = 0x0100;
        }
    
        if (error) FaultRaise (95, 8);   // FLT95-8
    }
}


void TxMailPosiRqst (uint16_t INV)
{
	uint16_t    error = 0;
    uint32_t    cnt_timeover = 0;
    
    MKY43.REG.MESR = 0;     // 에러초기화

    if ((MKY43.REG.MSCR & 0x4000) == 0)     // SEND bit
    {
        // MAIL DATA
        if (INV == LIFT)    CuWriteBit32 (&MKY43.MAIL_S[0][0], 0x01010);      // LIFT INV MAIL ID
        else                CuWriteBit32 (&MKY43.MAIL_S[0][0], 0x02010);      // TRAV INV MAIL ID
               
        if ((MKY43.REG.MSCR & 0x8000) == 1)     // ERR bit
        {
            error = 0x0200;
        }
        
        if (INV == TRAV1)   MKY43.REG.MSCR = (1 | (SA_TRINV1 << 8));    // destination SA = Trav INV
        else                MKY43.REG.MSCR = (1 | (SA_LTINV << 8));     // destination SA = Lift INV
        
        MKY43.REG.MSCR |=  0x4000;                  // SEND
        
        while ((MKY43.REG.MSCR & 0x4000) == 0x4000)     // SEND bit 0 -> 1
        {
            cnt_timeover++;
            if (cnt_timeover > 0xFFFFF)
            {                
                error = 0x0400;
                break;
            }
        }
        
        if (MKY43.REG.MESR & 0x00FF)
        {
            error = (MKY43.REG.MESR & 0x00FF);
        }
    }
    else
    {
        error = 0x0100;
    }

    if (error) FaultRaise (95, 9);   // FLT95-9
}


void TxMailSnData (uint16_t INV)
{
	uint16_t    error = 0;
    uint32_t    cnt_timeover = 0;
    
    MKY43.REG.MESR = 0;     // 에러초기화

    if ((MKY43.REG.MSCR & 0x4000) == 0)     // SEND bit
    {
        // MAIL DATA
        if (INV == LIFT)
        {
            CuWriteBit32 (&MKY43.MAIL_S[0][0], 0x03000);      // LIFT INV MAIL ID
            CuWriteBit32 (&MKY43.MAIL_S[4][0], _LT_POSI_BACKUP_);
        }
        
        else
        {
            CuWriteBit32 (&MKY43.MAIL_S[0][0], 0x04000);      // TRAV INV MAIL ID
            CuWriteBit32 (&MKY43.MAIL_S[4][0], _TR_POSI_BACKUP_);
        }
        
        CuWriteBit32 (&MKY43.MAIL_S[0][2], 0);
        CuWriteBit32 (&MKY43.MAIL_S[1][0], 0);
        CuWriteBit32 (&MKY43.MAIL_S[1][2], 0);
        CuWriteBit32 (&MKY43.MAIL_S[2][0], 0);
        CuWriteBit32 (&MKY43.MAIL_S[2][2], 0);
        CuWriteBit32 (&MKY43.MAIL_S[3][0], 0);
        CuWriteBit32 (&MKY43.MAIL_S[3][2], 0);
        CuWriteBit32 (&MKY43.MAIL_S[4][2], 0);

               
        if ((MKY43.REG.MSCR & 0x8000) == 1)     // ERR bit
        {
            error = 0x0200;
        }
        
        if (INV == TRAV1)   MKY43.REG.MSCR = (5 | (SA_TRINV1 << 8));    // destination SA = Trav INV
        else                MKY43.REG.MSCR = (5 | (SA_LTINV << 8));     // destination SA = Lift INV
        
        MKY43.REG.MSCR |=  0x4000;                  // SEND
        
        while ((MKY43.REG.MSCR & 0x4000) == 0x4000)     // SEND bit 0 -> 1
        {
            cnt_timeover++;
            if (cnt_timeover > 0xFFFFF)
            {                
                error = 0x0400;
                break;
            }
        }
        
        if (MKY43.REG.MESR & 0x00FF)
        {
            error = (MKY43.REG.MESR & 0x00FF);
        }
    }
    else
    {
        error = 0x0100;
    }

    if (error) FaultRaise (95, 15);   // FLT95-15
}

uint32_t RxMailPosiData (uint16_t INV)
{
   // Mail 수신 rdy, position data 요청 mail 발신
   // position data 대기
   // position data 수신
   // chksum 확인
   // Fram 저장
   // 완료
    
    //static uint32_t MailPosStep[2] = {0, 0};
    static uint32_t cnt_timeover[2] = {0, 0};
    uint16_t    Chksum = 0;
    uint32_t    Fin = 0;
    
    
    switch (MailPosStep[INV])
    {    
        case 0 :    // Mail 수신 RDY, POSI DATA 요청 Mail 발신
            MKY43.REG.MR0CR = 0x0080;   // MAIL0 RCV Clear
            MKY43.REG.MR1CR = 0x0080;   // MAIL1 RCV Clear
            MKY43.REG.MR0CR |= 0x0040;   // MAIL0 RDY
            MKY43.REG.MR1CR |= 0x0040;   // MAIL1 RDY
            TxMailPosiRqst(INV);
            cnt_timeover[INV] = 0;
            MailPosStep[INV] = 1;
            break;
        
        case 1 :    // position data 대기, position data 수신
            if (((MKY43.REG.MR0CR & 0x0080) == 0x0080) && ((MKY43.REG.MR1CR & 0x0080) == 0x0080))
            {
                cnt_timeover[INV] = 0;
                MailPosStep[INV] = 2;   
            }
            if (cnt_timeover[INV]++ > 500)
            {
                MailPosStep[INV] = 0;
                FaultRaise (95, 10);   // FLT95-10
            }
            break;
        
        case 2 :    // Mail ID 및 Chksum 확인
            if (INV == LIFT)
            {
                if ((MKY43.MAIL_R0[0][0] != 0x01000) || (MKY43.MAIL_R1[0][0] != 0x01001))   FaultRaise (95, 13);   // FLT95-13
            }
            else
            {
                if ((MKY43.MAIL_R0[0][0] != 0x02000) || (MKY43.MAIL_R1[0][0] != 0x02001))   FaultRaise (95, 14);   // FLT95-14
            }
            Chksum = 0;
            for (uint32_t i = 4 ; i < 31 ; i++)
            {
                Chksum += CuReadBit32(&MKY43.MAIL_R0[i][0]);
                Chksum += CuReadBit32(&MKY43.MAIL_R0[i][2]);
            }
            if (Chksum != CuReadBit32(&MKY43.MAIL_R0[31][0]))
            {
                MailPosStep[INV] = 0;
                FaultRaise (95, 11);   // FLT95-11
                break;
            }
            
            Chksum = 0;
            for (uint32_t i = 4 ; i < 31 ; i++)
            {
                Chksum += CuReadBit32(&MKY43.MAIL_R1[i][0]);
                Chksum += CuReadBit32(&MKY43.MAIL_R1[i][2]);
            }
            if (Chksum != CuReadBit32(&MKY43.MAIL_R1[31][0]))
            {
                MailPosStep[INV] = 0;
                FaultRaise (95, 12);   // FLT95-12
                break;
            }
            MailPosStep[INV] = 3;
            break;
            
        case 3 :    // Chksum확인, FRAM 저장
            if (INV == LIFT)
            {
                MENU_4XX_List[0].Value  = CuReadBit32(&MKY43.MAIL_R0[4][0]);      
                MENU_4XX_List[1].Value  = CuReadBit32(&MKY43.MAIL_R0[4][2]);
                MENU_4XX_List[2].Value  = CuReadBit32(&MKY43.MAIL_R0[5][0]);
                MENU_4XX_List[3].Value  = CuReadBit32(&MKY43.MAIL_R0[5][2]);
                MENU_4XX_List[4].Value  = CuReadBit32(&MKY43.MAIL_R0[6][0]);
                MENU_4XX_List[5].Value  = CuReadBit32(&MKY43.MAIL_R0[6][2]);
                MENU_4XX_List[6].Value  = CuReadBit32(&MKY43.MAIL_R0[7][0]);
                MENU_4XX_List[7].Value  = CuReadBit32(&MKY43.MAIL_R0[7][2]);
                MENU_4XX_List[8].Value  = CuReadBit32(&MKY43.MAIL_R0[8][0]);
                MENU_4XX_List[9].Value  = CuReadBit32(&MKY43.MAIL_R0[8][2]);
                MENU_4XX_List[10].Value = CuReadBit32(&MKY43.MAIL_R0[9][0]);
                MENU_4XX_List[11].Value = CuReadBit32(&MKY43.MAIL_R0[9][2]);
                MENU_4XX_List[12].Value = CuReadBit32(&MKY43.MAIL_R0[10][0]);
                MENU_4XX_List[13].Value = CuReadBit32(&MKY43.MAIL_R0[10][2]);
                MENU_4XX_List[14].Value = CuReadBit32(&MKY43.MAIL_R0[11][0]);
                MENU_4XX_List[15].Value = CuReadBit32(&MKY43.MAIL_R0[11][2]);
                MENU_4XX_List[16].Value = CuReadBit32(&MKY43.MAIL_R0[12][0]);
                MENU_4XX_List[17].Value = CuReadBit32(&MKY43.MAIL_R0[12][2]);
                MENU_4XX_List[18].Value = CuReadBit32(&MKY43.MAIL_R0[13][0]);
                MENU_4XX_List[19].Value = CuReadBit32(&MKY43.MAIL_R0[13][2]);
                MENU_4XX_List[20].Value = CuReadBit32(&MKY43.MAIL_R0[14][0]);
                MENU_4XX_List[21].Value = CuReadBit32(&MKY43.MAIL_R0[14][2]);
                MENU_4XX_List[22].Value = CuReadBit32(&MKY43.MAIL_R0[15][0]);
                MENU_4XX_List[23].Value = CuReadBit32(&MKY43.MAIL_R0[15][2]);
                MENU_4XX_List[24].Value = CuReadBit32(&MKY43.MAIL_R0[16][0]);
                MENU_4XX_List[25].Value = CuReadBit32(&MKY43.MAIL_R0[16][2]);
                MENU_4XX_List[26].Value = CuReadBit32(&MKY43.MAIL_R0[17][0]);
                MENU_4XX_List[27].Value = CuReadBit32(&MKY43.MAIL_R0[17][2]);
                MENU_4XX_List[28].Value = CuReadBit32(&MKY43.MAIL_R0[18][0]);
                MENU_4XX_List[29].Value = CuReadBit32(&MKY43.MAIL_R0[18][2]);
                MENU_4XX_List[30].Value = CuReadBit32(&MKY43.MAIL_R0[19][0]);
                MENU_4XX_List[31].Value = CuReadBit32(&MKY43.MAIL_R0[19][2]);
                MENU_4XX_List[32].Value = CuReadBit32(&MKY43.MAIL_R0[20][0]);
                MENU_4XX_List[33].Value = CuReadBit32(&MKY43.MAIL_R0[20][2]);
                MENU_4XX_List[34].Value = CuReadBit32(&MKY43.MAIL_R0[21][0]);
                MENU_4XX_List[35].Value = CuReadBit32(&MKY43.MAIL_R0[21][2]);
                MENU_4XX_List[36].Value = CuReadBit32(&MKY43.MAIL_R0[22][0]);
                MENU_4XX_List[37].Value = CuReadBit32(&MKY43.MAIL_R0[22][2]);
                MENU_4XX_List[38].Value = CuReadBit32(&MKY43.MAIL_R0[23][0]);
                MENU_4XX_List[39].Value = CuReadBit32(&MKY43.MAIL_R0[23][2]);
                MENU_4XX_List[40].Value = CuReadBit32(&MKY43.MAIL_R0[24][0]);
                MENU_4XX_List[41].Value = CuReadBit32(&MKY43.MAIL_R0[24][2]);
                MENU_4XX_List[42].Value = CuReadBit32(&MKY43.MAIL_R0[25][0]);
                MENU_4XX_List[43].Value = CuReadBit32(&MKY43.MAIL_R0[25][2]);
                MENU_4XX_List[44].Value = CuReadBit32(&MKY43.MAIL_R0[26][0]);
                MENU_4XX_List[45].Value = CuReadBit32(&MKY43.MAIL_R0[26][2]);
                MENU_4XX_List[46].Value = CuReadBit32(&MKY43.MAIL_R0[27][0]);
                MENU_4XX_List[47].Value = CuReadBit32(&MKY43.MAIL_R0[27][2]);
                MENU_4XX_List[48].Value = CuReadBit32(&MKY43.MAIL_R0[28][0]);
                MENU_4XX_List[49].Value = CuReadBit32(&MKY43.MAIL_R0[28][2]);            
                MENU_4XX_List[50].Value = CuReadBit32(&MKY43.MAIL_R0[29][0]);
                
                MENU_4XX_List[51].Value = CuReadBit32(&MKY43.MAIL_R1[4][2]);
                MENU_4XX_List[52].Value = CuReadBit32(&MKY43.MAIL_R1[5][0]);
                MENU_4XX_List[53].Value = CuReadBit32(&MKY43.MAIL_R1[5][2]);
                MENU_4XX_List[54].Value = CuReadBit32(&MKY43.MAIL_R1[6][0]);
                MENU_4XX_List[55].Value = CuReadBit32(&MKY43.MAIL_R1[6][2]);
                MENU_4XX_List[56].Value = CuReadBit32(&MKY43.MAIL_R1[7][0]);
                MENU_4XX_List[57].Value = CuReadBit32(&MKY43.MAIL_R1[7][2]);
                MENU_4XX_List[58].Value = CuReadBit32(&MKY43.MAIL_R1[8][0]);
                MENU_4XX_List[59].Value = CuReadBit32(&MKY43.MAIL_R1[8][2]);
                MENU_4XX_List[60].Value = CuReadBit32(&MKY43.MAIL_R1[9][0]);
                MENU_4XX_List[61].Value = CuReadBit32(&MKY43.MAIL_R1[9][2]);
                MENU_4XX_List[62].Value = CuReadBit32(&MKY43.MAIL_R1[10][0]);
                MENU_4XX_List[63].Value = CuReadBit32(&MKY43.MAIL_R1[10][2]);
                MENU_4XX_List[64].Value = CuReadBit32(&MKY43.MAIL_R1[11][0]);
                MENU_4XX_List[65].Value = CuReadBit32(&MKY43.MAIL_R1[11][2]);
                MENU_4XX_List[66].Value = CuReadBit32(&MKY43.MAIL_R1[12][0]);
                MENU_4XX_List[67].Value = CuReadBit32(&MKY43.MAIL_R1[12][2]);
                MENU_4XX_List[68].Value = CuReadBit32(&MKY43.MAIL_R1[13][0]);
                MENU_4XX_List[69].Value = CuReadBit32(&MKY43.MAIL_R1[13][2]);
                MENU_4XX_List[70].Value = CuReadBit32(&MKY43.MAIL_R1[14][0]);
                MENU_4XX_List[71].Value = CuReadBit32(&MKY43.MAIL_R1[14][2]);
                MENU_4XX_List[72].Value = CuReadBit32(&MKY43.MAIL_R1[15][0]);
                MENU_4XX_List[73].Value = CuReadBit32(&MKY43.MAIL_R1[15][2]);
                MENU_4XX_List[74].Value = CuReadBit32(&MKY43.MAIL_R1[16][0]);
                MENU_4XX_List[75].Value = CuReadBit32(&MKY43.MAIL_R1[16][2]);
                MENU_4XX_List[76].Value = CuReadBit32(&MKY43.MAIL_R1[17][0]);
                MENU_4XX_List[77].Value = CuReadBit32(&MKY43.MAIL_R1[17][2]);
                MENU_4XX_List[78].Value = CuReadBit32(&MKY43.MAIL_R1[18][0]);
                MENU_4XX_List[79].Value = CuReadBit32(&MKY43.MAIL_R1[18][2]);
                MENU_4XX_List[80].Value = CuReadBit32(&MKY43.MAIL_R1[19][0]);
                MENU_4XX_List[81].Value = CuReadBit32(&MKY43.MAIL_R1[19][2]);
                MENU_4XX_List[82].Value = CuReadBit32(&MKY43.MAIL_R1[20][0]);
                MENU_4XX_List[83].Value = CuReadBit32(&MKY43.MAIL_R1[20][2]);
                MENU_4XX_List[84].Value = CuReadBit32(&MKY43.MAIL_R1[21][0]);
                MENU_4XX_List[85].Value = CuReadBit32(&MKY43.MAIL_R1[21][2]);
                MENU_4XX_List[86].Value = CuReadBit32(&MKY43.MAIL_R1[22][0]);
                MENU_4XX_List[87].Value = CuReadBit32(&MKY43.MAIL_R1[22][2]);
                MENU_4XX_List[88].Value = CuReadBit32(&MKY43.MAIL_R1[23][0]);
                MENU_4XX_List[89].Value = CuReadBit32(&MKY43.MAIL_R1[23][2]);
                MENU_4XX_List[90].Value = CuReadBit32(&MKY43.MAIL_R1[24][0]);
                MENU_4XX_List[91].Value = CuReadBit32(&MKY43.MAIL_R1[24][2]);
                MENU_4XX_List[92].Value = CuReadBit32(&MKY43.MAIL_R1[25][0]);
                MENU_4XX_List[93].Value = CuReadBit32(&MKY43.MAIL_R1[25][2]);
                MENU_4XX_List[94].Value = CuReadBit32(&MKY43.MAIL_R1[26][0]);
                MENU_4XX_List[95].Value = CuReadBit32(&MKY43.MAIL_R1[26][2]);
                MENU_4XX_List[96].Value = CuReadBit32(&MKY43.MAIL_R1[27][0]);
                MENU_4XX_List[97].Value = CuReadBit32(&MKY43.MAIL_R1[27][2]);
                MENU_4XX_List[98].Value = CuReadBit32(&MKY43.MAIL_R1[28][0]);
                MENU_4XX_List[99].Value = CuReadBit32(&MKY43.MAIL_R1[28][2]);     

                for (uint16_t Item = 0 ; Item <= MENU_4XX_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_4XX, Item, MENU_4XX_List[Item].Value);
            }
            else    // 주행
            {
                MENU_5XX_List[0].Value  = CuReadBit32(&MKY43.MAIL_R0[4][0]);      
                MENU_5XX_List[1].Value  = CuReadBit32(&MKY43.MAIL_R0[4][2]);
                MENU_5XX_List[2].Value  = CuReadBit32(&MKY43.MAIL_R0[5][0]);
                MENU_5XX_List[3].Value  = CuReadBit32(&MKY43.MAIL_R0[5][2]);
                MENU_5XX_List[4].Value  = CuReadBit32(&MKY43.MAIL_R0[6][0]);
                MENU_5XX_List[5].Value  = CuReadBit32(&MKY43.MAIL_R0[6][2]);
                MENU_5XX_List[6].Value  = CuReadBit32(&MKY43.MAIL_R0[7][0]);
                MENU_5XX_List[7].Value  = CuReadBit32(&MKY43.MAIL_R0[7][2]);
                MENU_5XX_List[8].Value  = CuReadBit32(&MKY43.MAIL_R0[8][0]);
                MENU_5XX_List[9].Value  = CuReadBit32(&MKY43.MAIL_R0[8][2]);
                MENU_5XX_List[10].Value = CuReadBit32(&MKY43.MAIL_R0[9][0]);
                MENU_5XX_List[11].Value = CuReadBit32(&MKY43.MAIL_R0[9][2]);
                MENU_5XX_List[12].Value = CuReadBit32(&MKY43.MAIL_R0[10][0]);
                MENU_5XX_List[13].Value = CuReadBit32(&MKY43.MAIL_R0[10][2]);
                MENU_5XX_List[14].Value = CuReadBit32(&MKY43.MAIL_R0[11][0]);
                MENU_5XX_List[15].Value = CuReadBit32(&MKY43.MAIL_R0[11][2]);
                MENU_5XX_List[16].Value = CuReadBit32(&MKY43.MAIL_R0[12][0]);
                MENU_5XX_List[17].Value = CuReadBit32(&MKY43.MAIL_R0[12][2]);
                MENU_5XX_List[18].Value = CuReadBit32(&MKY43.MAIL_R0[13][0]);
                MENU_5XX_List[19].Value = CuReadBit32(&MKY43.MAIL_R0[13][2]);
                MENU_5XX_List[20].Value = CuReadBit32(&MKY43.MAIL_R0[14][0]);
                MENU_5XX_List[21].Value = CuReadBit32(&MKY43.MAIL_R0[14][2]);
                MENU_5XX_List[22].Value = CuReadBit32(&MKY43.MAIL_R0[15][0]);
                MENU_5XX_List[23].Value = CuReadBit32(&MKY43.MAIL_R0[15][2]);
                MENU_5XX_List[24].Value = CuReadBit32(&MKY43.MAIL_R0[16][0]);
                MENU_5XX_List[25].Value = CuReadBit32(&MKY43.MAIL_R0[16][2]);
                MENU_5XX_List[26].Value = CuReadBit32(&MKY43.MAIL_R0[17][0]);
                MENU_5XX_List[27].Value = CuReadBit32(&MKY43.MAIL_R0[17][2]);
                MENU_5XX_List[28].Value = CuReadBit32(&MKY43.MAIL_R0[18][0]);
                MENU_5XX_List[29].Value = CuReadBit32(&MKY43.MAIL_R0[18][2]);
                MENU_5XX_List[30].Value = CuReadBit32(&MKY43.MAIL_R0[19][0]);
                MENU_5XX_List[31].Value = CuReadBit32(&MKY43.MAIL_R0[19][2]);
                MENU_5XX_List[32].Value = CuReadBit32(&MKY43.MAIL_R0[20][0]);
                MENU_5XX_List[33].Value = CuReadBit32(&MKY43.MAIL_R0[20][2]);
                MENU_5XX_List[34].Value = CuReadBit32(&MKY43.MAIL_R0[21][0]);
                MENU_5XX_List[35].Value = CuReadBit32(&MKY43.MAIL_R0[21][2]);
                MENU_5XX_List[36].Value = CuReadBit32(&MKY43.MAIL_R0[22][0]);
                MENU_5XX_List[37].Value = CuReadBit32(&MKY43.MAIL_R0[22][2]);
                MENU_5XX_List[38].Value = CuReadBit32(&MKY43.MAIL_R0[23][0]);
                MENU_5XX_List[39].Value = CuReadBit32(&MKY43.MAIL_R0[23][2]);
                MENU_5XX_List[40].Value = CuReadBit32(&MKY43.MAIL_R0[24][0]);
                MENU_5XX_List[41].Value = CuReadBit32(&MKY43.MAIL_R0[24][2]);
                MENU_5XX_List[42].Value = CuReadBit32(&MKY43.MAIL_R0[25][0]);
                MENU_5XX_List[43].Value = CuReadBit32(&MKY43.MAIL_R0[25][2]);
                MENU_5XX_List[44].Value = CuReadBit32(&MKY43.MAIL_R0[26][0]);
                MENU_5XX_List[45].Value = CuReadBit32(&MKY43.MAIL_R0[26][2]);
                MENU_5XX_List[46].Value = CuReadBit32(&MKY43.MAIL_R0[27][0]);
                MENU_5XX_List[47].Value = CuReadBit32(&MKY43.MAIL_R0[27][2]);
                MENU_5XX_List[48].Value = CuReadBit32(&MKY43.MAIL_R0[28][0]);
                MENU_5XX_List[49].Value = CuReadBit32(&MKY43.MAIL_R0[28][2]);            
                MENU_5XX_List[50].Value = CuReadBit32(&MKY43.MAIL_R0[29][0]);
                
                MENU_5XX_List[51].Value = CuReadBit32(&MKY43.MAIL_R1[4][2]);
                MENU_5XX_List[52].Value = CuReadBit32(&MKY43.MAIL_R1[5][0]);
                MENU_5XX_List[53].Value = CuReadBit32(&MKY43.MAIL_R1[5][2]);
                MENU_5XX_List[54].Value = CuReadBit32(&MKY43.MAIL_R1[6][0]);
                MENU_5XX_List[55].Value = CuReadBit32(&MKY43.MAIL_R1[6][2]);
                MENU_5XX_List[56].Value = CuReadBit32(&MKY43.MAIL_R1[7][0]);
                MENU_5XX_List[57].Value = CuReadBit32(&MKY43.MAIL_R1[7][2]);
                MENU_5XX_List[58].Value = CuReadBit32(&MKY43.MAIL_R1[8][0]);
                MENU_5XX_List[59].Value = CuReadBit32(&MKY43.MAIL_R1[8][2]);
                MENU_5XX_List[60].Value = CuReadBit32(&MKY43.MAIL_R1[9][0]);
                MENU_5XX_List[61].Value = CuReadBit32(&MKY43.MAIL_R1[9][2]);
                MENU_5XX_List[62].Value = CuReadBit32(&MKY43.MAIL_R1[10][0]);
                MENU_5XX_List[63].Value = CuReadBit32(&MKY43.MAIL_R1[10][2]);
                MENU_5XX_List[64].Value = CuReadBit32(&MKY43.MAIL_R1[11][0]);
                MENU_5XX_List[65].Value = CuReadBit32(&MKY43.MAIL_R1[11][2]);
                MENU_5XX_List[66].Value = CuReadBit32(&MKY43.MAIL_R1[12][0]);
                MENU_5XX_List[67].Value = CuReadBit32(&MKY43.MAIL_R1[12][2]);
                MENU_5XX_List[68].Value = CuReadBit32(&MKY43.MAIL_R1[13][0]);
                MENU_5XX_List[69].Value = CuReadBit32(&MKY43.MAIL_R1[13][2]);
                MENU_5XX_List[70].Value = CuReadBit32(&MKY43.MAIL_R1[14][0]);
                MENU_5XX_List[71].Value = CuReadBit32(&MKY43.MAIL_R1[14][2]);
                MENU_5XX_List[72].Value = CuReadBit32(&MKY43.MAIL_R1[15][0]);
                MENU_5XX_List[73].Value = CuReadBit32(&MKY43.MAIL_R1[15][2]);
                MENU_5XX_List[74].Value = CuReadBit32(&MKY43.MAIL_R1[16][0]);
                MENU_5XX_List[75].Value = CuReadBit32(&MKY43.MAIL_R1[16][2]);
                MENU_5XX_List[76].Value = CuReadBit32(&MKY43.MAIL_R1[17][0]);
                MENU_5XX_List[77].Value = CuReadBit32(&MKY43.MAIL_R1[17][2]);
                MENU_5XX_List[78].Value = CuReadBit32(&MKY43.MAIL_R1[18][0]);
                MENU_5XX_List[79].Value = CuReadBit32(&MKY43.MAIL_R1[18][2]);
                MENU_5XX_List[80].Value = CuReadBit32(&MKY43.MAIL_R1[19][0]);
                MENU_5XX_List[81].Value = CuReadBit32(&MKY43.MAIL_R1[19][2]);
                MENU_5XX_List[82].Value = CuReadBit32(&MKY43.MAIL_R1[20][0]);
                MENU_5XX_List[83].Value = CuReadBit32(&MKY43.MAIL_R1[20][2]);
                MENU_5XX_List[84].Value = CuReadBit32(&MKY43.MAIL_R1[21][0]);
                MENU_5XX_List[85].Value = CuReadBit32(&MKY43.MAIL_R1[21][2]);
                MENU_5XX_List[86].Value = CuReadBit32(&MKY43.MAIL_R1[22][0]);
                MENU_5XX_List[87].Value = CuReadBit32(&MKY43.MAIL_R1[22][2]);
                MENU_5XX_List[88].Value = CuReadBit32(&MKY43.MAIL_R1[23][0]);
                MENU_5XX_List[89].Value = CuReadBit32(&MKY43.MAIL_R1[23][2]);
                MENU_5XX_List[90].Value = CuReadBit32(&MKY43.MAIL_R1[24][0]);
                MENU_5XX_List[91].Value = CuReadBit32(&MKY43.MAIL_R1[24][2]);
                MENU_5XX_List[92].Value = CuReadBit32(&MKY43.MAIL_R1[25][0]);
                MENU_5XX_List[93].Value = CuReadBit32(&MKY43.MAIL_R1[25][2]);
                MENU_5XX_List[94].Value = CuReadBit32(&MKY43.MAIL_R1[26][0]);
                MENU_5XX_List[95].Value = CuReadBit32(&MKY43.MAIL_R1[26][2]);
                MENU_5XX_List[96].Value = CuReadBit32(&MKY43.MAIL_R1[27][0]);
                MENU_5XX_List[97].Value = CuReadBit32(&MKY43.MAIL_R1[27][2]);
                MENU_5XX_List[98].Value = CuReadBit32(&MKY43.MAIL_R1[28][0]);
                MENU_5XX_List[99].Value = CuReadBit32(&MKY43.MAIL_R1[28][2]);            

                for (uint16_t Item = 0 ; Item <= MENU_5XX_ITEM_MAX ; Item++) LCD_SaveSprom(MENU_5XX, Item, MENU_5XX_List[Item].Value);
            }
            MKY43.REG.MR0CR = 0x0080;   // MAIL0 RCV Clear
            MKY43.REG.MR1CR = 0x0080;   // MAIL1 RCV Clear
            MKY43.REG.MR0CR |= 0x0040;   // MAIL0 RDY
            MKY43.REG.MR1CR |= 0x0040;   // MAIL0 RDY
            RACK_Create();
            STN_Create();
            MailPosStep[INV] = 0;
            Fin = 1;
            break;        
    }
    
    return Fin;
    
}

void ChkMailInvRqst (void)
{
    static uint32_t Step = 0;
    
    if ((MKY43.REG.MR0CR & 0x0080) == 0x0080)
    {
        if (CuReadBit32(&MKY43.MAIL_R0[0][0]) == 0x13000)
        {
            TxMailSnData(LIFT);
            Step = 1;
            MKY43.REG.MR0CR = 0x0080;   // MAIL0 RCV Clear
            MKY43.REG.MR0CR |= 0x0040;   // MAIL0 RDY
        }
        else if (CuReadBit32(&MKY43.MAIL_R0[0][0]) == 0x14000)
        {
            TxMailSnData(TRAV1);
            Step = 1;
            MKY43.REG.MR0CR = 0x0080;   // MAIL0 RCV Clear
            MKY43.REG.MR0CR |= 0x0040;   // MAIL0 RDY
        }
        else
        {
            FaultRaise (95, 16);    // FLT95-16
        } 
    }
    
    if ((MKY43.REG.MR1CR & 0x0080) == 0x0080)
    {
        if (CuReadBit32(&MKY43.MAIL_R1[0][0]) == 0x13000)
        {
            TxMailSnData(LIFT);
            Step = 1;
            MKY43.REG.MR1CR = 0x0080;   // MAIL1 RCV Clear
            MKY43.REG.MR1CR |= 0x0040;   // MAIL1 RDY
        }
        else if (CuReadBit32(&MKY43.MAIL_R1[0][0]) == 0x14000)
        {
            TxMailSnData(TRAV1);
            Step = 1;
            MKY43.REG.MR1CR = 0x0080;   // MAIL1 RCV Clear
            MKY43.REG.MR1CR |= 0x0040;   // MAIL1 RDY
        }
        else
        {
            FaultRaise (95, 17);    // FLT95-17
        }
    }
    
    if (Step)
    {
        if (((_LT_POSI_BACKUP_ + 100 >= POS_STATE[LIFT]) && ((int32_t)_LT_POSI_BACKUP_ - 100) <= POS_STATE[LIFT]) && POS_STATE[LIFT] != 0)
        {
            //LtHpChk = 1;
            PosChk[LIFT] = 1;
            Step = 0;
        }
        if (((_TR_POSI_BACKUP_ + 100 >= POS_STATE[TRAV1]) && ((int32_t)_TR_POSI_BACKUP_ - 100) <= POS_STATE[TRAV1]) && POS_STATE[TRAV1] != 0)
        {
            //TrHpChk = 1;
            PosChk[TRAV1] = 1;
            Step = 0;
        }
    }
    
    
}
#endif

/*
uint16_t	InitHnetMail (uint16_t INV)
{
	uint16_t    result = 0;
    uint32_t    cnt_timeover = 0;
    int32_t SwLmt_HP;
    int32_t SwLmt_OP;
       
    if ((MKY43.REG.MSCR & 0x4000) == 0)     // SEND bit
    {
        // LIFT DATA
        CuWriteBit32 (&MKY43.MAIL_S[0][0], SpdSet[LIFT][SS_EMG].DEC);
        CuWriteBit32 (&MKY43.MAIL_S[0][2], SpdSet[LIFT][SS_EMG].JTDEC);
        if (*pSwLmt_HP[LIFT] == 0)  SwLmt_HP = 0;
        else                        SwLmt_HP = *pSwLmt_HP[LIFT] + *pPosiOffset[LIFT];
        if (*pSwLmt_OP[LIFT] == 0)  SwLmt_OP = 0;
        else                        SwLmt_OP = *pSwLmt_OP[LIFT] + *pPosiOffset[LIFT];
        CuWriteBit32 (&MKY43.MAIL_S[1][0], SwLmt_HP);
        CuWriteBit32 (&MKY43.MAIL_S[1][2], SwLmt_OP);
        CuWriteBit32 (&MKY43.MAIL_S[2][0], *pPosiTolerance[LIFT]);

        // TRAV DATA
        CuWriteBit32 (&MKY43.MAIL_S[3][0], SpdSet[TRAV1][SS_EMG].DEC);
        CuWriteBit32 (&MKY43.MAIL_S[3][2], SpdSet[TRAV1][SS_EMG].JTDEC);
        if (*pSwLmt_HP[TRAV1] == 0) SwLmt_HP = 0;
        else                        SwLmt_HP = *pSwLmt_HP[TRAV1] + *pPosiOffset[TRAV1];
        if (*pSwLmt_OP[TRAV1] == 0) SwLmt_OP = 0;
        else                        SwLmt_OP = *pSwLmt_OP[TRAV1] + *pPosiOffset[TRAV1];
        CuWriteBit32 (&MKY43.MAIL_S[4][0], SwLmt_HP);
        CuWriteBit32 (&MKY43.MAIL_S[4][2], SwLmt_OP);
        CuWriteBit32 (&MKY43.MAIL_S[5][0], *pPosiTolerance[TRAV1]);
        
        // FORK DATA
        CuWriteBit32 (&MKY43.MAIL_S[6][0], *pFKUS_AH);
        CuWriteBit32 (&MKY43.MAIL_S[6][2], *pFKLS_AH);
        CuWriteBit32 (&MKY43.MAIL_S[7][0], *pFKACC_AH);
        CuWriteBit32 (&MKY43.MAIL_S[7][2], *pFKDEC_AH);
        CuWriteBit32 (&MKY43.MAIL_S[8][0], *pFKJT_AH);
        
        CuWriteBit32 (&MKY43.MAIL_S[9][0], *pFKUS_AM);
        CuWriteBit32 (&MKY43.MAIL_S[9][2], *pFKLS_AM);
        CuWriteBit32 (&MKY43.MAIL_S[10][0], *pFKACC_AM);
        CuWriteBit32 (&MKY43.MAIL_S[10][2], *pFKDEC_AM);
        CuWriteBit32 (&MKY43.MAIL_S[11][0], *pFKJT_AM);
        
        CuWriteBit32 (&MKY43.MAIL_S[12][0], *pFKUS_MA);
        CuWriteBit32 (&MKY43.MAIL_S[12][2], *pFKLS_MA);
        CuWriteBit32 (&MKY43.MAIL_S[13][0], *pFKACC_MA);
        CuWriteBit32 (&MKY43.MAIL_S[13][2], *pFKDEC_MA);
        CuWriteBit32 (&MKY43.MAIL_S[14][0], *pFKJT_MA);
        
        CuWriteBit32 (&MKY43.MAIL_S[15][0], *pFKUS_FCD);
        CuWriteBit32 (&MKY43.MAIL_S[15][2], *pFKLS_FCD);
        CuWriteBit32 (&MKY43.MAIL_S[16][0], *pFKACC_FCD);
        CuWriteBit32 (&MKY43.MAIL_S[16][2], *pFKDEC_FCD);
        CuWriteBit32 (&MKY43.MAIL_S[17][0], *pFKJT_FCD);
        
        CuWriteBit32 (&MKY43.MAIL_S[18][0], *pFKUS_HOME);
        CuWriteBit32 (&MKY43.MAIL_S[18][2], *pFKLS_HOME);
        CuWriteBit32 (&MKY43.MAIL_S[19][0], *pFKACC_HOME);
        CuWriteBit32 (&MKY43.MAIL_S[19][2], *pFKDEC_HOME);
        CuWriteBit32 (&MKY43.MAIL_S[20][0], *pFKJT_HOME);
        
        CuWriteBit32 (&MKY43.MAIL_S[21][0], *pFK_STROKE_AT_H);
        CuWriteBit32 (&MKY43.MAIL_S[21][2], *pFK_STROKE_AT_M);
        CuWriteBit32 (&MKY43.MAIL_S[22][0], *pRATE_FK_MPM);
        CuWriteBit32 (&MKY43.MAIL_S[22][2], *pRATE_FK_RPM);
        
        MailChksum = 0;
        for (uint32_t i = 0 ; i < 23 ; i++)
        {
            MailChksum += CuReadBit32 (&MKY43.MAIL_S[i][0]);
            MailChksum += CuReadBit32 (&MKY43.MAIL_S[i][2]);
        }
    
        if ((MKY43.REG.MSCR & 0x8000) == 1)     // ERR bit
        {
            result = 0x0200;
        }
        
        if (INV == TRAV1)   MKY43.REG.MSCR = (23 | (SA_TRINV1 << 8));    // Dataset Size = 14     // destination SA = Trav INV
        else                MKY43.REG.MSCR = (23 | (SA_LTINV << 8));    // Dataset Size = 14     // destination SA = Lift INV
        
        MKY43.REG.MSCR |=  0x4000;                  // SEND
        
        while ((MKY43.REG.MSCR & 0x4000) == 0x4000)     // SEND bit 0 -> 1
        {
            cnt_timeover++;
            if (cnt_timeover > 0xFFFFF)
            {                
                result = 0x0400;
                break;
            }
        }
        
        if (MKY43.REG.MESR & 0x00FF)
        {
            result = (MKY43.REG.MESR & 0x00FF);
        }
        
    }
    else
    {
        result = 0x0100;
    }
    
    //if (result) FaultRaise (95, 1);   임시  // FLT95-1
    
    return result;
}
*/

void CuWriteBit16 (volatile unsigned short *Adr, uint16_t Dat)
{
	*Adr = Dat & 0xFFFF;
}


void CuWriteBit32 (volatile unsigned short *Adr, uint32_t Dat)
{
	*Adr = Dat & 0xFFFF;
	*(Adr + 1) = (Dat >> 16) & 0xFFFF;
}


uint8_t	CuReadBit8 (volatile unsigned short *Adr)
{
 	return (*Adr & 0xFF);
}


uint16_t    CuReadBit16 (volatile unsigned short *Adr)
{
	return (*Adr & 0xFFFF);
}


uint32_t	CuReadBit32 (volatile unsigned short *Adr)
{
	int32_t	temp;
	temp = (int32_t)(*Adr++) & 0xFFFF;
	temp += ((int32_t)(*Adr) & 0xFFFF) << 16;
    
	return	temp;
}

uint64_t    CuReadBit64 (volatile unsigned short *Adr)
{
    uint64_t temp;
    temp = (uint64_t) (*Adr++) & 0xFFFF;
    temp += ((uint64_t) (*Adr++) & 0xFFFF) << 16;
    temp += ((uint64_t) (*Adr++) & 0xFFFF) << 32;
    temp += ((uint64_t) (*Adr) & 0xFFFF) << 48;
    
    return temp;
}


uint32_t ChkHnetStat (void)     //hsh180704
{
    if ((MKY43.REG.MFR[0] != MKY43.REG.LGR[0]) || (MKY43.REG.MFR[1] != MKY43.REG.LGR[1]) ||
        (MKY43.REG.MFR[2] != MKY43.REG.LGR[2]) || (MKY43.REG.MFR[3] != MKY43.REG.LGR[3]) ||
      (!(MKY43.REG.SCR & 0x0300)))
    {
        return 1;
    }
    else
    {
        return 0;
    }

}


uint32_t ChkHnetFlt (void)
{
    uint32_t    result = 0;
    static uint8_t  LCC = 0;
    static uint8_t  MCC = 0;
    
    
    if (!NoChkHnetFlt)
    {
        switch (*pChk_HnetFlt)
        {
            case    1 :     // LNG
                if (flg_ST_LNG)    result = 1;
                break;
            
            case    2 :     // LCare
                if (LCC != (MKY43.REG.CCTR & 0xFF))
                {
                    result = 2;
                    LCC = MKY43.REG.CCTR & 0xFF;
                    MCC = (MKY43.REG.CCTR >> 8) & 0xFF;
                    if (LCC > 100)
                    {
                        MKY43.REG.CCTR = 0;     // 초기화
                        LCC = 0;
                        MCC = 0;
                    }
                }
                break;

            case    3 :     // MCare
                if (MCC != ((MKY43.REG.CCTR >> 8) & 0xFF))
                {
                    result = 3;
                    LCC = MKY43.REG.CCTR & 0xFF;
                    MCC = (MKY43.REG.CCTR >> 8) & 0xFF;
                    if (MCC > 100)
                    {
                        MKY43.REG.CCTR = 0;     // 초기화
                        LCC = 0;
                        MCC = 0;
                    }
                }
                break;  
        }
    }
    else
    {
        flg_ST_LNG = 0;
        cnt_ST_LNG = 0;
        MKY43.REG.CCTR = 0;
        LCC = 0;
        MCC = 0;
        NoChkHnetFlt = 0;
    }
    return result;
}
